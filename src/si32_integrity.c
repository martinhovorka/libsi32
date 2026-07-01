// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_integrity.c
 * @brief Software self-integrity and control-flow checking.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_integrity.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_int_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

si32_error_t si32_int_checkpoint_step_f(si32_t* const signature, si32_t checkpoint_id)
{
    if(signature == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(checkpoint_id == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *signature = si32_int_from_u32_f((si32_u32_t)*signature ^ (si32_u32_t)checkpoint_id);
    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_bool_t si32_int_signature_ok_f(const si32_t* const signature, si32_t golden)
{
    if(signature == SI32_NULL_PTR)
    {
        return SI32_FALSE;
    }

    return (*signature == golden) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_int_signature_reset_f(si32_t* const signature)
{
    if(signature == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *signature = (si32_t)0;
    return SI32_SUCCESS;
}

si32_error_t si32_int_sequence_step_f(si32_t* const expected_id, si32_t observed_id)
{
    if(expected_id == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(observed_id != *expected_id)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(*expected_id == (si32_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *expected_id += (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_int_wcet_consume_f(si32_t* const remaining_budget, si32_t cost, si32_bool_t* const overrun)
{
    if((remaining_budget == SI32_NULL_PTR) || (overrun == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_t local_cost = (cost < (si32_t)0) ? (si32_t)0 : cost;

        if(local_cost >= *remaining_budget)
        {
            *remaining_budget = (si32_t)0;
            *overrun = SI32_TRUE;
        }

        else
        {
            *remaining_budget -= local_cost;
            *overrun = SI32_FALSE;
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_int_wcet_replenish_f(si32_t* const remaining_budget, si32_t capacity)
{
    if(remaining_budget == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *remaining_budget = capacity;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_error_t si32_int_assert_f(si32_bool_t condition, si32_t severity_level)
{
    if(condition == SI32_TRUE)
    {
        return SI32_SUCCESS;
    }

    switch(severity_level)
    {
        case 0:
            return SI32_ERROR_NOT_FOUND; /* info */
        case 1:
            return SI32_ERROR_OUT_OF_RANGE; /* warning */
        case 2:
            return SI32_ERROR_INVALID_ARGUMENT; /* error */
        default:
            return SI32_ERROR_DOMAIN; /* fatal */
    }
}

SI32_ATTR_CONST si32_error_t si32_int_unreachable_f(void)
{
    return SI32_ERROR_DOMAIN;
}

si32_error_t si32_int_golden_compute_f(const si32_t* const ids, si32_t count, si32_t* const golden)
{
    si32_t i = (si32_t)0;
    si32_t sig = (si32_t)0;
    if((ids == SI32_NULL_PTR) || (golden == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    sig = (si32_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        if(ids[i] == (si32_t)0)
        {
            return SI32_ERROR_DOMAIN;
        }

        sig = si32_int_from_u32_f((si32_u32_t)sig ^ (si32_u32_t)ids[i]);
    }

    *golden = sig;
    return SI32_SUCCESS;
}
