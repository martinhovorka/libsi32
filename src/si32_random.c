// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_random.c
 * @brief Pseudo-random number generation, bounded sampling, and whitening.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_random.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_rnd_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

SI32_ATTR_CONST si32_t si32_rnd_seed_mix_f(const si32_t seed)
{
    si32_u32_t x = (si32_u32_t)seed;
    x ^= x >> 16U;
    x = (si32_u32_t)(x * 0x45d9f3bUL);
    x ^= x >> 16U;
    return (si32_t)x;
}

SI32_ATTR_CONST si32_t si32_rnd_splitmix32_step_f(const si32_t state)
{
    si32_u32_t x = (si32_u32_t)state + 0x9e3779b9U;
    si32_u32_t mixed = (si32_u32_t)0U;
    x = (si32_u32_t)((x ^ (x >> 16U)) * 0x85ebca6bUL);
    x = (si32_u32_t)((x ^ (x >> 13U)) * 0xc2b2ae35UL);
    mixed = x ^ (x >> 16U);
    return si32_rnd_from_u32_f(mixed);
}

SI32_ATTR_CONST si32_t si32_rnd_pcg_jump_f(const si32_t state, const si32_t delta)
{
    si32_u32_t s = (si32_u32_t)state;
    si32_u32_t acc_mult = 1U;
    si32_u32_t acc_plus = 0U;
    si32_u32_t cur_mult = 1664525U;
    si32_u32_t cur_plus = 1013904223U;
    si32_u32_t d = (si32_u32_t)delta;
    si32_u32_t jumped = (si32_u32_t)0U;
    while(d > 0U)
    {
        if((d & 1U) != 0U)
        {
            acc_mult *= cur_mult;
            acc_plus = (acc_plus * cur_mult) + cur_plus;
        }

        cur_plus = (cur_mult + 1U) * cur_plus;
        cur_mult *= cur_mult;
        d >>= 1U;
    }

    jumped = (acc_mult * s) + acc_plus;
    return si32_rnd_from_u32_f(jumped);
}

