// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_eventlog.c
 * @brief Circular event log utilities.
 * @version 1.0.0
 * @date 2026-05-20
 * The log is a flat array of si32_t of @c capacity
 * elements.
 * @c head is the index of the next write position (wraps mod capacity).
 * Events are stored sequentially;
 * reading uses age 0 = most recent.
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_eventlog.h"
#include "si32_types.h"

si32_error_t si32_evl_push_f(si32_t* const buf, const si32_t capacity, si32_t* const head, const si32_t event)
{
    if((buf == SI32_NULL_PTR) || (head == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    buf[*head % capacity] = event;
    (*head)++;
    return SI32_SUCCESS;
}

si32_error_t si32_evl_read_f(const si32_t* const buf, const si32_t capacity, const si32_t head, const si32_t age,
                             si32_t* const result)
{
    si32_t idx = (si32_t)0;

    if((buf == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if((age < (si32_t)0) || (age >= capacity))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    idx = ((head - (si32_t)1 - age) + (capacity * (si32_t)2)) % capacity;
    *result = buf[idx];
    return SI32_SUCCESS;
}

si32_error_t si32_evl_count_f(const si32_t head, const si32_t capacity, si32_t* const count)
{
    if(count == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    /* head == number of events pushed, capped at capacity */
    *count = (head > capacity) ? capacity : head;
    return SI32_SUCCESS;
}

si32_error_t si32_evl_push_filtered_f(si32_t* const buf, const si32_t capacity, si32_t* const head, const si32_t event,
                                      const si32_t severity, const si32_t min_severity)
{
    if(buf == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(head == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    if(severity < min_severity)
    {
        return SI32_SUCCESS;
    }

    return si32_evl_push_f(buf, capacity, head, event);
}

SI32_ATTR_CONST si32_bool_t si32_evl_wrapped_f(const si32_t head, const si32_t capacity)
{
    if(capacity <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    return (head >= capacity) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_evl_hwm_update_f(si32_t* const hwm, const si32_t current)
{
    if(hwm == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current > *hwm)
    {
        *hwm = current;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_evl_freeze_gate_f(const si32_t head, const si32_t capacity)
{
    /* Stop accepting events when log is full */
    if(capacity <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    return (head < capacity) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_evl_window_hash_f(const si32_t* const buf, const si32_t capacity, const si32_t head,
                                    const si32_t window_size, si32_t* const hash)
{
    si32_t i = (si32_t)0;
    si32_u32_t acc = (si32_u32_t)0U;

    if((buf == SI32_NULL_PTR) || (hash == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(window_size <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    acc = 0U;
    for(i = (si32_t)0; i < window_size; i++)
    {
        si32_t idx = ((head - (si32_t)1 - i) + (capacity * (si32_t)2)) % capacity;
        /* FNV-1a style mix */
        acc = (acc ^ (si32_u32_t)buf[idx]) * 16777619U;
    }

    *hash = (si32_t)acc;
    return SI32_SUCCESS;
}
