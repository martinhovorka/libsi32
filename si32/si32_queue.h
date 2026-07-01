// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_queue.h
 * @brief Lock-free ring-queue and priority-queue index arithmetic.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Provides the pure-integer index computations required to implement
 * Single-Producer/Single-Consumer (SPSC) ring queues and binary-heap
 * priority queues without touching memory directly.  All functions operate
 * exclusively on indices and sizes; the actual storage buffer is owned by
 * the caller.
 *
 * This separation allows the arithmetic to be verified and tested
 * independently of buffer access, which is valuable under DO-178C DAL A
 * and ISO 26262 ASIL D where index-management logic is typically subject
 * to full MC/DC coverage.
 *
 * Ring queue assumptions:
 *  - Capacity is a power of two (use si32_buf_size_align_up_f to enforce).
 *  - Head and tail are monotonically increasing modular counters; the
 *    occupied count is always (tail - head) mod (2 * capacity) when the
 *    mirror-bit technique is used.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_QUEUE_H
#define SI32_QUEUE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup queue Ring-Queue and Priority-Queue Index Arithmetic
 *  @brief Lock-free SPSC ring-queue index management and binary-heap helpers.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_buffer.h
 *  @see si32_stack.h
 *  @see si32_comqueue.h  Communication queue helpers: deadline computation and timeout checking.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                                  | Detection                         | Mitigation                         |
 *  |---------------------------------|-----------------------------------------|-----------------------------------|------------------------------------|
 *  | Head/tail index corruption      | Queue appears full or empty incorrectly | Modular index bounds check        | Index always reduced mod capacity  |
 *  | Queue capacity not power-of-two | Modular wrap logic incorrect            | Power-of-two assertion            | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | NULL pointer passed             | No queue operation performed            | NULL check at entry               | Return SI32_ERROR_NULL_POINTER     |
 *  | Producer/consumer race on index | Data loss in SPSC scenario              | Single-writer guarantee by design | Document SPSC usage contract       |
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
 *  - Integer width: CHAR_BIT == 8.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Compute the number of items currently in a ring queue.
 *
 * Uses the waste-one-slot ring design: occupancy = (tail - head + capacity)
 * mod capacity. The result is always in [0, capacity - 1].
 *
 * @param[in]  head      Head index (dequeue position).
 * @param[in]  tail      Tail index (enqueue position).
 * @param[in]  capacity  Queue capacity (must be > 0).
 * @param[out] result    Pointer to store the number of occupied slots.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre capacity > 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_001}
 */
si32_error_t si32_q_occupancy_f(const si32_t head, const si32_t tail, const si32_t capacity, si32_t* const result);

/**
 * @brief Compute the number of free slots in a ring queue.
 *
 * free = capacity - 1 - occupancy.
 *
 * @param[in]  head      Head counter.
 * @param[in]  tail      Tail counter.
 * @param[in]  capacity  Queue capacity (must be a power of two and > 0).
 * @param[out] result    Pointer to store the number of free slots.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre capacity > 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_002}
 */
si32_error_t si32_q_free_slots_f(const si32_t head, const si32_t tail, const si32_t capacity, si32_t* const result);

/**
 * @brief Test whether a ring queue is empty.
 *
 * @param[in] head      Head counter.
 * @param[in] tail      Tail counter.
 * @return SI32_TRUE if head == tail (queue empty), SI32_FALSE otherwise (queue has items).
 * @req{Q_003}
 */
SI32_ATTR_CONST si32_bool_t si32_q_is_empty_f(const si32_t head, const si32_t tail);

/**
 * @brief Test whether a ring queue is full.
 *
 * @param[in] head      Head counter.
 * @param[in] tail      Tail counter.
 * @param[in] capacity  Queue capacity (must be a power of two and > 0).
 * @return SI32_TRUE if the queue is full (occupancy == capacity - 1), SI32_FALSE otherwise (free slots remain).
 * @req{Q_004}
 */
SI32_ATTR_CONST si32_bool_t si32_q_is_full_f(const si32_t head, const si32_t tail, const si32_t capacity);

/**
 * @brief Compute the storage array index for a ring-queue enqueue operation.
 *
 * Returns the slot index (in [0, capacity - 1]) where the next item shall
 * be written, without advancing the tail.  The caller writes the item, then
 * calls si32_q_enqueue_commit_f to advance the tail.
 *
 * @param[in]  tail      Current tail counter.
 * @param[in]  capacity  Queue capacity (must be a power of two and > 0).
 * @param[out] result    Pointer to store the write slot index.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre capacity > 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_005}
 */
si32_error_t si32_q_enqueue_slot_f(const si32_t tail, const si32_t capacity, si32_t* const result);

/**
 * @brief Advance the tail counter after a successful enqueue.
 *
 * Increments the tail counter modulo (2 * capacity) to complete the
 * enqueue operation (mirror-bit increment).
 *
 * @param[in]  tail      Current tail counter.
 * @param[in]  capacity  Queue capacity (must be a power of two and > 0).
 * @param[out] result    Pointer to store the updated tail counter.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre capacity > 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_006}
 */
