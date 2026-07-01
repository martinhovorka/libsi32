// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_fsm.h
 * @brief Table-driven Finite State Machine (FSM) helpers for safety-critical systems.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Provides building blocks for implementing FSMs that meet the structural
 * requirements of IEC 61508, ISO 26262, DO-178C, and EN 50128:
 *  - All transitions are explicitly enumerated in a read-only table.
 *  - Transitions that are not in the table are rejected, enforcing the
 *    "only defined transitions are allowed" rule.
 *  - An audit-trail hash allows post-execution verification of the sequence
 *    of transitions executed by the FSM.
 *  - A maximum-dwell monitor trips a safety flag when the FSM has remained
 *    in a state longer than a certified limit.
 *
 * The caller owns all state variables (no global state in this module).
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_FSM_H
#define SI32_FSM_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup fsm Finite State Machine Helpers
 *  @brief Table-driven FSM transition lookup, guard evaluation, and audit.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_supervision.h
 *  @see si32_fault.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode               | Effect                                | Detection                        | Mitigation                          |
 *  |----------------------------|---------------------------------------|----------------------------------|-------------------------------------|
 *  | Invalid state ID           | Transition table lookup out of bounds | State range check at entry       | Return SI32_ERROR_INVALID_ARGUMENT  |
 *  | Missing transition entry   | Event silently ignored                | Default/catch-all transition row | Explicit no-transition error return |
 *  | NULL pointer passed        | No transition evaluated               | NULL check at entry              | Return SI32_ERROR_NULL_POINTER      |
 *  | Guard function side effect | Non-deterministic transition          | Pure-function guard contract     | Code review and static analysis     |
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
 *  - CHAR_BIT == 8; type widths match si32_types.h definitions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Single entry in an FSM transition table.
 *
 * A complete FSM is described by an array of these structures.  Any
 * (state, event) pair that does not appear in the table is implicitly
 * invalid and will be rejected by si32_fsm_transition_f.
 */
typedef struct
{
    si32_t from_state; /**< Source state. */
    si32_t event;      /**< Triggering event. */
    si32_t to_state;   /**< Destination state. */
    si32_t action_id;  /**< Caller-defined action identifier (0 = no action). */
} si32_fsm_transition_t;

/**
 * @brief Look up the next state and action for a (state, event) pair.
 *
 * Performs a linear scan of @p table for the first entry whose
 * @c from_state and @c event match @p current and @p event.  If found,
 * writes the destination state to @p next_state and the action identifier
 * to @p action_id.
 *
 * Returns SI32_ERROR_NOT_FOUND if no matching transition exists (undefined
 * transition -- caller must treat this as a safety violation).
 *
 * @param[in]  table       Read-only transition table (must not be NULL).
 * @param[in]  count       Number of entries in @p table (must be > 0).
 * @param[in]  current     Current FSM state.
 * @param[in]  event       Triggering event.
 * @param[out] next_state  Pointer to store the destination state (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] action_id   Pointer to store the action identifier (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Complexity: O(count) linear scan over the transition table.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_NOT_FOUND.
 * @post On success, *next_state and *action_id contain the transition destination and action.
 * @post On any error return, *next_state and *action_id are unchanged.
 * @req{FSM_001}
 */
si32_error_t si32_fsm_transition_f(const si32_fsm_transition_t* const table, const si32_t count, const si32_t current,
                                   const si32_t event, si32_t* const next_state, si32_t* const action_id);

/**
 * @brief Test whether a (state, event) pair has a defined transition.
 *
 * Equivalent to calling si32_fsm_transition_f and checking for
 * SI32_SUCCESS, but does not write output parameters and is cheaper when
 * only validity must be checked (e.g. in a guard function).
 *
 * @param[in] table    Read-only transition table (must not be NULL).
 * @param[in] count    Number of entries in @p table.
 * @param[in] current  Current FSM state.
 * @param[in] event    Triggering event.
 * @note Complexity: O(count) linear scan over the transition table.
 * @return SI32_TRUE if a matching transition exists, SI32_FALSE otherwise.
 * @req{FSM_002}
 */
