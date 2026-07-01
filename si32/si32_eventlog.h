// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_eventlog.h
 * @brief Circular event logging: push, read-by-age, count, and clear.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Circular event log management for recording diagnostic events,
 * fault reports, and audit trails in bounded memory.  This header
 * provides operations to:
 *
 *  - push event words into a fixed-capacity circular buffer;
 *  - read events by age (0 = most recent);
 *  - query the number of valid entries;
 *  - filter pushes by minimum severity threshold;
 *  - detect whether the log has wrapped (overwritten oldest entries);
 *  - track overflow high-water-marks;
 *  - gate freeze-frame captures based on remaining capacity;
 *  - compute tamper-detection hashes over log windows.
 *
 * The log state (head index, count, capacity) is passed via caller-
 * owned scalars; no hidden global buffers are used.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_EVENTLOG_H
#define SI32_EVENTLOG_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup eventlog Event Logging and Traceability Primitives
 *  @brief ISO 26262 / DO-178C traceability helpers for circular event logging,
 *         severity-filtered append, watermark tracking, and freeze-frame
 *         capture gating.  All functions operate on caller-provided buffers
 *         with no dynamic allocation.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_fault.h
 *  @see si32_diag.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                     | Detection                          | Mitigation                        |
 *  |--------------------------------------|----------------------------|------------------------------------|-----------------------------------|
 *  | Circular buffer head/tail corruption | Events lost or duplicated  | Sequence number continuity check   | Protected index with inverse copy |
 *  | Event overwritten before read        | Oldest event silently lost | Overflow flag or count             | Caller polls at sufficient rate   |
 *  | NULL pointer passed                  | No event logged            | NULL check at entry                | Return SI32_ERROR_NULL_POINTER    |
 *  | Timestamp rollover                   | Event ordering ambiguous   | Wrap-safe comparison of timestamps | Sequence number as secondary key  |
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
 *  - Types: CHAR_BIT == 8; type widths match stdint.h definitions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Push an event word into a circular log buffer.
 *
 * Writes @p event at position (*head % capacity) and advances *head by 1.
 * When the buffer is full the oldest entry is overwritten (ring semantics).
 *
 * @param[in]  buf      Pointer to the log word array (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  capacity Number of entries in @p buf (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] head     Pointer to the write-head index (monotonically increasing; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  event    Event word to append.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, buf and *head are updated with the new event.
 * @post On any error return, buf and *head are unchanged.
 * @req{EVL_001}
 */
si32_error_t si32_evl_push_f(si32_t* const buf, si32_t capacity, si32_t* const head, si32_t event);

/**
 * @brief Read an event from a circular log by age (0 = most recent).
 *
 * Retrieves the event written @p age entries ago relative to @p head.
 * Returns SI32_ERROR_OUT_OF_RANGE when @p age < 0 or @p age >= @p capacity.
 *
 * @param[in]  buf      Pointer to the log word array (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  capacity Number of entries in @p buf (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[in]  head     Current write-head index.
 * @param[in]  age      Number of entries back from the most recent (0 = latest; if < 0 or >= capacity, SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[out] result   Pointer to receive the event word (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the event word at the requested age.
 * @post On any error return, *result is unchanged.
 * @req{EVL_002}
 */
si32_error_t si32_evl_read_f(const si32_t* const buf, si32_t capacity, si32_t head, si32_t age, si32_t* const result);

/**
 * @brief Number of valid entries in a circular log.
 *
 * Returns min(@p head, @p capacity).
 *
 * @param[in]  head     Current write-head index.
 * @param[in]  capacity Buffer capacity (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] count    Pointer to receive the valid entry count (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *count contains the number of valid entries (min(head, capacity)).
 * @post On any error return, *count is unchanged.
 * @req{EVL_003}
 */
si32_error_t si32_evl_count_f(si32_t head, si32_t capacity, si32_t* const count);

/**
 * @brief Severity-filtered push: append only when severity >= threshold.
 *
 * Calls si32_evl_push_f only when @p severity >= @p min_severity; otherwise
 * discards the event silently.  Returns SI32_SUCCESS in both cases.
 *
 * @param[in]  buf          Pointer to the log word array (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  capacity     Number of entries in @p buf.
 * @param[out] head         Pointer to the write-head index (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  event        Event word to append.
 * @param[in]  severity     Severity of this event (0 = lowest).
 * @param[in]  min_severity Minimum severity required for logging.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, buf and *head are updated if severity >= min_severity; otherwise unchanged.
 * @post On any error return, buf and *head are unchanged.
 * @req{EVL_004}
 */
si32_error_t si32_evl_push_filtered_f(si32_t* const buf, si32_t capacity, si32_t* const head, si32_t event,
                                      si32_t severity, si32_t min_severity);

/**
 * @brief Test whether the circular log has wrapped (overwritten old entries).
 *
 * Returns SI32_TRUE when @p head >= @p capacity, meaning at least one entry
 * has been overwritten.
 *
 * @param[in] head     Current write-head index.
 * @param[in] capacity Buffer capacity.
 * @return SI32_TRUE if the log has wrapped, SI32_FALSE otherwise.
 * @req{EVL_005}
 */
SI32_ATTR_CONST si32_bool_t si32_evl_wrapped_f(si32_t head, si32_t capacity);

/**
 * @brief Update the event-log overflow high-water-mark.
 *
 * Records the maximum number of events that have accumulated in a monitoring
 * window.  Sets *hwm to @p current when @p current > *hwm.
 *
 * @param[in,out] hwm     Pointer to the high-water-mark accumulator (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]     current Current event count to compare against.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *hwm is updated to max(*hwm, current).
 * @post On any error return, *hwm is unchanged.
 * @req{EVL_006}
 */
si32_error_t si32_evl_hwm_update_f(si32_t* const hwm, si32_t current);

/**
 * @brief Gate a freeze-frame capture: capture only when log is below capacity.
 *
 * Returns SI32_TRUE when @p head < @p capacity (log has free space), indicating
 * that a freeze-frame record can be appended without overwriting.
 *
 * @param[in] head     Current write-head index.
 * @param[in] capacity Buffer capacity.
 * @return SI32_TRUE if space is available, SI32_FALSE if the log is full.
 * @req{EVL_007}
 */
SI32_ATTR_CONST si32_bool_t si32_evl_freeze_gate_f(si32_t head, si32_t capacity);

/**
 * @brief Compute the deterministic XOR fold of a log window for tamper detection.
 *
 * XOR-folds @p window_size entries ending at the most recent entry into a
 * single integrity word stored in *hash.  Provides a lightweight change-
 * detection primitive for safety log monitoring.
 *
 * @param[in]  buf         Pointer to the log word array (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  capacity    Number of entries in @p buf (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[in]  head        Current write-head index.
 * @param[in]  window_size Number of recent entries to hash (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] hash        Pointer to receive the folded hash (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *hash contains the XOR fold of the most recent window_size entries.
 * @post On any error return, *hash is unchanged.
 * @note Complexity: O(window_size). Caller is responsible for bounding window_size to satisfy real-time constraints.
 * @req{EVL_008}
 */
si32_error_t si32_evl_window_hash_f(const si32_t* const buf, si32_t capacity, si32_t head, si32_t window_size,
                                    si32_t* const hash);

/** @} */
#endif /* SI32_EVENTLOG_H */
