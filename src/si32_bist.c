// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_bist.c
 * @brief Built-in self-test (BIST) pattern generators and CPU tests.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_bist.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_bist_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

SI32_ATTR_CONST static si32_u8_t internal_u32_eq_u8(const si32_u32_t lhs, const si32_u32_t rhs)
{
    const si32_u32_t diff = lhs ^ rhs;
    const si32_u32_t nz = (diff | ((si32_u32_t)0U - diff)) >> 31U;
    return (si32_u8_t)(nz ^ 1U);
}

si32_error_t si32_bist_march_c_pattern_f(const si32_t address, const si32_t pass_index, const si32_bool_t checkerboard,
                                         si32_t* const pattern, si32_bool_t* const is_write)
{
    si32_t base = (si32_t)0;

    if((pattern == SI32_NULL_PTR) || (is_write == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Checkerboard: alternate 0x55 / 0xAA based on address */
    if(checkerboard == SI32_TRUE)
    {
        base = ((address & (si32_t)1) == (si32_t)0) ? (si32_t)0xAAAAAAAAU : (si32_t)0x55555555;
    }

    else
    {
        base = (si32_t)0x00000000;
    }

    /* March-C- single-operation passes (one read or write per call):
     * pass 0: write base       (initialise)
     * pass 1: read  base       (verify initialisation)
     * pass 2: write ~base      (invert)
     * pass 3: read  ~base      (verify inversion)
     * pass 4: write base       (restore)
     * pass 5: read  base       (verify restoration)
     */
    switch(pass_index)
    {
        case(si32_t)0:
            *is_write = SI32_TRUE;
            *pattern = base;
            break;
        case(si32_t)1:
            *is_write = SI32_FALSE;
            *pattern = base;
            break;
        case(si32_t)2:
            *is_write = SI32_TRUE;
            *pattern = ~base;
            break;
        case(si32_t)3:
            *is_write = SI32_FALSE;
            *pattern = ~base;
            break;
        case(si32_t)4:
            *is_write = SI32_TRUE;
            *pattern = base;
            break;
        case(si32_t)5:
            *is_write = SI32_FALSE;
            *pattern = base;
            break;
        default:
            return SI32_ERROR_OUT_OF_RANGE;
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_bist_walking_ones_f(const si32_t step)
{
    if((step < (si32_t)0) || (step > (si32_t)31))
    {
        return (si32_t)0;
    }
    return si32_bist_from_u32_f((si32_u32_t)1U << (si32_u32_t)step);
}

SI32_ATTR_CONST si32_t si32_bist_walking_zeros_f(const si32_t step)
{
    if((step < (si32_t)0) || (step > (si32_t)31))
    {
        return si32_bist_from_u32_f(~(si32_u32_t)0U);
    }
    return si32_bist_from_u32_f(~((si32_u32_t)1U << (si32_u32_t)step));
}

SI32_ATTR_CONST si32_t si32_bist_address_pattern_f(const si32_t address)
{
    /* XOR address nibbles to produce a simple address-dependent pattern */
    const si32_u32_t a = (si32_u32_t)address;
    return si32_bist_from_u32_f(a ^ (a >> 16U) ^ (a >> 8U) ^ (a >> 24U));
}

si32_error_t si32_bist_checksum_step_f(const si32_t acc, const si32_t word, si32_t* const result)
{
    si32_u32_t sum = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Simple additive checksum -- caller XORs if preferred */
    sum = (si32_u32_t)acc + (si32_u32_t)word;
    *result = si32_bist_from_u32_f(sum);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_bist_canary_check_f(const si32_t value, const si32_t expected)
{
    const si32_u8_t eq = internal_u32_eq_u8((si32_u32_t)value, (si32_u32_t)expected);
    return (si32_bool_t)eq;
}

SI32_ATTR_CONST si32_bool_t si32_bist_complement_pair_ok_f(const si32_t value, const si32_t inv_copy)
{
    const si32_u32_t xu = (si32_u32_t)value ^ (si32_u32_t)inv_copy;
    const si32_u8_t eq = internal_u32_eq_u8(xu, ~(si32_u32_t)0U);
    return (si32_bool_t)eq;
}

SI32_ATTR_CONST si32_bool_t si32_bist_redundant_copy_ok_f(const si32_t original, const si32_t copy)
{
    const si32_u8_t eq = internal_u32_eq_u8((si32_u32_t)original, (si32_u32_t)copy);
    return (si32_bool_t)eq;
}

si32_error_t si32_bist_stack_watermark_remaining_f(const si32_t pattern, const si32_t* const stack, const si32_t count,
                                                   si32_t* const result)
{
    si32_t i = (si32_t)0;

    if((stack == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if(stack[i] != pattern)
        {
            break;
        }
    }

    *result = i;
    return SI32_SUCCESS;
}

si32_error_t si32_bist_cpu_alu_test_f(si32_bool_t* const result)
{
    /* Deterministic ALU check: known constants */
    volatile si32_t a = (si32_t)0x12345678;
    volatile si32_t b = (si32_t)0x87654321U;
    volatile si32_t c_add;
    volatile si32_t c_xor;
    volatile si32_t c_and;
    si32_u8_t ok_add = (si32_u8_t)0U;
    si32_u8_t ok_xor = (si32_u8_t)0U;
    si32_u8_t ok_and = (si32_u8_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    c_add = si32_bist_from_u32_f((si32_u32_t)a + (si32_u32_t)b);
    c_xor = si32_bist_from_u32_f((si32_u32_t)a ^ (si32_u32_t)b);
    c_and = si32_bist_from_u32_f((si32_u32_t)a & (si32_u32_t)b);

    ok_add = internal_u32_eq_u8((si32_u32_t)c_add, (si32_u32_t)0x99999999U);
    ok_xor = internal_u32_eq_u8((si32_u32_t)c_xor, (si32_u32_t)0x95511559U);
    ok_and = internal_u32_eq_u8((si32_u32_t)c_and, (si32_u32_t)0x02244220U);

    {
        si32_u8_t ok_all = ok_add & ok_xor & ok_and;
        *result = (ok_all != (si32_u8_t)0U) ? SI32_TRUE : SI32_FALSE;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_bist_cpu_mul_test_f(si32_bool_t* const result)
{
    volatile si32_t a = (si32_t)0x00001234;
    volatile si32_t b = (si32_t)0x00005678;
    volatile si32_t c;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    c = a * b;
    /* 0x1234 * 0x5678 = 0x6260060 */
    *result = (c == (si32_t)0x06260060) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}
