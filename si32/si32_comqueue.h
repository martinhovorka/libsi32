// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_comqueue.h
 * @brief Communication queue helpers: deadline computation and timeout checking.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Communication queue management helpers for AUTOSAR COM, CAN, and
 * message-passing systems.  This header provides operations to:
 *
 *  - compare message priorities for queue ordering decisions;
 *  - test whether a message has exceeded its reception deadline;
 *  - compute absolute deadlines from base timestamps and timeouts;
 *  - detect sequence gaps in AUTOSAR COM I-PDU streams;
 *  - check queue fullness against a warning threshold;
 *  - promote message priority based on age (priority aging);
 *  - validate queue capacity and depth for consistency.
 *
 * All functions operate on scalar tick/counter values and are suitable
 * for cyclic scheduling contexts without dynamic allocation.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_COMQUEUE_H
#define SI32_COMQUEUE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup comqueue AUTOSAR/OSEK Communication Queue Safety Helpers
 *  @brief AUTOSAR COM / OSEK OS message-safety helpers for priority ordering,
 *         deadline-aware expiry, sequence-gap detection, and fullness-threshold
 *         monitoring.  All functions are pure and reentrant.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @see si32_queue.h
 *  @see si32_buffer.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                        | Effect                                   | Detection                        | Mitigation                          |
 *  |-------------------------------------|------------------------------------------|----------------------------------|-------------------------------------|
 *  | Deadline wrap-around missed         | Timeout never fires or fires immediately | Unsigned elapsed-time comparison | Wrap-safe (now - start) >= timeout  |
 *  | Priority inversion in ordering      | Lower-priority message delivered first   | Priority field validation        | Monotonic sequence number tie-break |
 *  | NULL pointer passed                 | No queue operation performed             | NULL check at entry              | Return SI32_ERROR_NULL_POINTER      |
 *  | Counter overflow in sequence number | Duplicate sequence detection fails       | 32-bit wrap-safe comparison      | Accept wrap as valid ordering       |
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
 *  - Compiler flags: @c -std=c99 -Wall -Wextra; 64-bit widening via @c si32_i64_t requires no special flags on ILP32/LP64 targets.
 *  - CHAR_BIT == 8 (required for correct type-width interpretation).
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Compare two message priorities for queue ordering.
 *
 * Returns SI32_GREATER when @p prio_a > @p prio_b (higher number = higher
 * priority), SI32_EQUAL when equal, SI32_LESS otherwise.  Suitable for use
 * as a comparator in a binary-heap priority queue.
 *
 * @param[in] prio_a First message priority.
 * @param[in] prio_b Second message priority.
 * @return SI32_GREATER, SI32_EQUAL, or SI32_LESS.
 * @req{CQ_001}
 */
SI32_ATTR_CONST si32_comparison_t si32_cq_priority_cmp_f(si32_t prio_a, si32_t prio_b);

/**
 * @brief Test whether a message has exceeded its reception deadline.
 *
 * Returns SI32_TRUE when @p now >= @p deadline_tick, indicating the message
 * shall be discarded or reported as an error.
 *
 * @param[in] now           Current system tick.
 * @param[in] deadline_tick Absolute reception deadline.
 * @return SI32_TRUE if the deadline has passed, SI32_FALSE otherwise.
 * @req{CQ_002}
 */
SI32_ATTR_CONST si32_bool_t si32_cq_deadline_expired_f(si32_t now, si32_t deadline_tick);

/**
 * @brief Compute the absolute deadline from a base timestamp and a timeout.
 *
 * Result = @p base_tick + @p timeout_ticks with overflow check.
 *
 * @param[in]  base_tick      Timestamp when the message was received.
 * @param[in]  timeout_ticks  Message lifetime in ticks; if negative, SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[out] deadline_tick  Pointer to receive the computed deadline; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_OVERFLOW.
 * @post On success, *deadline_tick == base_tick + timeout_ticks.
 * @post On any error return, *deadline_tick is unchanged.
 * @req{CQ_003}
 */
si32_error_t si32_cq_deadline_compute_f(si32_t base_tick, si32_t timeout_ticks, si32_t* const deadline_tick);

/**
 * @brief Detect a message sequence gap in an AUTOSAR COM I-PDU.
 *
 * Returns SI32_TRUE when the modular difference
 * (@p current_seq - @p prev_seq) mod @p modulus is not equal to
 * @p expected_delta, signalling a lost or repeated message.
 *
 * @param[in] prev_seq       Sequence counter of the last accepted message.
 * @param[in] current_seq    Sequence counter of the incoming message.
 * @param[in] expected_delta Expected increment (normally 1).
 * @param[in] modulus        Wrap-around modulus for the counter (must be > 1).
 * @pre modulus > 1 (not validated by the function). If modulus <= 0, the result is undefined behavior; if modulus == 1, a gap is always reported.
 * @return SI32_TRUE if a gap is detected, SI32_FALSE if the sequence is valid.
 * @req{CQ_004}
 */
SI32_ATTR_CONST si32_bool_t si32_cq_seq_gap_f(si32_t prev_seq, si32_t current_seq, si32_t expected_delta,
                                              si32_t modulus);

/**
 * @brief Test whether a queue has reached its fullness warning threshold.
 *
 * Returns SI32_TRUE when @p current_depth >= @p warn_threshold, allowing the
 * sender to apply back-pressure before the queue overflows.
 *
 * @param[in] current_depth  Number of items currently in the queue.
 * @param[in] warn_threshold Threshold at which a warning shall be raised.
 * @return SI32_TRUE if the queue is at or above the warning level.
 * @req{CQ_005}
 */
SI32_ATTR_CONST si32_bool_t si32_cq_warn_level_f(si32_t current_depth, si32_t warn_threshold);

/**
 * @brief Compute effective priority with age-based promotion.
 *
 * Promotes a message's effective priority by 1 for every @p ticks_per_boost
 * ticks it has waited (anti-starvation), capped at @p max_priority.
 *
 * @param[in]  base_priority   Original message priority.
 * @param[in]  wait_ticks      Ticks the message has been queued.
 * @param[in]  ticks_per_boost Ticks required for each priority increment; if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[in]  max_priority    Maximum effective priority cap.
 * @param[out] result          Pointer to receive the promoted priority; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result >= base_priority and *result <= max_priority.
 * @post On any error return, *result is unchanged.
 * @req{CQ_006}
 */
si32_error_t si32_cq_aged_priority_f(si32_t base_priority, si32_t wait_ticks, si32_t ticks_per_boost,
                                     si32_t max_priority, si32_t* const result);

/**
 * @brief Validate a queue capacity and depth for consistency.
 *
 * Returns SI32_TRUE when @p capacity > 0 and 0 <= @p depth <= @p capacity.
 *
 * @param[in] capacity Maximum queue capacity.
 * @param[in] depth    Current queue occupancy.
 * @return SI32_TRUE if the queue parameters are consistent.
 * @req{CQ_007}
 */
SI32_ATTR_CONST si32_bool_t si32_cq_valid_f(si32_t capacity, si32_t depth);

/** @} */
#endif /* SI32_COMQUEUE_H */
