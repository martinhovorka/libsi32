// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_numerics.c
 * @brief Numerical methods: polynomial evaluation, root finding, integration.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_numerics.h"
#include "si32_types.h"


si32_error_t si32_num_poly_eval_f(const si32_t* const coefficients, const si32_t count, const si32_t x,
                                  si32_t* const result)
{
    si32_i64_t acc = (si32_i64_t)0;
    si32_t i = (si32_t)0;
    si32_t last = (si32_t)0;
    if((coefficients == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    last = count;
    last--;
    acc = (si32_i64_t)coefficients[last];
    for(i = count; i > (si32_t)1; i--)
    {
        si32_t coeff_idx = i - (si32_t)2;

        acc = (acc * (si32_i64_t)x) + (si32_i64_t)coefficients[coeff_idx];
    }

    if((acc > (si32_i64_t)2147483647) || (acc < (si32_i64_t)-2147483648LL))
    {
        return SI32_ERROR_OVERFLOW;
    }
    *result = (si32_t)acc;
    return SI32_SUCCESS;
}

si32_error_t si32_num_poly_eval_q16_f(const si32_t* const coefficients_q16, const si32_t count, const si32_t x_q16,
                                      si32_t* const result_q16)
{
    si32_i64_t acc = (si32_i64_t)0;
    si32_t i = (si32_t)0;
    si32_t last = (si32_t)0;
    if((coefficients_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    last = count;
    last--;
    acc = (si32_i64_t)coefficients_q16[last];
    for(i = count; i > (si32_t)1; i--)
    {
        si32_t coeff_idx = i - (si32_t)2;

        acc = (acc * (si32_i64_t)x_q16 / (si32_i64_t)65536) + (si32_i64_t)coefficients_q16[coeff_idx];
    }

    if((acc > (si32_i64_t)2147483647) || (acc < (si32_i64_t)-2147483648LL))
    {
        return SI32_ERROR_OVERFLOW;
    }
    *result_q16 = (si32_t)acc;
    return SI32_SUCCESS;
}

si32_error_t si32_num_piecewise_linear_f(const si32_t* const xs, const si32_t* const ys, const si32_t count,
                                         const si32_t x, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t last_idx = (si32_t)0;
    si32_i64_t dx = (si32_i64_t)0;
    si32_i64_t t = (si32_i64_t)0;
    if((xs == SI32_NULL_PTR) || (ys == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)2)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    last_idx = count;
    last_idx--;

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
            dx = (si32_i64_t)xs[i] - (si32_i64_t)xs[i - (si32_t)1];
            t = (((si32_i64_t)x - (si32_i64_t)xs[i - (si32_t)1]) * ((si32_i64_t)ys[i] - (si32_i64_t)ys[i - (si32_t)1]))
                / dx;
            *result = ys[i - (si32_t)1] + (si32_t)t;
            return SI32_SUCCESS;
        }
    }

    dx = (si32_i64_t)xs[last_idx] - (si32_i64_t)xs[last_idx - (si32_t)1];
    t = (((si32_i64_t)x - (si32_i64_t)xs[last_idx - (si32_t)1])
         * ((si32_i64_t)ys[last_idx] - (si32_i64_t)ys[last_idx - (si32_t)1]))
        / dx;
    *result = ys[last_idx - (si32_t)1] + (si32_t)t;
    return SI32_SUCCESS;
}

si32_error_t si32_num_lookup_interp_q16_f(const si32_t* const table, const si32_t count, const si32_t x_q16,
                                          si32_t* const result)
{
    si32_t idx = (si32_t)0;
    si32_i64_t frac = (si32_i64_t)0;
    si32_i64_t span = (si32_i64_t)0;
    si32_i64_t range = (si32_i64_t)0;
    if((table == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)2)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    span = (si32_i64_t)count - (si32_i64_t)1;
    range = span * (si32_i64_t)65536;
    if(x_q16 <= (si32_t)0)
    {
        *result = table[0];
        return SI32_SUCCESS;
    }

    if((si32_i64_t)x_q16 >= range)
    {
        *result = table[count - (si32_t)1];
        return SI32_SUCCESS;
    }

    idx = (si32_t)((si32_i64_t)x_q16 / (si32_i64_t)65536);
    frac = (si32_i64_t)x_q16 % (si32_i64_t)65536;
    *result = table[idx] + (si32_t)(((si32_i64_t)(table[idx + (si32_t)1] - table[idx]) * frac) / (si32_i64_t)65536);
    return SI32_SUCCESS;
}

si32_error_t si32_num_bisect_step_f(const si32_t lower, const si32_t upper, si32_t* const midpoint)
{
    if(midpoint == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *midpoint = (lower / (si32_t)2) + (upper / (si32_t)2) + ((((si32_t)1 & lower) + ((si32_t)1 & upper)) / (si32_t)2);
    return SI32_SUCCESS;
}

si32_error_t si32_num_newton_step_q16_f(const si32_t x_q16, const si32_t fx_q16, const si32_t dfx_q16,
                                        si32_t* const result_q16)
{
    si32_i64_t step = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(dfx_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    step = (si32_i64_t)fx_q16 * (si32_i64_t)65536 / (si32_i64_t)dfx_q16;
    *result_q16 = x_q16 - (si32_t)step;
    return SI32_SUCCESS;
}

si32_error_t si32_num_secant_step_q16_f(const si32_t x0_q16, const si32_t f0_q16, const si32_t x1_q16,
                                        const si32_t f1_q16, si32_t* const result_q16)
{
    si32_i64_t df = (si32_i64_t)0;
    si32_i64_t delta_x = (si32_i64_t)0;
    si32_i64_t num = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    df = (si32_i64_t)f1_q16 - (si32_i64_t)f0_q16;
    if(df == (si32_i64_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    delta_x = (si32_i64_t)x1_q16 - (si32_i64_t)x0_q16;
    num = ((si32_i64_t)f1_q16 * delta_x) / df;
    *result_q16 = x1_q16 - (si32_t)num;
    return SI32_SUCCESS;
}

si32_error_t si32_num_finite_diff_forward_q16_f(const si32_t f_x_q16, const si32_t f_xh_q16, const si32_t h_q16,
                                                si32_t* const result_q16)
{
    si32_i64_t delta_f = (si32_i64_t)0;
    si32_i64_t diff = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(h_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    delta_f = (si32_i64_t)f_xh_q16 - (si32_i64_t)f_x_q16;
    diff = (delta_f * (si32_i64_t)65536) / (si32_i64_t)h_q16;
    *result_q16 = (si32_t)diff;
    return SI32_SUCCESS;
}

si32_error_t si32_num_abs_error_f(const si32_t expected, const si32_t observed, si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_i64_t)observed - (si32_i64_t)expected;
    if(d < (si32_i64_t)0)
    {
        d = -d;
    }

    if(d > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)d;
    return SI32_SUCCESS;
}

si32_error_t si32_num_rel_error_q16_f(const si32_t expected, const si32_t observed, si32_t* const result_q16)
{
    si32_i64_t d = (si32_i64_t)0;
    si32_i64_t denom = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(expected == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    d = (si32_i64_t)observed - (si32_i64_t)expected;
    if(d < (si32_i64_t)0)
    {
        d = -d;
    }

    denom = (si32_i64_t)expected;
    if(denom < (si32_i64_t)0)
    {
        denom = -denom;
    }

    *result_q16 = (si32_t)(d * (si32_i64_t)65536 / denom);
    return SI32_SUCCESS;
}

si32_error_t si32_num_poly_derivative_eval_f(const si32_t* const coefficients, const si32_t count, const si32_t x,
                                             si32_t* const result)
{
    si32_i64_t acc = (si32_i64_t)0;
    si32_t i = (si32_t)0;
    si32_t last = (si32_t)0;
    if((coefficients == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)2)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    last = count;
    last--;
    acc = (si32_i64_t)last * (si32_i64_t)coefficients[last];
    for(i = last; i > (si32_t)1; i--)
    {
        si32_t coeff_idx = i - (si32_t)1;

        acc = (acc * (si32_i64_t)x) + ((si32_i64_t)coeff_idx * (si32_i64_t)coefficients[coeff_idx]);
    }

    *result = (si32_t)acc;
    return SI32_SUCCESS;
}

si32_error_t si32_num_newton_clamped_step_q16_f(const si32_t x_q16, const si32_t fx_q16, const si32_t dfx_q16,
                                                const si32_t lo_q16, const si32_t hi_q16, si32_t* const result_q16)
{
    si32_i64_t step = (si32_i64_t)0;
    si32_t next = (si32_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(dfx_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    step = (si32_i64_t)fx_q16 * (si32_i64_t)65536 / (si32_i64_t)dfx_q16;
    next = x_q16 - (si32_t)step;
    if(next < lo_q16)
    {
        next = lo_q16;
    }

    if(next > hi_q16)
    {
        next = hi_q16;
    }

    *result_q16 = next;
    return SI32_SUCCESS;
}

si32_error_t si32_num_trapezoid_step_q16_f(const si32_t prev_q16, const si32_t curr_q16, const si32_t h_q16,
                                           si32_t* const result_q16)
{
    si32_i64_t area = (si32_i64_t)0;
    const si32_i64_t q16_twice = (si32_i64_t)2 * (si32_i64_t)65536;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    area = ((si32_i64_t)prev_q16 + (si32_i64_t)curr_q16) * (si32_i64_t)h_q16 / q16_twice;
    *result_q16 = (si32_t)area;
    return SI32_SUCCESS;
}

si32_error_t si32_num_simpson_step_q16_f(const si32_t f0_q16, const si32_t f1_q16, const si32_t f2_q16,
                                         const si32_t h_q16, si32_t* const result_q16)
{
    si32_i64_t area = (si32_i64_t)0;
    const si32_i64_t q16_triple = (si32_i64_t)3 * (si32_i64_t)65536;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    area = (((si32_i64_t)f0_q16 + ((si32_i64_t)4 * (si32_i64_t)f1_q16) + (si32_i64_t)f2_q16) * (si32_i64_t)h_q16)
           / q16_triple;
    *result_q16 = (si32_t)area;
    return SI32_SUCCESS;
}

si32_error_t si32_num_chebyshev_eval_q16_f(const si32_t* const coeffs_q16, const si32_t count, const si32_t x_q16,
                                           si32_t* const result_q16)
{
    si32_i64_t d = (si32_i64_t)0;
    si32_i64_t dd = (si32_i64_t)0;
    si32_i64_t tmp = (si32_i64_t)0;
    si32_t i = (si32_t)0;
    si32_i64_t x2 = (si32_i64_t)0;
    if((coeffs_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    d = (si32_i64_t)0;
    dd = (si32_i64_t)0;
    x2 = (si32_i64_t)2 * (si32_i64_t)x_q16;
    for(i = count; i > (si32_t)1; i--)
    {
        tmp = d;
        d = (((x2 * d) / (si32_i64_t)65536) - dd) + (si32_i64_t)coeffs_q16[i - (si32_t)1];
        dd = tmp;
    }

    *result_q16 = (si32_t)(((si32_i64_t)x_q16 * d / (si32_i64_t)65536) - dd + (si32_i64_t)coeffs_q16[0]);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_num_root_sign_change_f(const si32_t f_lo, const si32_t f_hi)
{
    si32_bool_t neg_lo = (f_lo < (si32_t)0) ? SI32_TRUE : SI32_FALSE;
    si32_bool_t neg_hi = (f_hi < (si32_t)0) ? SI32_TRUE : SI32_FALSE;
    return (neg_lo != neg_hi) ? SI32_TRUE : SI32_FALSE;
}
