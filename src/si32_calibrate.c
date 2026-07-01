// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_calibrate.c
 * @brief Sensor calibration and scaling utilities.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_calibrate.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_i64_t cal_floor_div_pow2_i64(const si32_i64_t value, const si32_u32_t shift)
{
    si32_u64_t magnitude = (si32_u64_t)0U;
    si32_u64_t quotient = (si32_u64_t)0U;
    si32_u64_t remainder_mask = (si32_u64_t)0U;

    if(shift == 0U)
    {
        return value;
    }

    magnitude = (value < (si32_i64_t)0) ? ((si32_u64_t)0U - (si32_u64_t)value) : (si32_u64_t)value;
    quotient = magnitude >> shift;
    remainder_mask = ((si32_u64_t)1U << shift) - (si32_u64_t)1U;

    if((value < (si32_i64_t)0) && ((magnitude & remainder_mask) != (si32_u64_t)0U))
    {
        quotient++;
    }

    if(value < (si32_i64_t)0)
    {
        const si32_u64_t negative_quotient = (si32_u64_t)0U - quotient;

        return (si32_i64_t)negative_quotient;
    }

    return (si32_i64_t)quotient;
}

/* Horner's method polynomial evaluation with right-shift scaling */

/** @endcond */

si32_error_t si32_cal_poly_eval_f(const si32_t x, const si32_t* const coeffs, const si32_t degree, const si32_t shift,
                                  si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_i64_t acc = (si32_i64_t)0;

    if((coeffs == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((degree < (si32_t)0) || (shift < (si32_t)0) || (shift > (si32_t)31))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    acc = (si32_i64_t)coeffs[degree];
    for(i = degree; i > (si32_t)0; i--)
    {
        acc = (acc * (si32_i64_t)x) + (si32_i64_t)coeffs[i - (si32_t)1];
    }

    *result = (si32_t)cal_floor_div_pow2_i64(acc, (si32_u32_t)shift);
    return SI32_SUCCESS;
}

si32_error_t si32_cal_linear_2pt_f(const si32_t raw, const si32_t raw_lo, const si32_t raw_hi, const si32_t out_lo,
                                   const si32_t out_hi, si32_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t den = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(raw_hi == raw_lo)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    den = (si32_i64_t)raw_hi - (si32_i64_t)raw_lo;
    num = ((si32_i64_t)raw - (si32_i64_t)raw_lo) * ((si32_i64_t)out_hi - (si32_i64_t)out_lo);
    *result = out_lo + (si32_t)(num / den);
    return SI32_SUCCESS;
}

si32_error_t si32_cal_linear_2pt_q16_f(const si32_t raw_q16, const si32_t raw_lo_q16, const si32_t raw_hi_q16,
                                       const si32_t out_lo_q16, const si32_t out_hi_q16, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_cal_linear_2pt_f(raw_q16, raw_lo_q16, raw_hi_q16, out_lo_q16, out_hi_q16, result_q16);
}

si32_error_t si32_cal_offset_gain_q16_f(const si32_t raw, const si32_t offset, const si32_t gain_q16,
                                        si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)cal_floor_div_pow2_i64((((si32_i64_t)raw + (si32_i64_t)offset) * (si32_i64_t)gain_q16), 16U);
    return SI32_SUCCESS;
}

si32_error_t si32_cal_piecewise_linear_f(const si32_t x, const si32_t* const xs, const si32_t* const ys,
                                         const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t last_idx = (si32_t)0;

    if((xs == SI32_NULL_PTR) || (ys == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)2)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    for(i = (si32_t)1; i < count; i++)
    {
        if(xs[i] <= xs[i - (si32_t)1])
        {
            return SI32_ERROR_DOMAIN;
        }
    }

    last_idx = count;
    last_idx--;

    /* Clamp to ends */
    if(x <= xs[0])
    {
        *result = ys[0];
        return SI32_SUCCESS;
    }

    if(x >= xs[last_idx])
    {
        *result = ys[last_idx];
        return SI32_SUCCESS;
    }

    for(i = (si32_t)1; i < last_idx; i++)
    {
        if(x <= xs[i])
        {
            return si32_cal_linear_2pt_f(x, xs[i - (si32_t)1], xs[i], ys[i - (si32_t)1], ys[i], result);
        }
    }

    return si32_cal_linear_2pt_f(x, xs[last_idx - (si32_t)1], xs[last_idx], ys[last_idx - (si32_t)1], ys[last_idx],
                                 result);
}

si32_error_t si32_cal_adc_to_mv_f(const si32_t raw, const si32_t vref_mv, const si32_t bits, si32_t* const result)
{
    si32_u32_t full_scale_u = (si32_u32_t)0U;
    si32_t full_scale = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((bits < (si32_t)1) || (bits > (si32_t)30))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(vref_mv == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    full_scale_u = ((si32_u32_t)1U) << (si32_u32_t)bits;
    full_scale = (si32_t)full_scale_u;

    if((raw < (si32_t)0) || (raw >= full_scale))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = (si32_t)(((si32_i64_t)raw * (si32_i64_t)vref_mv) / (si32_i64_t)full_scale);
    return SI32_SUCCESS;
}

si32_error_t si32_cal_ntc_resistance_f(const si32_t raw, const si32_t full_scale, const si32_t r_ref_ohm,
                                       si32_t* const result)
{
    si32_t denom = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(full_scale <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(r_ref_ohm == (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    denom = full_scale - raw;
    if(denom <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)(((si32_i64_t)r_ref_ohm * (si32_i64_t)raw) / (si32_i64_t)denom);
    return SI32_SUCCESS;
}

si32_error_t si32_cal_ntc_beta_f(const si32_t r_ohm, const si32_t t_nom_dk, const si32_t r_nom_ohm,
                                 const si32_t b_param, si32_t* const result_dk)
{
    /* 1/T = 1/T_nom + (1/B) * ln(R/R_nom) * Approximate ln(R/R_nom) using fixed-point. * For safety, use integer
     * approximation of ln table / Newton. * T = T_nom * B / (B + T_nom * ln(R/R_nom)) * Compute ln(R/R_nom) * 65536 and
     * use Q16. */
    si32_i64_t ratio_q16 = (si32_i64_t)0;
    si32_i64_t ln_q16 = (si32_i64_t)0;
    si32_i64_t denom = (si32_i64_t)0;

    if(result_dk == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(r_nom_ohm <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if(b_param <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(r_ohm <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* ratio_q16 = (R / R_nom) in Q16 */
    ratio_q16 = ((si32_i64_t)r_ohm * (si32_i64_t)65536) / (si32_i64_t)r_nom_ohm;

    /* ln approximation: for ratio near 1, ln(x) ~ 2*(x-1)/(x+1) Taylor */
    {
        /* Use fixed-point ln via series: ln(x) ~ (x-65536)/(x+65536)*2 for x near 65536 */
        const si32_i64_t num = (ratio_q16 - 65536LL) * 2LL;
        const si32_i64_t dnm = (ratio_q16 + 65536LL);
        ln_q16 = (num * 65536LL / dnm);
    }

    /* T = B * T_nom / (B + T_nom * ln_q16/65536) */
    denom = ((si32_i64_t)b_param * 65536LL) + ((si32_i64_t)t_nom_dk * ln_q16);
    if(denom <= 0LL)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result_dk = (si32_t)(((si32_i64_t)b_param * (si32_i64_t)t_nom_dk * 65536LL) / denom);
    return SI32_SUCCESS;
}

si32_error_t si32_cal_deadband_compensate_f(const si32_t value, const si32_t dead_half, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(dead_half < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(value > dead_half)
    {
        *result = value - dead_half;
    }

    else if(value < -dead_half)
    {
        *result = value + dead_half;
    }

    else
    {
        *result = (si32_t)0;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_cal_param_plausible_f(const si32_t value, const si32_t lo, const si32_t hi)
{
    return ((value >= lo) && (value <= hi)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_cal_map_select_hysteresis_f(const si32_t input, const si32_bool_t current, const si32_t lo_thresh,
                                              const si32_t hi_thresh, si32_bool_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(input >= hi_thresh)
    {
        *result = SI32_TRUE;
    }

    else if(input <= lo_thresh)
    {
        *result = SI32_FALSE;
    }

    else
    {
        *result = current;
    }

    return SI32_SUCCESS;
}