si32_error_t si32_q_enqueue_commit_f(const si32_t tail, const si32_t capacity, si32_t* const result);

/**
 * @brief Compute the storage array index for a ring-queue dequeue operation.
 *
 * Returns the slot index (in [0, capacity - 1]) from which the next item
 * shall be read, without advancing the head.  The caller reads the item,
 * then calls si32_q_dequeue_commit_f.
 *
 * @param[in]  head      Current head counter.
 * @param[in]  capacity  Queue capacity (must be a power of two and > 0).
 * @param[out] result    Pointer to store the read slot index.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre capacity > 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_007}
 */
si32_error_t si32_q_dequeue_slot_f(const si32_t head, const si32_t capacity, si32_t* const result);

/**
 * @brief Advance the head counter after a successful dequeue.
 *
 * @param[in]  head      Current head counter.
 * @param[in]  capacity  Queue capacity (must be a power of two and > 0).
 * @param[out] result    Pointer to store the updated head counter.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre capacity > 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_008}
 */
si32_error_t si32_q_dequeue_commit_f(const si32_t head, const si32_t capacity, si32_t* const result);

/**
 * @brief Peek at the Nth item in the queue (without dequeuing).
 *
 * Computes the storage array index for the item @p n positions ahead of
 * the head (0 = front, occupancy - 1 = back).
 *
 * @param[in]  head      Current head counter.
 * @param[in]  n         Peek offset from head (0 = front item; must be >= 0).
 * @param[in]  capacity  Queue capacity (must be a power of two and > 0).
 * @param[out] result    Pointer to store the storage array index.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre capacity > 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @pre n >= 0 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_009}
 */
si32_error_t si32_q_peek_slot_f(const si32_t head, const si32_t n, const si32_t capacity, si32_t* const result);

/* ----- Binary-heap (priority-queue) index helpers ----------------------- */

/**
 * @brief Compute the parent index of a node in a binary heap.
 *
 * Binary heaps store the parent of node i at index (i - 1) / 2.
 * The root (index 0) has no parent; returns SI32_ERROR_OUT_OF_RANGE for i == 0.
 *
 * @param[in]  i       Node index (must be > 0).
 * @param[out] result  Pointer to store the parent index.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre i > 0 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_010}
 */
si32_error_t si32_q_heap_parent_f(const si32_t i, si32_t* const result);

/**
 * @brief Compute the left-child index of a node in a binary heap.
 *
 * Left child of node i is at index 2i + 1.
 *
 * @param[in]  i       Node index (must be >= 0).
 * @param[out] result  Pointer to store the left-child index.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre i >= 0 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_011}
 */
si32_error_t si32_q_heap_left_f(const si32_t i, si32_t* const result);

/**
 * @brief Compute the right-child index of a node in a binary heap.
 *
 * Right child of node i is at index 2i + 2.
 *
 * @param[in]  i       Node index (must be >= 0).
 * @param[out] result  Pointer to store the right-child index.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre i >= 0 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{Q_012}
 */
si32_error_t si32_q_heap_right_f(const si32_t i, si32_t* const result);

/**
 * @brief Determine which child a node shall swap with during sift-down.
 *
 * Given a min-heap of @p size elements, tests whether the left child, right
 * child, or neither is smaller than the parent.  Returns the index of the
 * smallest child that violates the min-heap property, or the node's own
 * index if no swap is needed (node is a leaf or already satisfies min-heap).
 *
 * @param[in]  i        Index of the node to sift down.
 * @param[in]  size     Current heap size (number of valid elements).
 * @param[in]  values   The heap value array (must not be NULL).
 * @param[out] result   Pointer to store the index of the child to swap with,
 *                      or i itself if no swap is needed.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre i >= 0 AND size > 0 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @note Complexity: O(log n) where n is the heap size.
 * @req{Q_013}
 */
si32_error_t si32_q_heap_sift_down_index_f(const si32_t i, const si32_t size, const si32_t* const values,
                                           si32_t* const result);

/**
 * @brief Determine whether a node shall bubble up during heap insertion.
 *
 * Returns SI32_TRUE if the value at index @p i is less than its
 * parent's value (min-heap property violation -- bubble up needed).
 *
 * @param[in] i       Index of the newly inserted node (must be > 0).
 * @param[in] values  The heap value array (must not be NULL).
 * @pre values != SI32_NULL_PTR (advisory — ATTR_PURE has no error return; behavior is undefined if NULL).
 * @note If values is SI32_NULL_PTR, behavior is undefined; no runtime check is possible for ATTR_PURE functions.
 * @return SI32_TRUE if a bubble-up swap is needed, SI32_FALSE if heap property already satisfied.
 * @req{Q_014}
 */
SI32_ATTR_PURE si32_bool_t si32_q_heap_bubble_up_needed_f(const si32_t i, const si32_t* const values);

/** @} */

#endif /* SI32_QUEUE_H */
