// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_constants.c
 * @brief Implementation of si32_constants.h -- named constants and utilities.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_constants.h"
#include "si32_types.h"

/** @cond INTERNAL */

/*
 * INT32_MIN and INT32_MAX expressed without <limits.h> dependency.
 * Two's-complement: MIN = -(2^31), MAX = 2^31 - 1.
 * Use unsigned arithmetic to avoid signed-overflow UB.
 */
#define SI32_I32_MIN_U32 ((si32_u32_t)1u << 31u)
#define SI32_I32_MAX_U32 (SI32_I32_MIN_U32 - 1u)

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_con_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Return the smaller of two values. */
SI32_ATTR_CONST static si32_t si32_con_i32_min_f(void)
{
    return si32_con_from_u32_f(SI32_I32_MIN_U32);
}

/** @brief Return the larger of two values. */
SI32_ATTR_CONST static si32_t si32_con_i32_max_f(void)
{
    return si32_con_from_u32_f(SI32_I32_MAX_U32);
}

/** @endcond */

SI32_ATTR_CONST si32_t si32_con_minimum_f(void)
{
    return si32_con_i32_min_f();
}

SI32_ATTR_CONST si32_t si32_con_maximum_f(void)
{
    return si32_con_i32_max_f();
}

SI32_ATTR_CONST si32_t si32_con_zero_f(void)
{
    return (si32_t)0;
}

SI32_ATTR_CONST si32_t si32_con_one_f(void)
{
    return (si32_t)1;
}

si32_error_t si32_con_swap_f(si32_t* const a, si32_t* const b)
{
    si32_t tmp = (si32_t)0;

    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    tmp = *a;
    *a = *b;
    *b = tmp;

    return SI32_SUCCESS;
}

SI32_ATTR_CONST SI32_ATTR_RETURNS_NONNULL const char* si32_con_error_string_f(const si32_error_t err)
{
    static const char* const error_strings[] = {
        "Success",      "Null pointer", "Out of range",   "Overflow",       "Invalid argument", "Divide by zero",
        "Domain error", "Not found",    "Not invertible", "Invalid format", "Truncated",        "Convergence failure",
    };

    if((err <= SI32_SUCCESS) && (err >= SI32_ERROR_CONVERGENCE))
    {
        return error_strings[(si32_u32_t)(-((si32_i64_t)err))];
    }

    return "Unknown error code";
}

SI32_ATTR_CONST si32_bool_t si32_con_is_min_f(const si32_t value)
{
    return (value == si32_con_i32_min_f()) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_con_is_max_f(const si32_t value)
{
    return (value == si32_con_i32_max_f()) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_con_sign_f(const si32_t value)
{
    /* sign = (value > 0) - (value < 0). */
    return (value > (si32_t)0 ? (si32_t)1 : (si32_t)0) - (value < (si32_t)0 ? (si32_t)1 : (si32_t)0);
}

si32_error_t si32_con_abs_safe_f(const si32_t value, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value == si32_con_i32_min_f())
    {
        /* abs(INT32_MIN) overflows; saturate to INT32_MAX */
        *result = si32_con_i32_max_f();
    }

    else if(value < (si32_t)0)
    {
        *result = -value;
    }

    else
    {
        *result = value;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_con_clamp_f(const si32_t value, const si32_t lo, const si32_t hi, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(lo > hi)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(value < lo)
    {
        *result = lo;
    }

    else if(value > hi)
    {
        *result = hi;
    }

    else
    {
        *result = value;
    }

    return SI32_SUCCESS;
}
