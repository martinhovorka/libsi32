// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_comqueue.c
 * @brief Communication queue priority, deadline, and sequencing utilities.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_comqueue.h"
#include "si32_types.h"

SI32_ATTR_CONST si32_comparison_t si32_cq_priority_cmp_f(const si32_t prio_a, const si32_t prio_b)
{
    if(prio_a > prio_b)
    {
        return SI32_GREATER;
    }

    if(prio_a < prio_b)
    {
        return SI32_LESS;
    }

    return SI32_EQUAL;
}

SI32_ATTR_CONST si32_bool_t si32_cq_deadline_expired_f(const si32_t now, const si32_t deadline_tick)
{
    return (now >= deadline_tick) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_cq_deadline_compute_f(const si32_t base_tick, const si32_t timeout_ticks, si32_t* const deadline_tick)
{
    if(deadline_tick == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(timeout_ticks < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    {
        const si32_i64_t sum = (si32_i64_t)base_tick + (si32_i64_t)timeout_ticks;
        if(sum > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }
        *deadline_tick = (si32_t)sum;
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_cq_seq_gap_f(const si32_t prev_seq, const si32_t current_seq,
                                              const si32_t expected_delta, const si32_t modulus)
{
    si32_t actual_delta = (si32_t)0;
    si32_u32_t actual_delta_u = (si32_u32_t)0U;
    const si32_u32_t modulus_u = (si32_u32_t)modulus;

    if(modulus <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    actual_delta_u = ((((si32_u32_t)current_seq - (si32_u32_t)prev_seq) % modulus_u) + modulus_u) % modulus_u;
    actual_delta = (si32_t)actual_delta_u;
    return (actual_delta != expected_delta) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_cq_warn_level_f(const si32_t current_depth, const si32_t warn_threshold)
{
    return (current_depth >= warn_threshold) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_cq_aged_priority_f(const si32_t base_priority, const si32_t wait_ticks, const si32_t ticks_per_boost,
                                     const si32_t max_priority, si32_t* const result)
{
    si32_t boosted = (si32_t)0;
    si32_t boost = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(ticks_per_boost <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    boost = wait_ticks / ticks_per_boost;
    {
        const si32_i64_t b = (si32_i64_t)base_priority + (si32_i64_t)boost;
        boosted = (b > (si32_i64_t)max_priority) ? max_priority : (si32_t)b;
    }
    *result = boosted;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_cq_valid_f(const si32_t capacity, const si32_t depth)
{
    if(capacity <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    if(depth < (si32_t)0)
    {
        return SI32_FALSE;
    }

    return (depth <= capacity) ? SI32_TRUE : SI32_FALSE;
}
