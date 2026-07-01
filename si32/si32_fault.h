// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_fault.h
 * @brief Fault classification, latching, escalation, retry backoff, and diagnostic-code packing.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Fault management primitives for safety-critical control and
 * communication paths.  This header provides operations to:
 *
 *  - map error codes to severity levels and classify retry eligibility;
 *  - test whether an error shall be treated as fatal;
 *  - update saturating fault counters with configurable increment/decrement;
 *  - implement latched-fault state machines with optional clear requests;
 *  - trip faults based on counter thresholds and assertion conditions;
 *  - compute capped exponential retry backoff delays;
 *  - pack and unpack (domain, code, severity) diagnostic words;
 *  - escalate severity after repeated occurrences;
 *  - gate fault recovery on quiet-time requirements;
 *  - classify faults by domain (hardware, software, transient);
 *  - inhibit recording during deliberate test modes;
 *  - prioritize freeze-frame captures and age fault entries.
 *
 * All state is caller-managed via pointer parameters; no static
 * variables or hidden counters exist in the module.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_FAULT_H
#define SI32_FAULT_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup fault Fault Classification and Recovery Helpers
 *  @brief Deterministic fault severity, latching, escalation, and retry/backoff
 *         primitives for safety-critical control and communication paths.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_health.h
 *  @see si32_safestate.h
 *  @see si32_eventlog.h  Circular event logging: push, read-by-age, count, and clear.
 *  @see si32_fsm.h  Table-driven Finite State Machine (FSM) helpers for safety-critical systems.
 *  @see si32_supervision.h  Runtime supervision: alive counters, sequence validation, and deadline monitoring.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode             | Effect                          | Detection                       | Mitigation                     |
 *  |--------------------------|---------------------------------|---------------------------------|--------------------------------|
 *  | Counter saturated at max | No further increment possible   | Counter == SI32_MAX             | Caller escalates or resets     |
 *  | Wrong severity mapping   | Fault treated as lower severity | Unit test of mapping table      | Full coverage of error enum    |
 *  | NULL pointer passed      | No result written               | NULL check at entry             | Return SI32_ERROR_NULL_POINTER |
 *  | Spurious fault assertion | False positive trip             | Persistence threshold (counter) | Debounce via trip_step         |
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
 *  - Types: CHAR_BIT == 8; type widths match stdint.h definitions. Required for si32_t bit-field packing in code_pack_f and code_unpack_f.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/** @brief Fault severity classification used by fault-supervision helpers. */
typedef enum
{
    SI32_FAULT_SEVERITY_INFO = 0,    /**< Informational, no action required. */
    SI32_FAULT_SEVERITY_WARNING = 1, /**< Warning, corrective action may be needed. */
    SI32_FAULT_SEVERITY_ERROR = 2,   /**< Error, recovery required. */
    SI32_FAULT_SEVERITY_FATAL = 3    /**< Fatal, system must halt. */
} si32_fault_severity_t;

/**
 * @brief Map a library error/status code to a fault severity level.
 *
 * Classification rules:
 *  - SI32_SUCCESS -> SI32_FAULT_SEVERITY_INFO
 *  - OVERFLOW, DIVIDE_BY_ZERO, DOMAIN -> SI32_FAULT_SEVERITY_FATAL
 *  - NULL_POINTER, INVALID_ARGUMENT -> SI32_FAULT_SEVERITY_ERROR
 *  - All other codes -> SI32_FAULT_SEVERITY_WARNING
 *
 * @param[in]  error   Library error/status code.
 * @param[out] result  Pointer to store the severity classification (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the severity classification for the given error code.
 * @post On any error return, *result is unchanged.
 * @req{FLT_001}
 */
si32_error_t si32_flt_severity_f(const si32_error_t error, si32_fault_severity_t* const result);

