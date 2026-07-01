// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_kalman.c
 * @brief Kalman filter scalar primitives in Q16 fixed-point.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_kalman.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_i64_t kf_floor_div_q16_i64(const si32_i64_t value)
{
    si32_u64_t magnitude = (si32_u64_t)0U;
    si32_u64_t quotient = (si32_u64_t)0U;

    magnitude = (value < (si32_i64_t)0) ? ((si32_u64_t)0U - (si32_u64_t)value) : (si32_u64_t)value;
    quotient = magnitude >> 16U;

    if((value < (si32_i64_t)0) && ((magnitude & 0xFFFFU) != (si32_u64_t)0U))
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

/** @endcond */


si32_error_t si32_kf_predict_state_q16_f(const si32_t x_q16, const si32_t u_q16, const si32_t a_q16, const si32_t b_q16,
                                         si32_t* const result_q16)
{
    si32_i64_t ax = (si32_i64_t)0;
    si32_i64_t bu = (si32_i64_t)0;
    si32_i64_t sum = (si32_i64_t)0;

    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ax = (si32_i64_t)a_q16 * (si32_i64_t)x_q16;
    bu = (si32_i64_t)b_q16 * (si32_i64_t)u_q16;
    sum = ax + bu;
    *result_q16 = (si32_t)kf_floor_div_q16_i64(sum);
    return SI32_SUCCESS;
}

si32_error_t si32_kf_predict_cov_q16_f(const si32_t p_q16, const si32_t a_q16, const si32_t q_q16,
                                       si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* P- = A*P*A + Q (scalar: A^2P + Q) */
    {
        si32_u64_t a_mag = (a_q16 < 0) ? (si32_u64_t)(-((si32_i64_t)a_q16)) : (si32_u64_t)a_q16;
        si32_u64_t a2_u = (a_mag * a_mag) >> 16U;
        si32_i64_t a2 = (si32_i64_t)a2_u;
        si32_i64_t ap = a2 * (si32_i64_t)p_q16;
        si32_i64_t ap_q16 = kf_floor_div_q16_i64(ap);
        si32_i64_t r = ap_q16 + (si32_i64_t)q_q16;
        const si32_i64_t i32_max = (si32_i64_t)2147483647;
        const si32_i64_t i32_min = (si32_i64_t)-2147483648LL;

        if((r > i32_max) || (r < i32_min))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result_q16 = (si32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_kf_gain_q16_f(const si32_t p_q16, const si32_t h_q16, const si32_t r_q16, si32_t* const result_q16)
{
    si32_i64_t hp = (si32_i64_t)0;
    si32_i64_t s = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }
    if(r_q16 <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* K = P*H / (H*P*H + R) */
    hp = kf_floor_div_q16_i64((si32_i64_t)h_q16 * (si32_i64_t)p_q16);
    s = kf_floor_div_q16_i64((si32_i64_t)h_q16 * hp) + (si32_i64_t)r_q16;
    if(s == 0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result_q16 = (si32_t)(((si32_i64_t)65536 * hp) / s);
    return SI32_SUCCESS;
}

si32_error_t si32_kf_innovation_q16_f(const si32_t z_q16, const si32_t x_q16, const si32_t h_q16,
                                      si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)((si32_i64_t)z_q16 - kf_floor_div_q16_i64((si32_i64_t)h_q16 * (si32_i64_t)x_q16));
    return SI32_SUCCESS;
}

si32_error_t si32_kf_update_state_q16_f(const si32_t x_q16, const si32_t k_q16, const si32_t innov_q16,
                                        si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)((si32_i64_t)x_q16 + kf_floor_div_q16_i64((si32_i64_t)k_q16 * (si32_i64_t)innov_q16));
    return SI32_SUCCESS;
}

si32_error_t si32_kf_update_cov_q16_f(const si32_t p_q16, const si32_t k_q16, const si32_t h_q16,
                                      si32_t* const result_q16)
{
    /* P = (1 - K*H)*P */
    si32_i64_t kh = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    kh = kf_floor_div_q16_i64((si32_i64_t)k_q16 * (si32_i64_t)h_q16);
    *result_q16 = (si32_t)kf_floor_div_q16_i64(((si32_i64_t)65536 - kh) * (si32_i64_t)p_q16);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_kf_gate_test_q16_f(const si32_t innov_sq_q16, const si32_t inno_cov_q16,
                                                    const si32_t gate_q16)
{
    si32_i64_t gate_threshold = (si32_i64_t)0;

    if(inno_cov_q16 == (si32_t)0)
    {
        return SI32_TRUE;
    }

    gate_threshold = kf_floor_div_q16_i64((si32_i64_t)gate_q16 * (si32_i64_t)inno_cov_q16);
    return (innov_sq_q16 > (si32_t)gate_threshold) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_kf_innov_cov_q16_f(const si32_t p_q16, const si32_t h_q16, const si32_t r_q16,
                                     si32_t* const result_q16)
{
    si32_i64_t hp = (si32_i64_t)0;
    si32_i64_t hph = (si32_i64_t)0;

    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* S = H*P*H + R */
    hp = kf_floor_div_q16_i64((si32_i64_t)h_q16 * (si32_i64_t)p_q16);
    hph = kf_floor_div_q16_i64((si32_i64_t)h_q16 * hp);
    *result_q16 = (si32_t)(hph + (si32_i64_t)r_q16);
    return SI32_SUCCESS;
}

si32_error_t si32_kf_adapt_cov_q16_f(const si32_t cov_q16, const si32_t nis_q16, const si32_t expected_q16,
                                     const si32_t min_q16, const si32_t max_q16, si32_t* const result_q16)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(expected_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    r = ((si32_i64_t)cov_q16 * nis_q16) / (si32_i64_t)expected_q16;
    if(r < (si32_i64_t)min_q16)
    {
        r = (si32_i64_t)min_q16;
    }

    if(r > (si32_i64_t)max_q16)
    {
        r = (si32_i64_t)max_q16;
    }

    *result_q16 = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_kf_complementary_step_q16_f(const si32_t high_rate_q16, const si32_t low_rate_q16,
                                              const si32_t alpha_q16, si32_t* const result_q16)
{
    si32_i64_t weighted_sum = (si32_i64_t)0;
    const si32_t one_minus_alpha_q16 = (si32_t)65536 - alpha_q16;

    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    weighted_sum = ((si32_i64_t)alpha_q16 * (si32_i64_t)high_rate_q16)
                   + ((si32_i64_t)one_minus_alpha_q16 * (si32_i64_t)low_rate_q16);
    *result_q16 = (si32_t)kf_floor_div_q16_i64(weighted_sum);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_kf_outlier_reject_q16_f(const si32_t innov_sq_q16, const si32_t gate_sq_q16)
{
    return (innov_sq_q16 > gate_sq_q16) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_kf_smoother_step_q16_f(const si32_t x_fwd_q16, const si32_t p_fwd_q16, const si32_t x_next_q16,
                                         const si32_t p_next_q16, const si32_t a_q16, const si32_t gain_s_q16,
                                         si32_t* const result_q16)
{
    /* Rauch-Tung-Striebel: x_s = x_fwd + G*(x_next_s - A*x_fwd) */
    si32_i64_t ax = (si32_i64_t)0;
    si32_i64_t correction = (si32_i64_t)0;

    (void)p_fwd_q16;
    (void)p_next_q16;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ax = kf_floor_div_q16_i64((si32_i64_t)a_q16 * (si32_i64_t)x_fwd_q16);
    correction = kf_floor_div_q16_i64((si32_i64_t)gain_s_q16 * ((si32_i64_t)x_next_q16 - ax));
    *result_q16 = (si32_t)((si32_i64_t)x_fwd_q16 + correction);
    return SI32_SUCCESS;
}

si32_error_t si32_kf_nis_accumulate_f(si32_t* const nis_sum, const si32_t innovation_q16, const si32_t innov_cov_q16)
{
    if(nis_sum == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(innov_cov_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *nis_sum =
        (si32_t)((si32_i64_t)*nis_sum + ((si32_i64_t)innovation_q16 * innovation_q16 / (si32_i64_t)innov_cov_q16));
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_kf_steady_state_ok_q16_f(const si32_t p_q16, const si32_t p_prev_q16,
                                                          const si32_t tol_q16)
{
    si32_t diff = p_q16 - p_prev_q16;
    if(diff < (si32_t)0)
    {
        diff = -diff;
    }

    return (diff <= tol_q16) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_kf_nll_q16_f(const si32_t innovation_q16, const si32_t innov_cov_q16, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(innov_cov_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* NLL ~= 0.5*(innovation^2/S + log(S)) -- integer approximation: just innovation^2/S */
    *result_q16 = (si32_t)((si32_i64_t)innovation_q16 * innovation_q16 / (si32_i64_t)innov_cov_q16);
    return SI32_SUCCESS;
}