si32_error_t si32_rnd_rand_bounded_f(const si32_t state, const si32_t bound, si32_t* const next_state,
                                     si32_t* const result)
{
    si32_u32_t x = (si32_u32_t)0U;
    if((next_state == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(bound <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *next_state = si32_rnd_splitmix32_step_f(state);
    x = (si32_u32_t)(*next_state);
    *result = si32_rnd_from_u32_f(x % (si32_u32_t)bound);
    return SI32_SUCCESS;
}

si32_error_t si32_rnd_rand_range_f(const si32_t state, const si32_t minimum, const si32_t maximum,
                                   si32_t* const next_state, si32_t* const result)
{
    si32_i64_t span_i64 = (si32_i64_t)0;
    si32_u32_t state_u32 = (si32_u32_t)0U;
    si32_u32_t offset_u32 = (si32_u32_t)0U;
    si32_u32_t span_u32 = (si32_u32_t)0U;
    if((next_state == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(minimum > maximum)
    {
        return SI32_ERROR_DOMAIN;
    }

    span_i64 = ((si32_i64_t)maximum - (si32_i64_t)minimum) + (si32_i64_t)1;

    *next_state = si32_rnd_splitmix32_step_f(state);
    state_u32 = (si32_u32_t)*next_state;

    if(span_i64 == (si32_i64_t)4294967296LL)
    {
        *result = si32_rnd_from_u32_f((si32_u32_t)minimum + state_u32);
    }
    else
    {
        span_u32 = (si32_u32_t)span_i64;
        offset_u32 = state_u32 % span_u32;
        *result = si32_rnd_from_u32_f((si32_u32_t)minimum + offset_u32);
    }
    return SI32_SUCCESS;
}

si32_error_t si32_rnd_rand_bool_f(const si32_t state, si32_t* const next_state, si32_bool_t* const result)
{
    if((next_state == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *next_state = si32_rnd_splitmix32_step_f(state);
    *result = (((si32_u32_t)*next_state & 1U) != 0U) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_rnd_rand_mask_f(const si32_t state, const si32_t width, si32_t* const next_state,
                                  si32_t* const result)
{
    si32_u32_t mask = (si32_u32_t)0U;
    if((next_state == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((width < (si32_t)1) || (width > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *next_state = si32_rnd_splitmix32_step_f(state);
    {
        si32_u32_t shift = (si32_u32_t)width; /* validated to [1,31] above */
        mask = ((si32_u32_t)1U << shift) - (si32_u32_t)1U;
    }
    *result = si32_rnd_from_u32_f((si32_u32_t)*next_state & mask);
    return SI32_SUCCESS;
}

si32_error_t si32_rnd_shuffle_step_f(si32_t* const values, const si32_t count, const si32_t index, const si32_t state,
                                     si32_t* const next_state)
{
    si32_t j = (si32_t)0;
    si32_t offset = (si32_t)0;
    si32_t remaining = (si32_t)0;
    si32_t tmp = (si32_t)0;
    if((values == SI32_NULL_PTR) || (next_state == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((count < (si32_t)2) || (index < (si32_t)1) || (index >= count))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *next_state = si32_rnd_splitmix32_step_f(state);
    remaining = index + (si32_t)1;
    offset = si32_rnd_from_u32_f((si32_u32_t)*next_state % (si32_u32_t)remaining);
    j = offset;
    tmp = values[index];
    values[index] = values[j];
    values[j] = tmp;
    return SI32_SUCCESS;
}

si32_error_t si32_rnd_sample_discrete_q16_f(const si32_t* const cumulative_q16, const si32_t count,
                                            const si32_t ticket_q16, si32_t* const result)
{
    si32_t i = (si32_t)0;
    if((cumulative_q16 == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if(ticket_q16 < cumulative_q16[i])
        {
            *result = i;
            return SI32_SUCCESS;
        }
    }

    *result = count - (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_rnd_choose_index_from_hash_f(const si32_t hash, const si32_t count, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = si32_rnd_from_u32_f((si32_u32_t)hash % (si32_u32_t)count);
    return SI32_SUCCESS;
}

si32_error_t si32_rnd_xorshift32_step_f(si32_t* const state)
{
    si32_u32_t x = (si32_u32_t)0U;
    if(state == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    x = (si32_u32_t)*state;
    if(x == 0U)
    {
        x = 1U;
    }

    x ^= x << 13U;
    x ^= x >> 17U;
    x ^= x << 5U;
    *state = (si32_t)x;
    return SI32_SUCCESS;
}

si32_error_t si32_rnd_whitening_step_f(const si32_t raw_bits, const si32_t bit_a, const si32_t bit_b,
                                       si32_t* const out_bit)
{
    si32_t a = (si32_t)0;
    si32_t b = (si32_t)0;
    si32_u32_t raw = (si32_u32_t)0U;
    si32_u32_t shift_a = (si32_u32_t)0U;
    si32_u32_t shift_b = (si32_u32_t)0U;
    if(out_bit == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((bit_a < (si32_t)0) || (bit_a > (si32_t)31) || (bit_b < (si32_t)0) || (bit_b > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    raw = (si32_u32_t)raw_bits;
    shift_a = ((si32_u32_t)bit_a) & 31U;
    shift_b = ((si32_u32_t)bit_b) & 31U;

    a = si32_rnd_from_u32_f((raw >> shift_a) & 1U);
    b = si32_rnd_from_u32_f((raw >> shift_b) & 1U);
    if(a == b)
    {
        *out_bit = (si32_t)(-1);
    }
    else
    {
        *out_bit = a; /* von Neumann: output first bit of differing pair */
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_rnd_bernoulli_q16_f(const si32_t ticket, const si32_t prob_q16)
{
    return ((si32_u32_t)ticket < (si32_u32_t)prob_q16) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_rnd_reservoir_step_f(si32_t* const reservoir, const si32_t candidate, const si32_t n,
                                       const si32_t ticket)
{
    if(reservoir == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if((si32_u32_t)ticket % (si32_u32_t)n == 0U)
    {
        *reservoir = candidate;
    }

    return SI32_SUCCESS;
}