/**
 * @brief Test whether an error is suitable for retry/recovery handling.
 *
 * Returns SI32_TRUE for transient/recoverable errors: NOT_FOUND,
 * CONVERGENCE, OUT_OF_RANGE, and TRUNCATED.  All other error codes
 * (including SUCCESS) return SI32_FALSE.
 *
 * @param[in] error Library error/status code.
 * @return SI32_TRUE if the condition is retryable, SI32_FALSE otherwise.
 * @req{FLT_002}
 */
SI32_ATTR_CONST si32_bool_t si32_flt_is_retryable_f(const si32_error_t error);

/**
 * @brief Test whether an error shall be treated as fatal.
 *
 * Returns SI32_TRUE for NULL_POINTER, OVERFLOW, DIVIDE_BY_ZERO, and
 * DOMAIN.  All other error codes (including SUCCESS) return SI32_FALSE.
 *
 * @param[in] error Library error/status code.
 * @return SI32_TRUE if the condition is fatal, SI32_FALSE otherwise.
 * @req{FLT_003}
 */
SI32_ATTR_CONST si32_bool_t si32_flt_is_fatal_f(const si32_error_t error);

/**
 * @brief Update a saturating fault counter with configurable increment/decrement.
 *
 * Increments the counter when the fault is asserted and decrements when
 * cleared, clamping the result so that it never wraps around. This provides
 * a debounced fault detection mechanism.
 *
 * @param[in]  counter    Current counter value.
 * @param[in]  asserted   Whether the fault is currently asserted.
 * @param[in]  increment  Amount added when asserted (if < 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[in]  decrement  Amount subtracted when not asserted (if < 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] result     Pointer to store the updated counter (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the updated saturating counter value.
 * @post On any error return, *result is unchanged.
 * @req{FLT_004}
 */
si32_error_t si32_flt_counter_step_f(const si32_t counter, const si32_bool_t asserted, const si32_t increment,
                                     const si32_t decrement, si32_t* const result);

/**
 * @brief Update a latched-fault state with optional clear request.
 *
 * If @p asserted is SI32_TRUE the latch is set.  Otherwise, if
 * @p clear_request is SI32_TRUE the latch is cleared.  Otherwise the
 * previous @p latched state is preserved.
 *
 * @param[in]  latched        Current latched state.
 * @param[in]  asserted       Whether the raw fault is currently asserted.
 * @param[in]  clear_request  Whether the caller requests a latch clear.
 * @param[out] result         Pointer to store the new latched state (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{FLT_005}
 */
si32_error_t si32_flt_latch_step_f(const si32_bool_t latched, const si32_bool_t asserted,
                                   const si32_bool_t clear_request, si32_bool_t* const result);

/**
 * @brief Test whether a fault shall trip based on counter, threshold, and assertion.
 *
 * Returns SI32_TRUE in tripped when counter >= threshold and asserted
 * is SI32_TRUE.
 *
 * @param[in]  counter   Current fault counter.
 * @param[in]  threshold Trip threshold (if < 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[in]  asserted  Whether the fault is currently asserted.
 * @param[out] tripped   Pointer to store the trip decision (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *tripped contains the trip decision.
 * @post On any error return, *tripped is unchanged.
 * @req{FLT_006}
 */
si32_error_t si32_flt_trip_step_f(const si32_t counter, const si32_t threshold, const si32_bool_t asserted,
                                  si32_bool_t* const tripped);

/**
 * @brief Compute a capped retry backoff delay.
 *
 * Computes delay = base_delay * 2^retries, clamped to @p cap_delay.
 * Returns SI32_ERROR_INVALID_ARGUMENT if base_delay < 0 or cap_delay < base_delay.
 *
 * @param[in]  retries     Retry count already attempted.
 * @param[in]  base_delay  Base retry delay (if < 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[in]  cap_delay   Maximum allowed delay (if < base_delay, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] result      Pointer to store the backoff delay (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the clamped backoff delay.
 * @post On any error return, *result is unchanged.
 * @req{FLT_007}
 */
si32_error_t si32_flt_backoff_step_f(const si32_t retries, const si32_t base_delay, const si32_t cap_delay,
                                     si32_t* const result);

