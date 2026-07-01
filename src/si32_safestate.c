// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_safestate.c
 * @brief Safe-state machine transition and guard utilities.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_safestate.h"
#include "si32_types.h"

SI32_ATTR_PURE si32_bool_t si32_ss_transition_allowed_f(const si32_t* const table, const si32_t state_count,
                                                        const si32_t from_state, const si32_t to_state)
{
    si32_t row_offset = (si32_t)0;

    if(table == SI32_NULL_PTR)
    {
        return SI32_FALSE;
    }

    if((state_count <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    if((from_state < (si32_t)0) || (from_state >= state_count))
    {
        return SI32_FALSE;
    }

    if((to_state < (si32_t)0) || (to_state >= state_count))
    {
        return SI32_FALSE;
    }

    /* table is a row-major bitmask: table[from_state] is the allowed-destinations mask */
    row_offset = from_state;
    {
        const si32_u32_t bit = (si32_u32_t)1 << ((si32_u32_t)to_state & 31U);
        return (((si32_u32_t)table[row_offset] & bit) != 0U) ? SI32_TRUE : SI32_FALSE;
    }
}

SI32_ATTR_CONST si32_bool_t si32_ss_state_forbidden_f(const si32_t state, const si32_t forbidden_mask)
{
    if(state < (si32_t)0)
    {
        return SI32_FALSE;
    }
    {
        const si32_u32_t bit = (si32_u32_t)1 << ((si32_u32_t)state & 31U);
        return (((si32_u32_t)forbidden_mask & bit) != 0U) ? SI32_TRUE : SI32_FALSE;
    }
}

SI32_ATTR_CONST si32_bool_t si32_ss_dwell_ok_f(const si32_t ticks_in_state, const si32_t min_dwell_ticks)
{
    return (ticks_in_state >= min_dwell_ticks) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_ss_dwell_step_f(si32_t* const dwell_ticks, const si32_bool_t state_changed)
{
    if(dwell_ticks == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(state_changed == SI32_TRUE)
    {
        *dwell_ticks = (si32_t)0;
    }

    else
    {
        if(*dwell_ticks < (si32_t)2147483647)
        {
            *dwell_ticks = *dwell_ticks + (si32_t)1;
        }
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_ss_is_safe_f(const si32_t current_state, const si32_t safe_state_mask)
{
    if(current_state < (si32_t)0)
    {
        return SI32_FALSE;
    }
    {
        const si32_u32_t bit = (si32_u32_t)1 << ((si32_u32_t)current_state & 31U);
        return (((si32_u32_t)safe_state_mask & bit) != 0U) ? SI32_TRUE : SI32_FALSE;
    }
}

SI32_ATTR_CONST si32_bool_t si32_ss_guard_and_f(const si32_t conditions_mask, const si32_t required_mask)
{
    return ((conditions_mask & required_mask) == required_mask) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_ss_guard_or_f(const si32_t conditions_mask, const si32_t required_mask)
{
    return ((conditions_mask & required_mask) != (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_ss_recheck_budget_f(const si32_t ticks_in_state, const si32_t max_dwell_ticks,
                                      si32_t* const remaining)
{
    if(remaining == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(max_dwell_ticks < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *remaining = max_dwell_ticks - ticks_in_state;
    if(*remaining < (si32_t)0)
    {
        *remaining = (si32_t)0;
    }

    return SI32_SUCCESS;
}
