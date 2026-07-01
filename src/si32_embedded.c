// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_embedded.c
 * @brief Embedded DSP utilities: fixed-point arithmetic, SIMD-within-a-register, filters.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_embedded.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)
#define SI32_Q16_SCALE ((si32_i64_t)65536)
#define SI32_Q15_SCALE ((si32_i64_t)32768)
#define SI32_Q8_SCALE ((si32_i64_t)256)

/** @endcond */


SI32_ATTR_CONST static si32_i64_t dsp_div_floor_i64(const si32_i64_t value, const si32_i64_t scale)
{
    if(value >= (si32_i64_t)0)
    {
        return value / scale;
    }

    return -(((-value) + (scale - (si32_i64_t)1)) / scale);
}

SI32_ATTR_CONST static si32_i64_t dsp_arshift_i64(const si32_i64_t value, const si32_t shift)
{
    si32_u64_t scale_u = ((si32_u64_t)1U << (si32_u32_t)shift);
    si32_i64_t scale = (si32_i64_t)scale_u;
    return dsp_div_floor_i64(value, scale);
}

SI32_ATTR_CONST static si32_i16_t dsp_unpack_i16_lo(const si32_t value)
{
    si32_u32_t lo_u16 = (si32_u32_t)value & 0xFFFFU;
    return (si32_i16_t)(si32_u16_t)lo_u16;
}

SI32_ATTR_CONST static si32_i16_t dsp_unpack_i16_hi(const si32_t value)
{
    si32_u32_t hi_u16 = ((si32_u32_t)value >> 16U) & 0xFFFFU;
    return (si32_i16_t)(si32_u16_t)hi_u16;
}

SI32_ATTR_CONST static si32_i8_t dsp_unpack_i8_at(const si32_t value, const si32_u32_t shift)
{
    si32_u32_t v_u8 = ((si32_u32_t)value >> shift) & 0xFFU;
    return (si32_i8_t)(si32_u8_t)v_u8;
}

SI32_ATTR_CONST static si32_u32_t dsp_pack_i16x2_u32(const si32_i16_t hi, const si32_i16_t lo)
{
    si32_u32_t hi_u16 = (si32_u32_t)(si32_u16_t)hi;
    si32_u32_t lo_u16 = (si32_u32_t)(si32_u16_t)lo;
    return (hi_u16 << 16U) | lo_u16;
}

/* Q16 (16.16) fixed-point helpers */