/**
 * @brief Pack domain, code, and severity into a single diagnostic word.
 *
 * Bit layout: reserved[31:28] | severity[27:24] | domain[23:16] | code[15:0].
 * Returns SI32_ERROR_OUT_OF_RANGE if domain is outside 0-255 or code
 * is outside 0-65535.
 *
 * @param[in]  domain    Fault domain identifier (if outside [0, 0xFF], SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[in]  code      Fault code within the domain (if outside [0, 0xFFFF], SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[in]  severity  Fault severity classification (not validated: must be in [SI32_FAULT_SEVERITY_INFO, SI32_FAULT_SEVERITY_FATAL]).
 * @param[out] result    Pointer to store the packed word (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the packed diagnostic word.
 * @post On any error return, *result is unchanged.
 * @req{FLT_008}
 */
si32_error_t si32_flt_code_pack_f(const si32_t domain, const si32_t code, const si32_fault_severity_t severity,
                                  si32_t* const result);

/**
 * @brief Unpack domain, code, and severity from a diagnostic word.
 *
 * Extracts severity from bits[27:24], domain from bits[23:16], and
 * code from bits[15:0]. Bits[31:28] are reserved (zero) in a validly packed word.
 *
 * @param[in]  word      Packed diagnostic word.
 * @param[out] domain    Pointer to store the decoded domain (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] code      Pointer to store the decoded code (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] severity  Pointer to store the decoded severity (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *domain, *code, and *severity contain the decoded fields.
 * @post On any error return, *domain, *code, and *severity are unchanged.
 * @req{FLT_009}
 */
si32_error_t si32_flt_code_unpack_f(const si32_t word, si32_t* const domain, si32_t* const code,
                                    si32_fault_severity_t* const severity);

/**
 * @brief Escalate fault severity after repeated occurrences.
 *
 * If @p repeat_count >= @p limit and the current severity is below FATAL,
 * the severity is incremented by one level.  Otherwise it is unchanged.
 * Returns SI32_ERROR_INVALID_ARGUMENT if limit <= 0.
 *
 * @param[in]  current_severity Current severity.
 * @param[in]  repeat_count      Number of repeated occurrences.
 * @param[in]  limit             Repeat limit before escalation (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] result            Pointer to store the escalated severity (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the (possibly escalated) severity level.
 * @post On any error return, *result is unchanged.
 * @req{FLT_010}
 */
si32_error_t si32_flt_escalate_f(const si32_fault_severity_t current_severity, const si32_t repeat_count,
                                 const si32_t limit, si32_fault_severity_t* const result);

/**
 * @brief Check whether enough quiet time has passed to allow recovery.
 *
 * Returns SI32_TRUE when since_fault >= minimum_quiet_time.
 *
 * @param[in] since_fault         Elapsed time since the last asserted fault.
 * @param[in] minimum_quiet_time  Required quiet-time window.
 * @return SI32_TRUE if recovery is allowed, SI32_FALSE otherwise.
 * @req{FLT_011}
 */
SI32_ATTR_CONST si32_bool_t si32_flt_recovery_window_ok_f(const si32_t since_fault, const si32_t minimum_quiet_time);

/**
 * @brief Classify a fault into a domain category (hardware / software / transient).
 *
 * Returns a domain code derived from the upper nibble of the fault code.
 * The @p context parameter is reserved for future use and is currently
 * ignored.  Domain codes allow the diagnostic handler to route faults to the
 * correct response path (reset vs. retry vs. limp-home):
 *   0 = unknown / unclassified
 *   1 = hardware (permanent, non-retriable)
 *   2 = software (logic error, non-retriable)
 *   3 = transient (SEU / glitch, retriable)
 *   4 = external (communication / sensor, can recover)
 *
 * @param[in]  fault_code  Encoded fault code.
 * @param[in]  context     Optional context word (e.g. register snapshot; 0 if none).
 * @param[out] result      Pointer to store the domain code (0-4; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the domain code (0-4) derived from the fault code.
 * @post On any error return, *result is unchanged.
 * @req{FLT_012}
 */
