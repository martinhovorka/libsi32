// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_diag.h
 * @brief Diagnostic counters: monotonic increment, threshold comparison, and rollover.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Automotive and industrial diagnostic primitives aligned with
 * ISO 14229 (UDS) and OBD-II standards.  This header provides
 * operations to:
 *
 *  - pack and unpack DTC status bytes from individual flag bits;
 *  - advance DTC status through one monitoring cycle;
 *  - mark and query OBD readiness monitor completion;
 *  - update saturating health scores from fault flags;
 *  - debounce diagnostic events with ISO 14229 threshold counters;
 *  - select freeze-frame storage by DTC priority;
 *  - age/heal DTCs with ISO 14229 counter semantics;
 *  - map UDS service results to Negative Response Codes;
 *  - scale raw ADC values to OBD PID units in Q16;
 *  - compute incremental diagnostic snapshot hash updates.
 *
 * All functions are stateless single-step operations; the caller manages
 * DTC tables, counters, and snapshot storage.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_DIAG_H
#define SI32_DIAG_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup diag Diagnostic and Health Management
 *  @brief DTC lifecycle management, OBD readiness monitor tracking, and
 *         health scoring primitives for automotive (OBD/UDS per ISO 15031,
 *         ISO 14229, SAE J1979) and railway (EN 50128) diagnostic systems.
 *
 *  @par DTC status byte
 *  The DTC status byte used throughout this module follows the OBD/UDS
 *  standard layout (8 individual named bits).  Helpers pack and unpack
 *  the four most safety-relevant bits; unused bits are preserved as 0.
 *
 *  Bit positions within the status byte:
 *  - Bit 0 -- testFailed           : current test cycle result
 *  - Bit 1 -- testFailedThisDriveCycle
 *  - Bit 2 -- pendingDTC
 *  - Bit 3 -- confirmedDTC
 *  - Bit 4 -- testNotCompletedSinceLastClear
 *  - Bit 5 -- testFailedSinceLastClear
 *  - Bit 6 -- testNotCompletedThisDriveCycle
 *  - Bit 7 -- warningIndicatorRequested
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_bist.h
 *  @see si32_health.h
 *  @see si32_eventlog.h  Circular event logging: push, read-by-age, count, and clear.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                        | Detection                     | Mitigation                                |
 *  |---------------------------------|-------------------------------|-------------------------------|-------------------------------------------|
 *  | Counter saturated at max        | No further increment possible | Counter == SI32_MAX detection | Caller escalates or resets                |
 *  | Threshold comparison off-by-one | Premature or delayed trip     | Boundary-value unit tests     | Inclusive vs. exclusive clearly specified |
 *  | NULL pointer passed             | No diagnostic recorded        | NULL check at entry           | Return SI32_ERROR_NULL_POINTER            |
 *  | Rollover of monotonic counter   | Age ordering inverted         | Unsigned wrap-safe comparison | (current - stored) style elapsed check    |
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
 *  - Type widths: CHAR_BIT == 8; type widths match stdint.h definitions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/* --- DTC status byte helpers --------------------------------------------- */

/**
 * @brief Pack a DTC status byte from the four primary diagnostic bits.
 *
 * Sets bits 0 (testFailed), 1 (confirmedDTC), 2 (pendingDTC), and
 * 3 (warningIndicatorRequested) according to the boolean inputs in a
 * compressed 4-bit encoding.
 * All other bits are set to 0.
 *
 * @param[in]  test_failed  SI32_TRUE -> bit 0 set.
 * @param[in]  confirmed    SI32_TRUE -> bit 1 set.
 * @param[in]  pending      SI32_TRUE -> bit 2 set.
 * @param[in]  warning      SI32_TRUE -> bit 3 set (warning indicator).
 * @param[out] result       Pointer to store the packed status byte (low 8 bits);
 *                          must not be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER
 *                          is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the packed DTC status byte.
 * @post On any error return, *result is unchanged.
 * @req{DIAG_001}
 */
