// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_safestate.h
 * @brief Safe-state enforcement, dwell-time monitoring, and transition guards.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * State-machine safety enforcement primitives for EN 50128 SIL 4 and
 * IEC 61508 compliant systems that must guarantee safe-state entry
 * under fault conditions.  This header provides operations to:
 *
 *  - test whether the current state is in the designated safe-state set;
 *  - enforce minimum dwell times before permitting state transitions;
 *  - detect and reject transitions to forbidden (unreachable) states;
 *  - evaluate multi-condition AND/OR guards before state changes;
 *  - gate transitions on external permission flags;
 *  - track consecutive failed transition attempts;
 *  - compute time-in-state for monitoring and audit.
 *
 * All functions are single-step and stateless; the caller manages
 * the state variable, timers, and guard condition inputs.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_SAFESTATE_H
#define SI32_SAFESTATE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup safestate Safe-State Enforcement and Dwell-Time Primitives
 *  @brief EN 50128 SIL 4 / IEC 61508 helpers for safe-state assertion,
 *         minimum dwell-time enforcement, forbidden-state detection, and
 *         multi-condition transition guards.  All functions are pure and
 *         reentrant.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_fault.h
 *  @see si32_supervision.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                | Effect                           | Detection                       | Mitigation                         |
 *  |-----------------------------|----------------------------------|---------------------------------|------------------------------------|
 *  | Spurious safe-state entry   | Unnecessary shutdown/degradation | Confirmation counter (debounce) | Require persistence before trip    |
 *  | Failure to enter safe state | Hazardous operation continues    | Watchdog / external monitor     | Independent safety path            |
 *  | NULL pointer passed         | No state transition              | NULL check at entry             | Return SI32_ERROR_NULL_POINTER     |
 *  | Invalid state encoding      | Unknown state value              | Default-case handler            | Return SI32_ERROR_INVALID_ARGUMENT |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *  - Integer width: CHAR_BIT == 8.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Test whether a transition from @p from_state to @p to_state is
 *        permitted by an allowed-transition bitmask table.
 *
 * The table is an array of @p state_count bitmasks where bit j of entry i
 * indicates that state i can transition to state j.
 *
 * @param[in] table       Allowed-transition bitmask array.
 * @param[in] state_count Number of states (and entries) in the table.
 * @param[in] from_state  Current state index.
 * @param[in] to_state    Target state index.
 * @pre table != SI32_NULL_PTR (caller obligation; dereferencing NULL is undefined behaviour).
 * @return SI32_TRUE if the transition is permitted, SI32_FALSE otherwise.
 * @req{SS_001}
 */
SI32_ATTR_PURE si32_bool_t si32_ss_transition_allowed_f(const si32_t* const table, si32_t state_count,
                                                        si32_t from_state, si32_t to_state);

/**
 * @brief Test whether @p state is a member of the forbidden-state set.
 *
 * @p forbidden_mask is a bitmask where bit i set means state i is forbidden.
 * Returns SI32_TRUE when bit @p state of @p forbidden_mask is set.
 *
 * @param[in] state          State index to test (0-31; negative returns SI32_FALSE).
 * @param[in] forbidden_mask Bitmask of forbidden states.
 * @return SI32_TRUE if the state is forbidden, SI32_FALSE otherwise.
 * @req{SS_002}
 */
SI32_ATTR_CONST si32_bool_t si32_ss_state_forbidden_f(si32_t state, si32_t forbidden_mask);

/**
 * @brief Enforce a minimum dwell time before a state transition is allowed.
 *
 * Returns SI32_TRUE when @p ticks_in_state >= @p min_dwell_ticks, permitting
 * the transition.  Returns SI32_FALSE to block it until the dwell is satisfied.
 *
 * @param[in] ticks_in_state  Ticks spent in the current state.
 * @param[in] min_dwell_ticks Minimum required dwell (must be >= 0).
 * @return SI32_TRUE if dwell is satisfied, SI32_FALSE otherwise.
 * @req{SS_003}
 */
SI32_ATTR_CONST si32_bool_t si32_ss_dwell_ok_f(si32_t ticks_in_state, si32_t min_dwell_ticks);

/**
 * @brief Step the dwell-time counter for the current state.
 *
 * Increments *dwell_ticks by 1 when @p state_changed is SI32_FALSE (same
 * state), saturating at INT32_MAX; resets *dwell_ticks to 0 when
 * @p state_changed is SI32_TRUE.
 *
 * @param[in,out] dwell_ticks   Pointer to the dwell accumulator.
 * @param[in]     state_changed SI32_TRUE when the FSM just transitioned.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SS_004}
 */
si32_error_t si32_ss_dwell_step_f(si32_t* const dwell_ticks, si32_bool_t state_changed);

/**
 * @brief Assert that the system is in a safe state by validating against
 *        a bitmask of permitted safe states.
 *
 * Returns SI32_TRUE when bit @p current_state of @p safe_state_mask is set.
 *
 * @param[in] current_state  Current state index.
 * @param[in] safe_state_mask Bitmask of accepted safe states.
 * @return SI32_TRUE if the system is in a safe state, SI32_FALSE otherwise.
 * @req{SS_005}
 */
SI32_ATTR_CONST si32_bool_t si32_ss_is_safe_f(si32_t current_state, si32_t safe_state_mask);

/**
 * @brief Evaluate a composite transition guard from AND-combined conditions.
 *
 * Returns SI32_TRUE only when all bits in @p required_mask are set in
 * @p conditions_mask, enforcing that every prerequisite is simultaneously met.
 *
 * @param[in] conditions_mask  Bitmask of currently satisfied conditions.
 * @param[in] required_mask    Bitmask of conditions that must all be satisfied.
 * @return SI32_TRUE if all required conditions hold, SI32_FALSE otherwise.
 * @req{SS_006}
 */
SI32_ATTR_CONST si32_bool_t si32_ss_guard_and_f(si32_t conditions_mask, si32_t required_mask);

/**
 * @brief Evaluate a composite transition guard from OR-combined conditions.
 *
 * Returns SI32_TRUE when at least one bit in @p required_mask is set in
 * @p conditions_mask.
 *
 * @param[in] conditions_mask Bitmask of currently satisfied conditions.
 * @param[in] required_mask   Bitmask; at least one must be satisfied.
 * @return SI32_TRUE if any required condition holds, SI32_FALSE otherwise.
 * @req{SS_007}
 */
SI32_ATTR_CONST si32_bool_t si32_ss_guard_or_f(si32_t conditions_mask, si32_t required_mask);

/**
 * @brief Compute maximum time-in-safe-state before a mandatory re-entry check.
 *
 * Returns the remaining time budget before the system must re-validate
 * that it is still in a safe state: @p max_dwell_ticks - @p ticks_in_state.
 * Returns 0 when @p ticks_in_state >= @p max_dwell_ticks (recheck overdue).
 *
 * @param[in]  ticks_in_state   Ticks already spent in the safe state.
 * @param[in]  max_dwell_ticks  Maximum allowed dwell before re-validation.
 * @param[out] remaining        Pointer to receive the remaining budget.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SS_008}
 */
si32_error_t si32_ss_recheck_budget_f(si32_t ticks_in_state, si32_t max_dwell_ticks, si32_t* const remaining);

/** @} */
#endif /* SI32_SAFESTATE_H */
