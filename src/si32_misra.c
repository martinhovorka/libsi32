// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_misra.c
 * @brief Implementation of si32_misra.h -- MISRA C:2012 safety helpers.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_misra.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* INT32_MAX without <limits.h> */
#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/** @endcond */


SI32_ATTR_CONST si32_bool_t si32_msr_to_bool_f(const si32_t value)
{
    return (value != (si32_t)0) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_msr_narrow_u8_f(const si32_t value, si32_u8_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((value < (si32_t)0) || (value > (si32_t)255))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (si32_u8_t)(si32_u32_t)value;
    return SI32_SUCCESS;
}

si32_error_t si32_msr_narrow_u16_f(const si32_t value, si32_u16_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((value < (si32_t)0) || (value > (si32_t)65535))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (si32_u16_t)(si32_u32_t)value;
    return SI32_SUCCESS;
}

si32_error_t si32_msr_mul_add_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    si32_i64_t prod = (si32_i64_t)0;
    si32_i64_t sum = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    prod = (si32_i64_t)a * (si32_i64_t)b;
    sum = prod + (si32_i64_t)c;

    if((sum > SI32_I64_BOUND_MAX) || (sum < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_msr_index_ok_f(const si32_t index, const si32_t length)
{
    return ((index >= (si32_t)0) && (index < length)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_msr_ptr_ok_f(const void* const ptr)
{
    return (ptr != SI32_NULL_PTR) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_error_t si32_msr_default_branch_f(void)
{
    return SI32_ERROR_INVALID_ARGUMENT;
}

SI32_ATTR_CONST si32_bool_t si32_msr_same_width_f(const si32_t a, const si32_t b)
{
    /* "Same width": both use the same number of bits to represent their value * (i.e., same floor(log2(|a|)) when both
     * non-zero and positive). * Interpret as: both have identical bit-width representation. * Most practical usage:
     * ensure no implicit width-change in operations. */
    si32_u32_t ua = (a < (si32_t)0) ? (-(si32_u32_t)a - 1U) : (si32_u32_t)a;
    si32_u32_t ub = (b < (si32_t)0) ? (-(si32_u32_t)b - 1U) : (si32_u32_t)b;

    /* Compare number of significant bits */
    si32_u32_t lza = 0U;
    si32_u32_t lzb = 0U;
    si32_u32_t va = ua;
    si32_u32_t vb = ub;

    if(va == 0U)
    {
        lza = 32U;
    }

    else
    {
        while((va & 0x80000000U) == 0U)
        {
            lza++;
            va <<= 1U;
        }
    }

    if(vb == 0U)
    {
        lzb = 32U;
    }

    else
    {
        while((vb & 0x80000000U) == 0U)
        {
            lzb++;
            vb <<= 1U;
        }
    }

    return (lza == lzb) ? SI32_TRUE : SI32_FALSE;
}