si32_error_t si32_diag_dtc_status_pack_f(const si32_bool_t test_failed, const si32_bool_t confirmed,
                                         const si32_bool_t pending, const si32_bool_t warning, si32_t* const result);

/**
 * @brief Unpack a DTC status byte into the four primary diagnostic bits.
 *
 * Extracts test_failed from bit 0, confirmed from bit 1, pending
 * from bit 2, and warning from bit 3.
 *
 * @param[in]  status_byte  Packed DTC status byte.
 * @param[out] test_failed  Pointer to store bit 0 (testFailed); must not be
 *                          SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] confirmed    Pointer to store bit 1 (confirmedDTC); must not be
 *                          SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] pending      Pointer to store bit 2 (pendingDTC); must not be
 *                          SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] warning      Pointer to store bit 3 (warningIndicatorRequested); must
 *                          not be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, all four output parameters contain the unpacked bit values.
 * @post On any error return, all output parameters are unchanged.
 * @req{DIAG_002}
 */
si32_error_t si32_diag_dtc_status_unpack_f(const si32_t status_byte, si32_bool_t* const test_failed,
                                           si32_bool_t* const confirmed, si32_bool_t* const pending,
                                           si32_bool_t* const warning);

/**
 * @brief Advance the DTC status byte by one monitoring cycle.
 *
 * Implements the simplified ISO 14229 DTC lifecycle state machine:
 *
 *   If @p clear_request is SI32_TRUE: all bits cleared (-> 0x00).
 *   If @p test_failed is SI32_TRUE and pending is not set: set pendingDTC.
 *   If @p test_failed is SI32_TRUE and pending already set: set confirmedDTC.
 *   If @p test_failed is SI32_FALSE and confirmed is set: clear testFailed,
 *     leave confirmedDTC for ageing by the caller's drive-cycle logic.
 *
 * @param[in]  status_byte    Current DTC status byte.
 * @param[in]  test_failed    SI32_TRUE if the diagnostic test failed this cycle.
 * @param[in]  clear_request  SI32_TRUE if a ClearDTCs request was received.
 * @param[out] result         Pointer to store the updated status byte; must not be
 *                            SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the updated DTC status byte.
 * @post On any error return, *result is unchanged.
 * @req{DIAG_003}
 */
si32_error_t si32_diag_dtc_lifecycle_step_f(const si32_t status_byte, const si32_bool_t test_failed,
                                            const si32_bool_t clear_request, si32_t* const result);

/* --- OBD readiness monitor tracking ------------------------------------- */

/**
 * @brief Mark an OBD readiness monitor bit as complete.
 *
 * Sets bit @p monitor_id in @p readiness, where bit 0 is the first monitor
 * and bit 31 is the thirty-second.  Returns SI32_ERROR_OUT_OF_RANGE if
 * monitor_id > 31.
 *
 * @param[in]  readiness   Current readiness bitmask.
 * @param[in]  monitor_id  Zero-based monitor index; must be in [0, 31], else
 *                         SI32_ERROR_OUT_OF_RANGE is returned.
 * @param[out] result      Pointer to store the updated readiness bitmask; must
 *                         not be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the updated readiness bitmask.
 * @post On any error return, *result is unchanged.
 * @req{DIAG_004}
 */
si32_error_t si32_diag_readiness_set_f(const si32_t readiness, const si32_t monitor_id, si32_t* const result);

/**
 * @brief Test whether all monitors in a required mask are complete.
 *
 * Returns SI32_TRUE if every bit set in @p required_mask is also set
 * in @p readiness.
 *
 * @param[in] readiness     Current readiness bitmask.
 * @param[in] required_mask Bitmask of monitors that must be complete.
 * @return SI32_TRUE if all required monitors are complete, SI32_FALSE otherwise.
 * @req{DIAG_005}
 */
