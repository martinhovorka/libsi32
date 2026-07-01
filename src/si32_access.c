// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_access.c
 * @brief Access control and privilege checking utilities.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_access.h"
#include "si32_types.h"

SI32_ATTR_CONST si32_bool_t si32_acc_capable_f(const si32_t granted_mask, const si32_t required_mask)
{
    return ((granted_mask & required_mask) == required_mask) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_acc_mode_allowed_f(const si32_t current_mode, const si32_t allowed_modes_mask)
{
    const si32_u32_t bit = (si32_u32_t)1 << ((si32_u32_t)(current_mode) & 31U);
    return (((si32_u32_t)allowed_modes_mask & bit) != 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_acc_privilege_ok_f(const si32_t actual_level, const si32_t required_level)
{
    return (actual_level >= required_level) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_acc_escalation_allowed_f(const si32_t from_level, const si32_t allowed_escalation_mask)
{
    const si32_u32_t bit = (si32_u32_t)1 << ((si32_u32_t)from_level & 31U);
    return (((si32_u32_t)allowed_escalation_mask & bit) != 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_error_t si32_acc_lockstep_check_f(const si32_t result_a, const si32_t result_b)
{
    return (result_a == result_b) ? SI32_SUCCESS : SI32_ERROR_INVALID_ARGUMENT;
}

si32_error_t si32_acc_token_consume_f(si32_t* const token_count)
{
    if(token_count == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(*token_count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *token_count -= (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_acc_token_replenish_f(si32_t* const token_count, const si32_t refill, const si32_t max_tokens)
{
    si32_t new_val = (si32_t)0;

    if(token_count == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(refill < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(max_tokens < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(*token_count > (max_tokens - refill))
    {
        new_val = max_tokens;
    }

    else
    {
        new_val = *token_count + refill;
    }

    *token_count = new_val;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_acc_session_valid_f(const si32_t session_id, const si32_t expected_id)
{
    return (session_id == expected_id) ? SI32_TRUE : SI32_FALSE;
}
