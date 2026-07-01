// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_queue.c
 * @brief Ring-queue index arithmetic and heap index utilities.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_queue.h"
#include "si32_types.h"

/* Ring queue: uses power-of-two capacity; occupancy = (tail - head) mod capacity */

si32_error_t si32_q_occupancy_f(const si32_t head, const si32_t tail, const si32_t capacity, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = (tail - head + capacity) % capacity;
    return SI32_SUCCESS;
}

si32_error_t si32_q_free_slots_f(const si32_t head, const si32_t tail, const si32_t capacity, si32_t* const result)
{
    si32_t occ = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    (void)si32_q_occupancy_f(head, tail, capacity, &occ);

    *result = capacity - (si32_t)1 - occ;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_q_is_empty_f(const si32_t head, const si32_t tail)
{
    return (head == tail) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_q_is_full_f(const si32_t head, const si32_t tail, const si32_t capacity)
{
    if(capacity <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    return (((tail + (si32_t)1) % capacity) == head) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_q_enqueue_slot_f(const si32_t tail, const si32_t capacity, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = tail % capacity;
    return SI32_SUCCESS;
}

si32_error_t si32_q_enqueue_commit_f(const si32_t tail, const si32_t capacity, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = (tail + (si32_t)1) % capacity;
    return SI32_SUCCESS;
}

si32_error_t si32_q_dequeue_slot_f(const si32_t head, const si32_t capacity, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = head % capacity;
    return SI32_SUCCESS;
}

si32_error_t si32_q_dequeue_commit_f(const si32_t head, const si32_t capacity, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = (head + (si32_t)1) % capacity;
    return SI32_SUCCESS;
}

si32_error_t si32_q_peek_slot_f(const si32_t head, const si32_t n, const si32_t capacity, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (head + n) % capacity;
    return SI32_SUCCESS;
}

/* ----- Binary-heap index helpers ----- */

si32_error_t si32_q_heap_parent_f(const si32_t i, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(i <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (i - (si32_t)1) / (si32_t)2;
    return SI32_SUCCESS;
}

si32_error_t si32_q_heap_left_f(const si32_t i, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(i < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(i > (si32_t)1073741822)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = ((si32_t)2 * i) + (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_q_heap_right_f(const si32_t i, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(i < (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(i > (si32_t)1073741822)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = ((si32_t)2 * i) + (si32_t)2;
    return SI32_SUCCESS;
}

si32_error_t si32_q_heap_sift_down_index_f(const si32_t i, const si32_t size, const si32_t* const values,
                                           si32_t* const result)
{
    si32_t left = (si32_t)0;
    si32_t right = (si32_t)0;
    si32_t smallest = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((i < (si32_t)0) || (size <= (si32_t)0))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    left = ((si32_t)2 * i) + (si32_t)1;
    right = ((si32_t)2 * i) + (si32_t)2;
    smallest = i;

    if((left < size) && (values[left] < values[smallest]))
    {
        smallest = left;
    }

    if((right < size) && (values[right] < values[smallest]))
    {
        smallest = right;
    }

    *result = smallest;
    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_bool_t si32_q_heap_bubble_up_needed_f(const si32_t i, const si32_t* const values)
{
    si32_t parent = (si32_t)0;

    if((values == SI32_NULL_PTR) || (i <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    parent = (i - (si32_t)1) / (si32_t)2;
    return (values[i] < values[parent]) ? SI32_TRUE : SI32_FALSE;
}