SI32_ATTR_CONST si32_bool_t si32_diag_readiness_all_f(const si32_t readiness, const si32_t required_mask);

/* --- Health scoring ----------------------------------------------------- */

/**
 * @brief Update a saturating health score based on a fault flag.
 *
 * If @p fault is SI32_FALSE (healthy): score += @p incr, clamped to @p hi.
 * If @p fault is SI32_TRUE  (faulted): score -= @p decr, clamped to @p lo.
 *
 * A score near @p hi indicates a healthy component; near @p lo indicates
 * a degraded or failed component.
 *
 * @param[in]  score   Current health score.
 * @param[in]  fault   SI32_TRUE if a fault was detected this cycle.
 * @param[in]  incr    Recovery increment per healthy cycle (must be >= 0;
 *                     not validated by the function).
 * @param[in]  decr    Penalty decrement per fault cycle (must be >= 0;
 *                     not validated by the function).
 * @param[in]  lo      Minimum score (saturation floor).
 * @param[in]  hi      Maximum score (saturation ceiling; must be >= lo;
 *                     not validated by the function).
 * @param[out] result  Pointer to store the updated health score; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the updated health score.
 * @post On any error return, *result is unchanged.
 * @req{DIAG_006}
 */
si32_error_t si32_diag_health_score_step_f(const si32_t score, const si32_bool_t fault, const si32_t incr,
                                           const si32_t decr, const si32_t lo, const si32_t hi, si32_t* const result);

/* --- Event debounce ------------------------------------------------------ */

/**
 * @brief ISO 14229-style threshold-based event debounce step.
 *
 * Increments the counter when @p event is SI32_TRUE (toward @p on_threshold),
 * decrements when SI32_FALSE (toward 0), and updates @p state:
 *
 *   state -> SI32_TRUE  when counter reaches @p on_threshold.
 *   state -> SI32_FALSE when counter reaches 0.
 *
 * Counter is clamped in [0, INT32_MAX].
 *
 * @param[in,out] counter      Pointer to the running debounce counter; must not be
 *                             SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[in]     event        SI32_TRUE if the raw event is currently active.
 * @param[in]     on_threshold Counter threshold to assert SI32_TRUE state (must be > 0;
 *                             not validated by the function).
 * @param[out]    state        Pointer to store the updated debounced output state;
 *                             must not be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER
 *                             is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *counter and *state contain the updated values.
 * @post On any error return, *counter and *state are unchanged.
 * @req{DIAG_007}
 */
si32_error_t si32_diag_event_debounce_step_f(si32_t* const counter, const si32_bool_t event, const si32_t on_threshold,
                                             si32_bool_t* const state);

/* --- Freeze frame priority ----------------------------------------------- */

/**
 * @brief Select the higher-priority DTC for a freeze-frame storage slot.
 *
 * Compares two DTC status bytes and returns the index (0 or 1) of the one
 * that takes precedence for freeze-frame capture.  Priority is determined
 * by the status bits in descending order: testFailed > pendingDTC >
 * confirmedDTC.  Index 0 is preferred on ties.
 *
 * @param[in] status_a DTC status byte for candidate A.
 * @param[in] status_b DTC status byte for candidate B.
 * @return 0 if A shall be stored, 1 if B shall be stored.
 * @req{DIAG_015}
 */
SI32_ATTR_CONST si32_t si32_diag_freeze_frame_priority_f(const si32_t status_a, const si32_t status_b);