si32_error_t si32_flt_domain_classify_f(const si32_t fault_code, const si32_t context, si32_t* const result);

/**
 * @brief Guard that inhibits fault recording during deliberate test mode.
 *
 * Returns SI32_TRUE if the fault should be recorded and acted upon.
 * Returns SI32_FALSE (suppress) when @p test_mode_active is SI32_TRUE, so
 * that deliberately injected test faults do not pollute the live DTC log.
 *
 * @param[in] fault_is_real      SI32_TRUE if a real fault was detected.
 * @param[in] test_mode_active   SI32_TRUE if a BIST / EOL test is running.
 * @return SI32_TRUE if the fault should be recorded (fault_is_real is SI32_TRUE and test_mode_active is SI32_FALSE), SI32_FALSE otherwise.
 * @req{FLT_013}
 */
SI32_ATTR_CONST si32_bool_t si32_flt_inhibit_guard_f(const si32_bool_t fault_is_real,
                                                     const si32_bool_t test_mode_active);

/**
 * @brief Compute the priority for capturing a fault freeze-frame record.
 *
 * When multiple faults compete for a single freeze-frame slot, the highest-
 * priority fault wins.  Priority is derived from severity and the fault's
 * age (newer faults at equal severity take precedence).
 *
 *   priority = severity + recency_bonus
 *
 * where recency_bonus is @p max_priority when age == 0, decaying linearly
 * to 0 at age == @p max_age.
 *
 * @param[in]  severity        Fault severity (if < 0, SI32_ERROR_DOMAIN is returned).
 * @param[in]  age             Ticks since the fault was first detected (if < 0, SI32_ERROR_DOMAIN is returned).
 * @param[in]  max_age         Age at which recency bonus reaches 0 (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[in]  max_priority    Maximum priority for a zero-age fault (not validated by the function; must be >= 0).
 * @param[out] result          Pointer to store the computed priority (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (severity < 0, age < 0, or max_age <= 0).
 * @post On success, *result contains the computed fault priority.
 * @post On any error return, *result is unchanged.
 * @req{FLT_014}
 */
si32_error_t si32_flt_freeze_frame_priority_f(const si32_t severity, const si32_t age, const si32_t max_age,
                                              const si32_t max_priority, si32_t* const result);

/**
 * @brief Age a fault entry and return whether it has expired.
 *
 * Safety standards often require that faults which have not recurred within
 * a healing period be automatically cleared.  This function decrements
 * @p age by 1 (to a minimum of 0) and returns SI32_TRUE when it reaches 0,
 * signalling that the fault record can be erased.
 *
 * @param[in,out] age           Pointer to the fault age counter (must be >= 0; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out]    expired       Pointer to store SI32_TRUE when age reaches 0 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *age is decremented (minimum 0) and *expired is set.
 * @post On any error return, *age and *expired are unchanged.
 * @req{FLT_015}
 */
si32_error_t si32_flt_age_step_f(si32_t* const age, si32_bool_t* const expired);

/**
 * @brief Compute a fault isolation mask given a set of failed component bits.
 *
 * Takes a bitmask of failed components (@p failed_mask) and a dependency
 * matrix row for the component under test (@p dep_mask).  Returns the
 * subset of @p dep_mask that is exclusively attributable to dependencies
 * on failed components, used to isolate root-cause failures from
 * consequential failures.
 *
 *   isolation = dep_mask & failed_mask
 *
 * @param[in] failed_mask  Bitmask of currently failed components.
 * @param[in] dep_mask     Dependency mask for the component under test.
 * @return Isolated fault contribution (bitwise AND of inputs).
 * @req{FLT_020}
 */
SI32_ATTR_CONST si32_t si32_flt_isolation_mask_f(const si32_t failed_mask, const si32_t dep_mask);

/** @} */

#endif /* SI32_FAULT_H */