SI32_ATTR_PURE si32_bool_t si32_fsm_is_valid_event_f(const si32_fsm_transition_t* const table, const si32_t count,
                                                     const si32_t current, const si32_t event);

/**
 * @brief Count the number of defined transitions from a given state.
 *
 * Useful for verifying at startup that no state is a dead end (zero
 * outgoing transitions can indicate an incomplete specification).
 *
 * @param[in]  table        Read-only transition table (must not be NULL).
 * @param[in]  count        Number of entries in @p table.
 * @param[in]  state        State whose outgoing transitions are counted.
 * @param[out] result       Pointer to store the outgoing transition count (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Complexity: O(count) linear scan over the transition table.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the number of outgoing transitions.
 * @post On any error return, *result is unchanged.
 * @req{FSM_003}
 */
si32_error_t si32_fsm_outgoing_count_f(const si32_fsm_transition_t* const table, const si32_t count, const si32_t state,
                                       si32_t* const result);

/**
 * @brief Tick-based maximum-dwell monitor -- trip a flag if over time.
 *
 * Updates a consecutive-ticks-in-state counter and sets @p tripped when the
 * count reaches @p max_ticks.  The counter is reset when the state changes.
 *
 * @param[in]  current_state   Current FSM state.
 * @param[in]  previous_state  State at the previous tick.
 * @param[in,out] ticks        Pointer to the consecutive-ticks counter.
 * @param[in]  max_ticks       Maximum allowed ticks in one state (must be > 0; not validated by the function).
 * @param[out] tripped         Pointer to store SI32_TRUE when limit is reached (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *ticks and *tripped reflect the updated dwell state.
 * @post On any error return, *ticks and *tripped are unchanged.
 * @req{FSM_004}
 */
si32_error_t si32_fsm_max_dwell_step_f(const si32_t current_state, const si32_t previous_state, si32_t* const ticks,
                                       const si32_t max_ticks, si32_bool_t* const tripped);

/**
 * @brief Forced transition to a known-safe state.
 *
 * If @p trigger is SI32_TRUE, unconditionally sets @p result to
 * @p safe_state regardless of @p current.  Otherwise returns @p current
 * unchanged.  Useful for hardware-fault or watchdog handlers that must
 * override normal FSM logic.
 *
 * @param[in]  current     Current FSM state.
 * @param[in]  safe_state  Known-safe fallback state.
 * @param[in]  trigger     SI32_TRUE forces the safe-state transition.
 * @param[out] result      Pointer to store the resulting state (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains safe_state when trigger is SI32_TRUE, current otherwise.
 * @post On any error return, *result is unchanged.
 * @req{FSM_005}
 */
si32_error_t si32_fsm_force_safe_state_f(const si32_t current, const si32_t safe_state, const si32_bool_t trigger,
                                         si32_t* const result);

/**
 * @brief Update an FSM audit-trail hash with one (state, event, next) triple.
 *
 * Produces a running hash of the execution trace that can be compared
 * against a certified reference value at the end of a sequence to confirm
 * correct FSM execution.  Uses a simple FNV-1a-style mixing step.
 *
 * @param[in]  hash      Previous hash accumulator (initial value: 0).
 * @param[in]  from_state Current (source) state.
 * @param[in]  event     Triggering event.
 * @param[in]  to_state  Destination state.
 * @param[out] result    Pointer to store the updated hash (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the updated audit-trail hash.
 * @post On any error return, *result is unchanged.
 * @req{FSM_006}
 */
si32_error_t si32_fsm_audit_step_f(const si32_t hash, const si32_t from_state, const si32_t event,
                                   const si32_t to_state, si32_t* const result);

/**
 * @brief Entry-guard debounce -- require N consecutive ticks before committing.
 *
 * Holds the FSM in @p current until a pending transition has been stable
 * for @p hold_ticks consecutive ticks.  Prevents spurious transitions caused
 * by noisy inputs.
 *
 * - While @p pending != @p current, increments the counter and moves to
 *   @p pending only when the counter reaches @p hold_ticks.
 * - Resets the counter to 0 whenever @p pending changes.
 *
 * @param[in]  current       Present committed state.
 * @param[in]  pending       Requested next state.
 * @param[in,out] counter    Pointer to the stability counter.
 * @param[in]  hold_ticks    Ticks of stability required (must be > 0; not validated by the function).
 * @param[out] result        Pointer to store the (possibly committed) new state (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *counter and *result reflect the updated debounce state.
 * @post On any error return, *counter and *result are unchanged.
 * @req{FSM_007}
 */