/**
 * @brief ISO 14229-compliant DTC aging / healing counter step.
 *
 * Implements the ISO 14229-1 aging mechanism: when @p test_failed is
 * SI32_FALSE (test passed), the aging counter is incremented; when
 * SI32_TRUE, the counter is reset to 0.  The DTC is considered fully healed
 * and can be auto-cleared when @p aging_counter reaches @p aging_threshold.
 *
 * @param[in,out] aging_counter   Pointer to the aging/healing counter; must not be
 *                                SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[in]     test_failed     SI32_TRUE if the monitored function failed this cycle.
 * @param[in]     aging_threshold Number of passing cycles required to heal (must be > 0).
 * @param[out]    healed          Pointer to set to SI32_TRUE when threshold is reached;
 *                                must not be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER
 *                                is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *aging_counter and *healed contain the updated values.
 * @post On any error return, *aging_counter and *healed are unchanged.
 * @req{DIAG_008}
 */
si32_error_t si32_diag_dtc_aging_step_f(si32_t* const aging_counter, const si32_bool_t test_failed,
                                        const si32_t aging_threshold, si32_bool_t* const healed);

/**
 * @brief Map a UDS service result to the appropriate Negative Response Code (NRC).
 *
 * Translates a libsi32 @p result code from a UDS service handler into the
 * standard ISO 14229-1 NRC byte.  Useful for generating NRC-based negative
 * responses without hard-coding NRC constants in service implementations.
 *
 *   SI32_SUCCESS          -> 0x00 (no NRC -- positive response)
 *   SI32_ERROR_INVALID_ARGUMENT / INVALID_FORMAT -> 0x13 (incorrectMessageLengthOrInvalidFormat)
 *   SI32_ERROR_NULL_POINTER / DIVIDE_BY_ZERO / NOT_INVERTIBLE / CONVERGENCE -> 0x22 (conditionsNotCorrect)
 *   SI32_ERROR_OUT_OF_RANGE / DOMAIN / NOT_FOUND -> 0x31 (requestOutOfRange)
 *   SI32_ERROR_OVERFLOW / TRUNCATED -> 0x14 (responseTooLong)
 *   otherwise             -> 0x10 (generalReject)
 *
 * @param[in] result  A libsi32 error code returned by a service handler.
 * @return ISO 14229-1 NRC byte (0x00 = positive response).
 * @req{DIAG_016}
 */
SI32_ATTR_CONST si32_t si32_diag_nrc_f(const si32_error_t result);

/**
 * @brief Scale a raw ADC count to an OBD PID value in Q16 units.
 *
 * Implements the generic OBD Mode $01 scaling formula:
 *   pid_value = (A * raw + B) in Q16
 * where @p a_q16 and @p b_q16 are the PID-specific gain and offset.
 *
 * @param[in]  raw     Raw ADC count.
 * @param[in]  a_q16   Gain factor in Q16 (A).
 * @param[in]  b_q16   Offset in Q16 (B).
 * @param[out] result  Pointer to store the PID value in Q16; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @note The final addition `((raw * a_q16) >> 16) + b_q16` is performed in
 *       `si32_t`; if the result exceeds INT32_MAX or is below INT32_MIN the
 *       value wraps silently.  Callers shall ensure coefficients are chosen
 *       such that the result remains within the representable range.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the scaled PID value.
 * @post On any error return, *result is unchanged.
 * @req{DIAG_009}
 */
si32_error_t si32_diag_obd_pid_scale_q16_f(const si32_t raw, const si32_t a_q16, const si32_t b_q16,
                                           si32_t* const result);

/**
 * @brief One-step hash update for a diagnostic snapshot record.
 *
 * Mixes @p field_value into the running hash @p acc using
 * golden-ratio-based multiplicative hash mixing, producing an
 * integrity hash over a diagnostic snapshot without dynamic allocation.
 *
 * @param[in]  acc          Running hash accumulator (initial value: 0).
 * @param[in]  field_value  Next 32-bit field to mix into the hash.
 * @param[out] result       Pointer to store the updated hash; must not be
 *                          SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the updated hash.
 * @post On any error return, *result is unchanged.
 * @req{DIAG_010}
 */
si32_error_t si32_diag_snapshot_hash_step_f(const si32_t acc, const si32_t field_value, si32_t* const result);

/** @} */

#endif /* SI32_DIAG_H */