si32_error_t si32_dsp_fixed_div_q16_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    num = (si32_i64_t)a * SI32_Q16_SCALE;
    q = num / (si32_i64_t)b;
    if(q > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(q < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)q;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_dsp_fixed_from_int_q16_f(const si32_t a)
{
    return (si32_t)((si32_i64_t)a * SI32_Q16_SCALE);
}

SI32_ATTR_CONST si32_t si32_dsp_fixed_to_int_q16_f(const si32_t a)
{
    return (si32_t)dsp_arshift_i64((si32_i64_t)a, (si32_t)16);
}

SI32_ATTR_CONST si32_t si32_dsp_fixed_round_q16_f(const si32_t a)
{
    si32_i64_t v = (si32_i64_t)a + (si32_i64_t)0x8000;
    return (si32_t)dsp_arshift_i64(v, (si32_t)16);
}

si32_error_t si32_dsp_scale_q_f(const si32_t a, const si32_t b, const si32_t q, si32_t* const result)
{
    si32_i64_t prod = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((q < (si32_t)0) || (q > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    prod = (si32_i64_t)a * (si32_i64_t)b;
    r = dsp_arshift_i64(prod, q);
    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_dsp_crc8_step_f(const si32_t crc, const si32_u8_t byte)
{
    si32_u32_t c = (si32_u32_t)crc & 0xFFU;
    si32_u32_t c_u8 = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;
    c ^= (si32_u32_t)byte;
    for(i = 0U; i < 8U; i++)
    {
        c = ((c & 0x80U) != 0U) ? ((c << 1U) ^ 0x07U) : (c << 1U);
    }

    c_u8 = c & 0xFFU;
    return (si32_t)c_u8;
}

SI32_ATTR_CONST si32_t si32_dsp_crc16_step_f(const si32_t crc, const si32_u8_t byte)
{
    si32_u32_t c = (si32_u32_t)crc & 0xFFFFU;
    si32_u32_t b = (si32_u32_t)byte;
    si32_u32_t c_u16 = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;
    c ^= (b << 8U);
    for(i = 0U; i < 8U; i++)
    {
        c = ((c & 0x8000U) != 0U) ? ((c << 1U) ^ 0x1021U) : (c << 1U);
    }

    c_u16 = c & 0xFFFFU;
    return (si32_t)c_u16;
}

SI32_ATTR_CONST si32_t si32_dsp_fletcher16_step_f(const si32_t state, const si32_u8_t byte)
{
    si32_u32_t s1 = (si32_u32_t)state & 0xFFU;
    si32_u32_t s2 = ((si32_u32_t)state >> 8U) & 0xFFU;
    si32_u32_t packed = (si32_u32_t)0U;
    s1 = (s1 + (si32_u32_t)byte) % 255U;
    s2 = (s2 + s1) % 255U;
    packed = (s2 << 8U) | s1;
    return (si32_t)packed;
}

SI32_ATTR_CONST si32_t si32_dsp_pack_16x2_f(const si32_t hi, const si32_t lo)
{
    si32_u32_t packed = ((si32_u32_t)hi << 16U) | ((si32_u32_t)lo & 0xFFFFU);
    return (si32_t)packed;
}

SI32_ATTR_CONST si32_t si32_dsp_unpack_16_lo_f(const si32_t a)
{
    si32_t r = (si32_t)(si32_u16_t)((si32_u32_t)a & 0xFFFFU);
    if(r > (si32_t)32767)
    {
        r -= (si32_t)65536;
    }
    return r;
}

SI32_ATTR_CONST si32_t si32_dsp_unpack_16_hi_f(const si32_t a)
{
    si32_t r = (si32_t)(si32_u16_t)(((si32_u32_t)a >> 16U) & 0xFFFFU);
    if(r > (si32_t)32767)
    {
        r -= (si32_t)65536;
    }
    return r;
}

SI32_ATTR_CONST si32_t si32_dsp_pack_8x4_f(const si32_u8_t b3, const si32_u8_t b2, const si32_u8_t b1,
                                           const si32_u8_t b0)
{
    si32_u32_t packed = ((si32_u32_t)b3 << 24U) | ((si32_u32_t)b2 << 16U) | ((si32_u32_t)b1 << 8U) | (si32_u32_t)b0;
    return (si32_t)packed;
}

SI32_ATTR_CONST si32_u8_t si32_dsp_unpack_8_f(const si32_t value, const si32_t index)
{
    si32_u32_t shift = (si32_u32_t)0U;
    if((index < (si32_t)0) || (index > (si32_t)3))
    {
        return (si32_u8_t)0U;
    }

    shift = (si32_u32_t)index * 8U;
    return (si32_u8_t)(((si32_u32_t)value >> shift) & 0xFFU);
}

/* SIMD-within-a-register 16x2 saturating add/sub */
SI32_ATTR_CONST si32_t si32_dsp_sat_add_16x2_f(const si32_t a, const si32_t b)
{
    si32_i64_t hi_a = (si32_i64_t)dsp_unpack_i16_hi(a);
    si32_i64_t lo_a = (si32_i64_t)dsp_unpack_i16_lo(a);
    si32_i64_t hi_b = (si32_i64_t)dsp_unpack_i16_hi(b);
    si32_i64_t lo_b = (si32_i64_t)dsp_unpack_i16_lo(b);
    si32_i64_t rhi = hi_a + hi_b;
    si32_i64_t rlo = lo_a + lo_b;
    si32_i16_t rhi_i16 = (si32_i16_t)0;
    si32_i16_t rlo_i16 = (si32_i16_t)0;
    if(rhi > 32767)
    {
        rhi = 32767;
    }

    if(rhi < -32768)
    {
        rhi = -32768;
    }

    if(rlo > 32767)
    {
        rlo = 32767;
    }

    if(rlo < -32768)
    {
        rlo = -32768;
    }

    rhi_i16 = (si32_i16_t)rhi;
    rlo_i16 = (si32_i16_t)rlo;
    return (si32_t)dsp_pack_i16x2_u32(rhi_i16, rlo_i16);
}

SI32_ATTR_CONST si32_t si32_dsp_sat_sub_16x2_f(const si32_t a, const si32_t b)
{
    si32_i64_t hi_a = (si32_i64_t)dsp_unpack_i16_hi(a);
    si32_i64_t lo_a = (si32_i64_t)dsp_unpack_i16_lo(a);
    si32_i64_t hi_b = (si32_i64_t)dsp_unpack_i16_hi(b);
    si32_i64_t lo_b = (si32_i64_t)dsp_unpack_i16_lo(b);
    si32_i64_t rhi = hi_a - hi_b;
    si32_i64_t rlo = lo_a - lo_b;
    si32_i16_t rhi_i16 = (si32_i16_t)0;
    si32_i16_t rlo_i16 = (si32_i16_t)0;
    if(rhi > 32767)
    {
        rhi = 32767;
    }

    if(rhi < -32768)
    {
        rhi = -32768;
    }

    if(rlo > 32767)
    {
        rlo = 32767;
    }

    if(rlo < -32768)
    {
        rlo = -32768;
    }

    rhi_i16 = (si32_i16_t)rhi;
    rlo_i16 = (si32_i16_t)rlo;
    return (si32_t)dsp_pack_i16x2_u32(rhi_i16, rlo_i16);
}

SI32_ATTR_CONST si32_t si32_dsp_clz_to_shift_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;
    si32_t n = (si32_t)0;
    if(v == 0U)
    {
        return (si32_t)32;
    }

    while((v & 0x80000000U) == 0U)
    {
        v <<= 1U;
        n++;
    }

    return n;
}

si32_error_t si32_dsp_from_q16_to_q31_f(const si32_t a, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)a * SI32_Q15_SCALE;
    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_dsp_from_q31_to_q16_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)dsp_arshift_i64((si32_i64_t)a, (si32_t)15);
    return SI32_SUCCESS;
}

si32_error_t si32_dsp_fixed_add_q16_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)a + (si32_i64_t)b;
    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_dsp_fixed_sub_q16_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)a - (si32_i64_t)b;
    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_dsp_fixed_abs_q16_f(const si32_t a, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(a == (-2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (a < (si32_t)0) ? -a : a;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_dsp_fixed_floor_q16_f(const si32_t a)
{
    si32_u32_t floor_u32 = (si32_u32_t)a & 0xFFFF0000U;
    return (si32_t)floor_u32;
}

SI32_ATTR_CONST si32_t si32_dsp_fixed_ceil_q16_f(const si32_t a)
{
    si32_u32_t ceil_u32 = (si32_u32_t)0U;

    if(((si32_u32_t)a & 0xFFFFU) != 0U)
    {
        ceil_u32 = ((si32_u32_t)a & 0xFFFF0000U) + 0x10000U;
        return (si32_t)ceil_u32;
    }

    return a;
}

SI32_ATTR_CONST si32_t si32_dsp_fixed_frac_q16_f(const si32_t a)
{
    si32_u32_t frac_u32 = (si32_u32_t)a & 0xFFFFU;
    return (si32_t)frac_u32;
}

si32_error_t si32_dsp_fixed_from_frac_q16_f(const si32_t num, const si32_t den, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(den == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    r = ((si32_i64_t)num * SI32_Q16_SCALE) / (si32_i64_t)den;
    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_dsp_fixed_mul_q8_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = dsp_arshift_i64(((si32_i64_t)a * (si32_i64_t)b), (si32_t)8);
    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_dsp_fixed_div_q8_f(const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t q = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(b == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    num = (si32_i64_t)a * SI32_Q8_SCALE;
    q = num / (si32_i64_t)b;
    if(q > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(q < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)q;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_dsp_fixed_from_int_q8_f(const si32_t a)
{
    return (si32_t)((si32_i64_t)a * SI32_Q8_SCALE);
}

SI32_ATTR_CONST si32_t si32_dsp_fixed_to_int_q8_f(const si32_t a)
{
    return (si32_t)dsp_arshift_i64((si32_i64_t)a, (si32_t)8);
}

/* SIMD 16x2 add/sub (wrapping) */
SI32_ATTR_CONST si32_t si32_dsp_add_16x2_f(const si32_t a, const si32_t b)
{
    si32_u32_t lo = ((si32_u32_t)a + (si32_u32_t)b) & 0xFFFFU;
    si32_u32_t hi = ((((si32_u32_t)a >> 16U) + ((si32_u32_t)b >> 16U)) & 0xFFFFU) << 16U;
    si32_u32_t packed = hi | lo;
    return (si32_t)packed;
}

SI32_ATTR_CONST si32_t si32_dsp_sub_16x2_f(const si32_t a, const si32_t b)
{
    si32_u32_t lo = ((si32_u32_t)a - (si32_u32_t)b) & 0xFFFFU;
    si32_u32_t hi = ((((si32_u32_t)a >> 16U) - ((si32_u32_t)b >> 16U)) & 0xFFFFU) << 16U;
    si32_u32_t packed = hi | lo;
    return (si32_t)packed;
}

/* SIMD 8x4 add/sub (wrapping) */
SI32_ATTR_CONST si32_t si32_dsp_add_8x4_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_u32_t v = (((si32_u32_t)a >> shift) + ((si32_u32_t)b >> shift)) & 0xFFU;
        r |= v << shift;
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_dsp_sub_8x4_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_u32_t v = (((si32_u32_t)a >> shift) - ((si32_u32_t)b >> shift)) & 0xFFU;
        r |= v << shift;
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_dsp_sat_add_8x4_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_u32_t av_u = ((si32_u32_t)a >> shift) & 0xFFU;
        si32_u32_t bv_u = ((si32_u32_t)b >> shift) & 0xFFU;
        si32_i64_t av = (si32_i64_t)av_u;
        si32_i64_t bv = (si32_i64_t)bv_u;
        si32_i64_t s = av + bv;
        if(s > (si32_i64_t)255)
        {
            s = (si32_i64_t)255;
        }

        r |= ((si32_u32_t)(si32_u8_t)s) << shift;
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_dsp_sat_sub_8x4_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_u32_t av_u = ((si32_u32_t)a >> shift) & 0xFFU;
        si32_u32_t bv_u = ((si32_u32_t)b >> shift) & 0xFFU;
        si32_i64_t av = (si32_i64_t)av_u;
        si32_i64_t bv = (si32_i64_t)bv_u;
        si32_i64_t s = av - bv;
        if(s < (si32_i64_t)0)
        {
            s = (si32_i64_t)0;
        }

        r |= ((si32_u32_t)(si32_u8_t)s) << shift;
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_dsp_avg_8x4_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_u32_t av = ((si32_u32_t)a >> shift) & 0xFFU;
        si32_u32_t bv = ((si32_u32_t)b >> shift) & 0xFFU;
        r |= ((av + bv + 1U) >> 1U) << shift;
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_dsp_max_8x4_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_u8_t av = (si32_u8_t)(((si32_u32_t)a >> shift) & 0xFFU);
        si32_u8_t bv = (si32_u8_t)(((si32_u32_t)b >> shift) & 0xFFU);
        si32_u8_t v = (av > bv) ? av : bv;
        r |= (si32_u32_t)v << shift;
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_dsp_min_8x4_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_u8_t av = (si32_u8_t)(((si32_u32_t)a >> shift) & 0xFFU);
        si32_u8_t bv = (si32_u8_t)(((si32_u32_t)b >> shift) & 0xFFU);
        si32_u8_t v = (av < bv) ? av : bv;
        r |= (si32_u32_t)v << shift;
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_dsp_dead_zone_f(const si32_t value, const si32_t threshold)
{
    if(value < (si32_t)0)
    {
        return (value < -threshold) ? (value + threshold) : (si32_t)0;
    }

    return (value > threshold) ? (value - threshold) : (si32_t)0;
}

SI32_ATTR_CONST si32_t si32_dsp_rate_limit_f(const si32_t current, const si32_t target, const si32_t max_delta)
{
    si32_i64_t diff = (si32_i64_t)0;
    if(max_delta <= (si32_t)0)
    {
        return current;
    }

    diff = (si32_i64_t)target - (si32_i64_t)current;
    if(diff > (si32_i64_t)max_delta)
    {
        diff = (si32_i64_t)max_delta;
    }

    if(diff < -(si32_i64_t)max_delta)
    {
        diff = -(si32_i64_t)max_delta;
    }

    return (si32_t)((si32_i64_t)current + diff);
}

si32_error_t si32_dsp_iir_step_q16_f(const si32_t prev_out, const si32_t input, const si32_t alpha,
                                     si32_t* const result)
{
    si32_i64_t weighted = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* out = prev + alpha*(input - prev) / 65536 */
    weighted = dsp_arshift_i64(((si32_i64_t)alpha * ((si32_i64_t)input - (si32_i64_t)prev_out)), (si32_t)16);
    r = (si32_i64_t)prev_out + weighted;
    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < SI32_I64_BOUND_MIN)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_dsp_debounce_shift_f(const si32_t history, const si32_t new_bit)
{
    si32_u32_t h = (si32_u32_t)history;
    si32_u32_t b = ((si32_u32_t)new_bit != 0U) ? 1U : 0U;
    si32_u32_t shifted = (h << 1U) | b;
    return (si32_t)shifted;
}

SI32_ATTR_CONST si32_t si32_dsp_priority_encode_f(const si32_t mask)
{
    si32_u32_t m = (si32_u32_t)mask;
    si32_t pos = (si32_t)0;
    if(m == 0U)
    {
        return (si32_t)-1;
    }

    while((m & 1U) == 0U)
    {
        m >>= 1U;
        pos++;
    }

    return pos;
}

SI32_ATTR_CONST si32_t si32_dsp_thermometer_to_binary_f(const si32_t therm)
{
    si32_u32_t t = (si32_u32_t)therm;
    si32_t n = (si32_t)0;
    while((t & 1U) != 0U)
    {
        t >>= 1U;
        n++;
    }

    return n;
}

SI32_ATTR_CONST si32_t si32_dsp_binary_to_thermometer_f(const si32_t n)
{
    si32_u32_t mask = (si32_u32_t)0U;

    if((n <= (si32_t)0) || (n > (si32_t)31))
    {
        return (si32_t)0;
    }

    mask = ((si32_u32_t)1U << (si32_u32_t)n) - 1U;
    return (si32_t)mask;
}

SI32_ATTR_CONST si32_t si32_dsp_onehot_to_binary_f(const si32_t onehot)
{
    si32_u32_t v = (si32_u32_t)onehot;
    si32_t n = (si32_t)0;
    if(v == 0U)
    {
        return (si32_t)-1;
    }

    while((v & 1U) == 0U)
    {
        v >>= 1U;
        n++;
    }

    return n;
}

si32_error_t si32_dsp_binary_to_onehot_f(const si32_t pos, si32_t* const result)
{
    si32_u32_t onehot = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)0) || (pos > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    onehot = ((si32_u32_t)1U << (si32_u32_t)pos);
    *result = (si32_t)onehot;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_dsp_is_onehot_f(const si32_t a)
{
    si32_u32_t v = (si32_u32_t)a;
    return ((v != 0U) && ((v & (v - 1U)) == 0U)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_dsp_mul_16x2_f(const si32_t a, const si32_t b)
{
    si32_i16_t alo = dsp_unpack_i16_lo(a);
    si32_i16_t ahi = dsp_unpack_i16_hi(a);
    si32_i16_t blo = dsp_unpack_i16_lo(b);
    si32_i16_t bhi = dsp_unpack_i16_hi(b);
    si32_i32_t lo_prod = (si32_i32_t)alo * (si32_i32_t)blo;
    si32_i32_t hi_prod = (si32_i32_t)ahi * (si32_i32_t)bhi;
    si32_u32_t lo = (si32_u32_t)lo_prod & 0xFFFFU;
    si32_u32_t hi = (si32_u32_t)hi_prod & 0xFFFFU;
    si32_u32_t packed = (hi << 16U) | lo;
    return (si32_t)packed;
}

SI32_ATTR_CONST si32_t si32_dsp_abs_16x2_f(const si32_t a)
{
    si32_i16_t lo = dsp_unpack_i16_lo(a);
    si32_i16_t hi = dsp_unpack_i16_hi(a);
    if(lo < (si32_i16_t)0)
    {
        lo = (si32_i16_t)(-lo);
    }

    if(hi < (si32_i16_t)0)
    {
        hi = (si32_i16_t)(-hi);
    }

    return (si32_t)dsp_pack_i16x2_u32(hi, lo);
}

SI32_ATTR_CONST si32_t si32_dsp_abs_8x4_f(const si32_t a)
{
    si32_u32_t r = 0U;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_i8_t v = dsp_unpack_i8_at(a, shift);
        if(v < (si32_i8_t)0)
        {
            v = (si32_i8_t)(-v);
        }

        r |= (si32_u32_t)(si32_u8_t)v << shift;
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_dsp_hadd_16x2_f(const si32_t a)
{
    si32_i32_t lo = (si32_i32_t)dsp_unpack_i16_lo(a);
    si32_i32_t hi = (si32_i32_t)dsp_unpack_i16_hi(a);
    return (si32_t)(lo + hi);
}

SI32_ATTR_CONST si32_t si32_dsp_hadd_8x4_f(const si32_t a)
{
    si32_i32_t s = (si32_t)0;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        s += (si32_i32_t)dsp_unpack_i8_at(a, shift);
    }

    return (si32_t)s;
}

SI32_ATTR_CONST si32_t si32_dsp_sad_8x4_f(const si32_t a, const si32_t b)
{
    si32_i32_t s = (si32_t)0;
    si32_u32_t i = (si32_u32_t)0U;
    for(i = 0U; i < 4U; i++)
    {
        si32_u32_t shift = i * 8U;
        si32_i32_t av = (si32_i32_t)dsp_unpack_i8_at(a, shift);
        si32_i32_t bv = (si32_i32_t)dsp_unpack_i8_at(b, shift);
        si32_i32_t d = av - bv;
        s += (d < 0) ? -d : d;
    }

    return (si32_t)s;
}

si32_error_t si32_dsp_pwm_duty_f(const si32_t period, const si32_t duty_percent, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if((duty_percent < (si32_t)0) || (duty_percent > (si32_t)100))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (si32_t)(((si32_i64_t)period * (si32_i64_t)duty_percent) / (si32_i64_t)100);
    return SI32_SUCCESS;
}

si32_error_t si32_dsp_timer_prescaler_f(const si32_t clk_hz, const si32_t target_hz, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(target_hz <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if(clk_hz <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = clk_hz / target_hz;
    return SI32_SUCCESS;
}

si32_error_t si32_dsp_moving_avg_step_f(const si32_t avg, const si32_t sample, const si32_t n, si32_t* const result)
{
    si32_i64_t n_minus_one = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    n_minus_one = (si32_i64_t)n - (si32_i64_t)1;
    r = (((si32_i64_t)avg * n_minus_one) + (si32_i64_t)sample) / (si32_i64_t)n;
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_dsp_signed_saturate_16_f(const si32_t a)
{
    if(a > 32767)
    {
        return (si32_t)32767;
    }

    if(a < -32768)
    {
        return (si32_t)-32768;
    }

    return a;
}

SI32_ATTR_CONST si32_t si32_dsp_signed_saturate_8_f(const si32_t a)
{
    if(a > 127)
    {
        return (si32_t)127;
    }

    if(a < -128)
    {
        return (si32_t)-128;
    }

    return a;
}