si32_error_t si32_fsm_entry_debounce_step_f(const si32_t current, const si32_t pending, si32_t* const counter,
                                            const si32_t hold_ticks, si32_t* const result);

/**
 * @brief Tick-based maximum-time-in-state monitor with configurable trip.
 *
 * Counts how many consecutive ticks the FSM has been in @p state.  If the
 * count reaches @p max_ticks, the output @p tripped is set to SI32_TRUE and
 * the counter is NOT reset (so the flag stays asserted until the caller
 * transitions away).  The counter is reset to 0 whenever @p state differs
 * from @p tracked_state.
 *
 * @param[in]     state          Current FSM state.
 * @param[in]     tracked_state  The state being monitored.
 * @param[in,out] ticks          Pointer to the tick counter.
 * @param[in]     max_ticks      Maximum allowed ticks in @p tracked_state (> 0; not validated by the function).
 * @param[out]    tripped        Pointer to set to SI32_TRUE on timeout (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *ticks and *tripped reflect the updated timeout state.
 * @post On any error return, *ticks and *tripped are unchanged.
 * @req{FSM_008}
 */
si32_error_t si32_fsm_state_timeout_step_f(const si32_t state, const si32_t tracked_state, si32_t* const ticks,
                                           const si32_t max_ticks, si32_bool_t* const tripped);

/**
 * @brief Count occurrences of a specific event and trip at a threshold.
 *
 * Increments @p count whenever @p event equals @p target_event, and writes
 * SI32_TRUE to @p tripped when @p count reaches @p threshold.  The counter
 * saturates at @p threshold and is not reset by this function.
 *
 * @param[in]     event         The event that just occurred.
 * @param[in]     target_event  The event to monitor.
 * @param[in,out] count         Pointer to the event counter.
 * @param[in]     threshold     Count at which @p tripped is asserted (> 0; not validated by the function).
 * @param[out]    tripped       Pointer to set to SI32_TRUE when threshold is met (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *count and *tripped reflect the updated event-count state.
 * @post On any error return, *count and *tripped are unchanged.
 * @req{FSM_009}
 */
si32_error_t si32_fsm_event_count_step_f(const si32_t event, const si32_t target_event, si32_t* const count,
                                         const si32_t threshold, si32_bool_t* const tripped);

/**
 * @brief Guard that checks a set of precondition flags before allowing entry.
 *
 * Returns SI32_TRUE only when all bits set in @p required_mask are also set
 * in @p condition_flags.  Intended as an entry guard for safety-critical
 * states that require multiple preconditions (e.g. "power OK AND init done
 * AND self-test passed") before a transition is allowed.
 *
 * @param[in] condition_flags  Bitmask of currently satisfied conditions.
 * @param[in] required_mask    Bitmask of conditions that must ALL be set.
 * @return SI32_TRUE if all required conditions are met, SI32_FALSE otherwise.
 * @req{FSM_010}
 */
SI32_ATTR_CONST si32_bool_t si32_fsm_safe_entry_allowed_f(const si32_t condition_flags, const si32_t required_mask);

/**
 * @brief Compute a state-entry sequence ID for certification traceability.
 *
 * Produces a compact monotonic ID that encodes the entry ordinal and current
 * state, suitable for storing in a flight recorder or safety log without
 * dynamic allocation.  The ID is computed as:
 *   state * 1000 + entry_count
 *
 * @param[in]  state        Current state being entered.
 * @param[in]  entry_count  Global monotonic entry counter.
 * @return Packed 32-bit entry ID: state * 1000 + entry_count; overflow possible if state * 1000 > SI32_MAX - entry_count (not checked).
 * @req{FSM_016}
 */
SI32_ATTR_CONST si32_t si32_fsm_entry_id_f(const si32_t state, const si32_t entry_count);

