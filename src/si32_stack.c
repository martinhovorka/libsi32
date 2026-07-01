// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_stack.c
 * @brief Stack and memory region protection primitives.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_stack.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_stk_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Return the larger of two values. */
SI32_ATTR_CONST static si32_t si32_stk_i32_max_f(void)
{
    return si32_stk_from_u32_f((((si32_u32_t)1U << 31U) - 1U));
}

si32_error_t si32_stk_canary_init_f(const si32_t pattern, si32_t* const canary_out)
{
    if(canary_out == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(pattern == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *canary_out = pattern;
    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_bool_t si32_stk_canary_ok_f(const si32_t* const canary, const si32_t expected_pattern)
{
    if(canary == SI32_NULL_PTR)
    {
        return SI32_FALSE;
    }

    return (*canary == expected_pattern) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_stk_regions_overlap_f(const si32_t base_a, const si32_t size_a, const si32_t base_b,
                                                       const si32_t size_b)
{
    si32_t end_a = (si32_t)0;
    si32_t end_b = (si32_t)0;

    if((size_a <= (si32_t)0) || (size_b <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    /* Guard overflow: if base + size would overflow, clamp */
    {
        const si32_t i32max = si32_stk_i32_max_f();
        end_a = (base_a > (i32max - size_a)) ? i32max : (base_a + size_a);
        end_b = (base_b > (i32max - size_b)) ? i32max : (base_b + size_b);
    }

    /* Disjoint if one ends before the other starts */
    if((end_a <= base_b) || (end_b <= base_a))
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

SI32_ATTR_CONST si32_bool_t si32_stk_region_contained_f(const si32_t container_base, const si32_t container_size,
                                                        const si32_t inner_base, const si32_t inner_size)
{
    si32_t cont_end = (si32_t)0;
    si32_t inner_end = (si32_t)0;
    const si32_t i32max = si32_stk_i32_max_f();

    if((container_size <= (si32_t)0) || (inner_size <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    cont_end = (container_base > (i32max - container_size)) ? i32max : (container_base + container_size);
    inner_end = (inner_base > (i32max - inner_size)) ? i32max : (inner_base + inner_size);

    return ((inner_base >= container_base) && (inner_end <= cont_end)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_stk_hwm_update_f(si32_t* const hwm, const si32_t current_usage)
{
    if(hwm == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current_usage < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(current_usage > *hwm)
    {
        *hwm = current_usage;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_stk_budget_exceeded_f(const si32_t current_usage, const si32_t budget)
{
    return (current_usage > budget) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_stk_fill_remaining_f(const si32_t* const buf, const si32_t capacity, const si32_t fill_pattern,
                                       si32_t* const remaining_words)
{
    si32_t i = (si32_t)0;
    si32_t count = (si32_t)0;

    if((buf == SI32_NULL_PTR) || (remaining_words == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        *remaining_words = (si32_t)0;
        return SI32_SUCCESS;
    }

    count = (si32_t)0;
    for(i = (si32_t)0; i < capacity; i++)
    {
        if(buf[i] == fill_pattern)
        {
            count++;
        }

        else
        {
            break;
        }
    }

    *remaining_words = count;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_stk_frame_valid_f(const si32_t frame_base, const si32_t frame_size)
{
    const si32_t i32max = si32_stk_i32_max_f();

    if(frame_base < (si32_t)0)
    {
        return SI32_FALSE;
    }

    if(frame_size <= (si32_t)0)
    {
        return SI32_FALSE;
    }

    if(frame_base > (i32max - frame_size))
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

si32_error_t si32_stk_guard_intact_count_f(const si32_t* const buf, const si32_t length, const si32_t guard_pattern,
                                           si32_t* const intact_count)
{
    si32_t i = (si32_t)0;

    if((buf == SI32_NULL_PTR) || (intact_count == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(length <= (si32_t)0)
    {
        *intact_count = (si32_t)0;
        return SI32_SUCCESS;
    }

    for(i = (si32_t)0; i < length; i++)
    {
        if(buf[i] != guard_pattern)
        {
            break;
        }
    }

    *intact_count = i;
    return SI32_SUCCESS;
}