/**
 * @brief Test whether a target state is reachable from a source state.
 *
 * Performs a bitmask reachability test: for each state, the @p table stores
 * a 32-bit bitmask of directly reachable states.  Returns SI32_TRUE if the
 * bit for @p to_state is set in @p table[from_state].
 *
 * @param[in] table        Bitmask adjacency array (one word per state).
 * @param[in] state_count  Number of states (length of the table array).
 * @param[in] from_state   Source state to search from.
 * @param[in] to_state     Target state to test reachability of.
 * @return SI32_TRUE if at least one direct transition exists, SI32_FALSE otherwise.
 *         Returns SI32_FALSE when table is NULL or state_count <= 0 (defensive).
 * @req{FSM_011}
 */
SI32_ATTR_PURE si32_bool_t si32_fsm_reachable_f(const si32_t* const table, const si32_t state_count,
                                                const si32_t from_state, const si32_t to_state);

/**
 * @brief Push the current state onto a circular history log.
 *
 * Writes @p new_state into the circular buffer @p history at the next
 * available slot modulo @p depth, and updates @p *head to point to the
 * new front of the buffer.
 *
 * @param[in]     new_state  State being entered.
 * @param[in,out] history    Circular history array of @p depth elements.
 * @param[in]     depth      Length of the history array (must be > 0).
 * @param[in,out] head       Current head index (0..depth-1); advanced on each call (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE (depth < 1).
 * @post On success, *history[@p *head] contains new_state and *head is advanced.
 * @post On any error return, *history and *head are unchanged.
 * @req{FSM_012}
 */
si32_error_t si32_fsm_history_save_f(const si32_t new_state, si32_t* const history, const si32_t depth,
                                     si32_t* const head);

/**
 * @brief Retrieve a historical state from the circular history log.
 *
 * Returns the state @p steps_back entries before the current head.
 * @p steps_back == 0 returns the most-recently saved state.
 *
 * @param[in]  history     Circular history array of @p depth elements.
 * @param[in]  depth       Length of the history array (must be > 0).
 * @param[in]  head        Current head index (0..depth-1).
 * @param[in]  steps_back  How many steps back to retrieve (must be < depth).
 * @param[out] result      Pointer to store the retrieved state (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE (depth < 1 or steps_back >= depth or steps_back < 0).
 * @post On success, *result contains the historical state at steps_back from head.
 * @post On any error return, *result is unchanged.
 * @req{FSM_013}
 */
si32_error_t si32_fsm_history_restore_f(const si32_t* const history, const si32_t depth, const si32_t head,
                                        const si32_t steps_back, si32_t* const result);

/**
 * @brief Count the number of active parallel regions (active_mask set bits).
 *
 * In orthogonal / hierarchical FSMs, @p active_mask is a bitmask of up to
 * 32 parallel regions, each bit indicating a running region.  This function
 * returns the popcount, which can be compared against the expected number of
 * active regions to detect synchronization faults.
 *
 * @param[in] active_mask  Bitmask of currently active regions.
 * @return Number of set bits in active_mask (0..32).
 * @note Complexity: O(1) (popcount of a single 32-bit word).
 * @req{FSM_019}
 */
SI32_ATTR_CONST si32_t si32_fsm_concurrent_count_f(const si32_t active_mask);

/**
 * @brief Compute the McCabe cyclomatic complexity bound of an FSM transition table.
 *
 * McCabe complexity = E - N + 2, where E is the number of valid transitions
 * Computes a worst-case transition complexity bound as
 *   result = state_count * event_count
 * The result informs the minimum number of test paths
 * required for structural coverage.
 *
 * @param[in]  state_count  Number of states N in the FSM (must be >= 0).
 * @param[in]  event_count  Number of events in the FSM (must be >= 0).
 * @param[out] result       Pointer to store state_count * event_count (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (state_count < 0 or event_count < 0).
 * @post On success, *result contains state_count * event_count.
 * @post On any error return, *result is unchanged.
 * @req{FSM_014}
 */
si32_error_t si32_fsm_cyclomatic_bound_f(const si32_t state_count, const si32_t event_count, si32_t* const result);

/** @} */

#endif /* SI32_FSM_H */
