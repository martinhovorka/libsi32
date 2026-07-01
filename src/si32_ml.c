// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_ml.c
 * @brief Machine learning primitives (activations, quantization, pooling, losses).
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_ml.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_Q8_SHIFT ((si32_u32_t)8U)
#define SI32_Q16_SCALE ((si32_i64_t)65536)
#define SI32_Q16_FOUR ((si32_i64_t)262144)
#define SI32_Q31_SCALE ((si32_i64_t)2147483648LL)

/** @endcond */


SI32_ATTR_CONST static si32_i64_t ml_div_floor_i64(const si32_i64_t value, const si32_i64_t scale)
{
    if(value >= (si32_i64_t)0)
    {
        return value / scale;
    }

    return -(((-value) + (scale - (si32_i64_t)1)) / scale);
}

SI32_ATTR_CONST static si32_u64_t ml_abs_u64(const si32_i64_t value)
{
    if(value < (si32_i64_t)0)
    {
        return ((si32_u64_t)0U - (si32_u64_t)value);
    }

    return (si32_u64_t)value;
}

/* --- Activations ---------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_ml_relu_f(const si32_t x)
{
    return (x > (si32_t)0) ? x : (si32_t)0;
}

SI32_ATTR_CONST si32_t si32_ml_leaky_relu_q16_f(const si32_t x, const si32_t alpha_q16)
{
    if(x >= (si32_t)0)
    {
        return x;
    }

    return (si32_t)ml_div_floor_i64(((si32_i64_t)alpha_q16 * (si32_i64_t)x), SI32_Q16_SCALE);
}

SI32_ATTR_CONST si32_t si32_ml_clipped_relu_f(const si32_t x, const si32_t cap)
{
    if(x <= (si32_t)0)
    {
        return (si32_t)0;
    }

    return (x < cap) ? x : cap;
}

/* Piecewise-linear sigmoid in Q16: sigmoid(x) ~= clamp(x/4 + 0.5, 0, 1) */
SI32_ATTR_CONST si32_t si32_ml_sigmoid_approx_q16_f(const si32_t x_q16)
{
    si32_i64_t r = ml_div_floor_i64((si32_i64_t)x_q16, (si32_i64_t)4) + (si32_i64_t)32768;
    if(r < 0)
    {
        return (si32_t)0;
    }

    if(r > 65536)
    {
        return (si32_t)65536;
    }

    return (si32_t)r;
}

/* Piecewise-linear tanh in Q16: tanh(x) ~= clamp(x/2, -1, 1) */
SI32_ATTR_CONST si32_t si32_ml_tanh_approx_q16_f(const si32_t x_q16)
{
    si32_i64_t r = ml_div_floor_i64((si32_i64_t)x_q16, (si32_i64_t)2);
    if(r > 65536)
    {
        return (si32_t)65536;
    }

    if(r < -65536)
    {
        return (si32_t)-65536;
    }

    return (si32_t)r;
}

/* PReLU: x >= 0 ? x : slope * x */
SI32_ATTR_CONST si32_t si32_ml_prelu_q16_f(const si32_t x_q16, const si32_t slope_q16)
{
    if(x_q16 >= (si32_t)0)
    {
        return x_q16;
    }

    return (si32_t)ml_div_floor_i64(((si32_i64_t)slope_q16 * (si32_i64_t)x_q16), SI32_Q16_SCALE);
}

/* Swish: x * sigmoid(x) in Q16 */
SI32_ATTR_CONST si32_t si32_ml_swish_approx_q16_f(const si32_t x_q16)
{
    si32_t sig = si32_ml_sigmoid_approx_q16_f(x_q16);
    return (si32_t)ml_div_floor_i64(((si32_i64_t)x_q16 * (si32_i64_t)sig), SI32_Q16_SCALE);
}

/* GELU: x * 0.5 * (1 + tanh(sqrt(2/pi) * (x + 0.044715 * x^3))) -- simplified linear approx */
SI32_ATTR_CONST si32_t si32_ml_gelu_approx_q16_f(const si32_t x_q16)
{
    si32_t tanh_in = (si32_t)0;
    si32_i64_t inner = (si32_i64_t)0;
    si32_i64_t x3 = (si32_i64_t)0;
    /* approx tanh_in = sqrt(2/pi) * (x + 0.044715*x^3) in Q16 */
    x3 = (((si32_i64_t)x_q16 * (si32_i64_t)x_q16) / (si32_i64_t)65536 * (si32_i64_t)x_q16) / (si32_i64_t)65536;
    inner = (si32_i64_t)x_q16 + (((si32_i64_t)2932 * x3) / (si32_i64_t)65536);
    tanh_in = (si32_t)ml_div_floor_i64(((si32_i64_t)52161 * inner), SI32_Q16_SCALE);
    return (si32_t)ml_div_floor_i64(
        ((si32_i64_t)x_q16 * ((si32_i64_t)32768 + ((si32_i64_t)si32_ml_tanh_approx_q16_f(tanh_in) / (si32_i64_t)2))),
        SI32_Q16_SCALE);
}

/* SELU: scale * (x >= 0 ? x : alpha * (exp(x) - 1)); approx: scale=1.0507 Q16=68838, alpha=1.6733 Q16=109629 */
SI32_ATTR_CONST si32_t si32_ml_selu_approx_q16_f(const si32_t x_q16)
{
    si32_i64_t scale = 68838;
    si32_i64_t alpha_scaled = 109629;
    if(x_q16 >= (si32_t)0)
    {
        return (si32_t)ml_div_floor_i64((scale * (si32_i64_t)x_q16), SI32_Q16_SCALE);
    }

    /* For very negative x, exp(x)~=0 so SELU saturates to -lambda*alpha */
    if(x_q16 < (si32_t)(-4 * 65536))
    {
        return (si32_t)(-ml_div_floor_i64((alpha_scaled * scale), SI32_Q16_SCALE));
    }

    /* exp(x) ~= 1 + x + x^2/2 for moderate negative x */
    {
        si32_i64_t x64 = (si32_i64_t)x_q16;
        si32_u64_t x_abs_u64 = ml_abs_u64(x64);
        si32_u64_t x_sq_u64 = (x_abs_u64 * x_abs_u64) / (si32_u64_t)SI32_Q16_SCALE;
        si32_i64_t x_sq_q16 = (si32_i64_t)x_sq_u64;
        si32_i64_t ex = (si32_i64_t)65536 + x64 + (x_sq_q16 / (si32_i64_t)2);
        si32_i64_t inner_scale = ml_div_floor_i64((alpha_scaled * (ex - (si32_i64_t)65536)), SI32_Q16_SCALE);
        return (si32_t)ml_div_floor_i64((scale * inner_scale), SI32_Q16_SCALE);
    }
}

/* --- Pooling ------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_ml_pool_max_step_f(const si32_t current_max, const si32_t value)
{
    return (value > current_max) ? value : current_max;
}

si32_error_t si32_ml_pool_avg_step_f(const si32_t acc, const si32_t value, const si32_t count, si32_t* const result)
{
    si32_i64_t count_minus_one = (si32_i64_t)0;
    si32_i64_t weighted = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    count_minus_one = (si32_i64_t)count - (si32_i64_t)1;
    weighted = ((si32_i64_t)acc * count_minus_one) + (si32_i64_t)value;
    *result = (si32_t)(weighted / (si32_i64_t)count);
    return SI32_SUCCESS;
}

/* --- Softmax denominator ------------------------------------------------- */

si32_error_t si32_ml_softmax_den_step_f(const si32_t acc_q16, const si32_t value_q16, const si32_t max_q16,
                                        si32_t* const result_q16)
{
    si32_i64_t diff = (si32_i64_t)0;
    si32_u64_t diff_abs_u64 = (si32_u64_t)0U;
    si32_u64_t sq_term_u64 = (si32_u64_t)0U;
    si32_i64_t sq_term_q16 = (si32_i64_t)0;
    si32_i64_t ex = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* exp(value - max) approximated as sigmoid-based: e^x ~= 1+x+x^2/2 clamped */
    diff = (si32_i64_t)value_q16 - (si32_i64_t)max_q16;
    if(diff < -(si32_i64_t)10 * 65536)
    {
        *result_q16 = acc_q16;
        return SI32_SUCCESS;
    }

    diff_abs_u64 = ml_abs_u64(diff);
    sq_term_u64 = (diff_abs_u64 * diff_abs_u64) / (si32_u64_t)131072;
    sq_term_q16 = (si32_i64_t)sq_term_u64;
    ex = (si32_i64_t)65536 + diff + sq_term_q16;

    {
        si32_i64_t final_val = (si32_i64_t)acc_q16 + ex;
        /* For reachable inputs, ex is non-negative after the early large-negative clamp above. */
        if(final_val > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result_q16 = (si32_t)final_val;
    }
    return SI32_SUCCESS;
}

/* LogSumExp update: max(current_max, new_val) */
SI32_ATTR_CONST si32_t si32_ml_logsumexp_step_f(const si32_t current_max, const si32_t new_val)
{
    return (new_val > current_max) ? new_val : current_max;
}

/* --- Distance metrics ---------------------------------------------------- */

si32_error_t si32_ml_manhattan_step_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_i64_t d64 = (si32_i64_t)a - (si32_i64_t)b;
        si32_i64_t abs_d = (d64 < 0) ? -d64 : d64;
        si32_i64_t sum = (si32_i64_t)acc + abs_d;
        if(sum > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)sum;
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ml_hamming_embed_step_f(const si32_t acc, const si32_t a, const si32_t b)
{
    si32_u32_t diff = ((si32_u32_t)a) ^ ((si32_u32_t)b);
    si32_t cnt = acc;
    while(diff != 0U)
    {
        cnt++;
        diff &= diff - 1U;
    }

    return cnt;
}

SI32_ATTR_CONST si32_t si32_ml_binary_xnor_popcount_f(const si32_t a, const si32_t b)
{
    si32_u32_t v = ~((si32_u32_t)a ^ (si32_u32_t)b);
    si32_t cnt = (si32_t)0;
    while(v != 0U)
    {
        cnt++;
        v &= v - 1U;
    }

    return cnt;
}

/* --- Quantization -------------------------------------------------------- */

si32_error_t si32_ml_quantize_f(const si32_t value, const si32_t scale_q16, const si32_t zero_point,
                                si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(scale_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    r = (((si32_i64_t)value * SI32_Q16_SCALE) / (si32_i64_t)scale_q16) + (si32_i64_t)zero_point;
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_ml_dequantize_f(const si32_t q, const si32_t scale_q16, const si32_t zero_point, si32_t* const result)
{
    si32_i64_t scaled = (si32_i64_t)0;
    si32_i64_t zero_adjusted = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    zero_adjusted = (si32_i64_t)q - (si32_i64_t)zero_point;
    scaled = ml_div_floor_i64((zero_adjusted * (si32_i64_t)scale_q16), SI32_Q16_SCALE);
    *result = (si32_t)scaled;
    return SI32_SUCCESS;
}

si32_error_t si32_ml_requantize_f(const si32_t q, const si32_t in_scale_q16, const si32_t in_zp,
                                  const si32_t out_scale_q16, const si32_t out_zp, si32_t* const result)
{
    si32_i64_t centered_q = (si32_i64_t)0;
    si32_i64_t dq = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(out_scale_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    centered_q = (si32_i64_t)q - (si32_i64_t)in_zp;
    dq = ml_div_floor_i64((centered_q * (si32_i64_t)in_scale_q16), SI32_Q16_SCALE);
    *result = (si32_t)(((dq * (si32_i64_t)65536) / (si32_i64_t)out_scale_q16) + (si32_i64_t)out_zp);
    return SI32_SUCCESS;
}

si32_error_t si32_ml_requantize_mul_shift_f(const si32_t value, const si32_t multiplier_q31, const si32_t shift,
                                            const si32_t zero_point, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ml_div_floor_i64(((si32_i64_t)value * (si32_i64_t)multiplier_q31), SI32_Q31_SCALE);
    if(shift > (si32_t)0)
    {
        r >>= (si32_u32_t)shift;
    }

    else if(shift < (si32_t)0)
    {
        r <<= (si32_u32_t)(-shift);
    }
    else
    { /* no action required */
    }

    {
        si32_i64_t final_val = r + (si32_i64_t)zero_point;
        if((final_val > (si32_i64_t)2147483647) || (final_val < (si32_i64_t)(-2147483647) - (si32_i64_t)1))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)final_val;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_ml_quant_bounds_from_minmax_f(const si32_t min, const si32_t max, const si32_t bit_count,
                                                si32_t* const scale_q16, si32_t* const zero_point)
{
    si32_t range = (si32_t)0;
    si32_u64_t levels_u = (si32_u64_t)0U;
    si32_u64_t range_u = (si32_u64_t)0U;
    si32_u64_t scale_u = (si32_u64_t)0U;
    if((scale_q16 == SI32_NULL_PTR) || (zero_point == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(max <= min)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if((bit_count <= (si32_t)0) || (bit_count > (si32_t)30))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    range = max - min;
    levels_u = ((si32_u64_t)1U << (si32_u32_t)bit_count) - (si32_u64_t)1U;
    range_u = (si32_u64_t)((si32_i64_t)range);
    scale_u = (range_u * (si32_u64_t)SI32_Q16_SCALE) / levels_u;
    *scale_q16 = (si32_t)scale_u;
    *zero_point = (si32_t)(-(((si32_i64_t)min * SI32_Q16_SCALE) / (si32_i64_t)*scale_q16));
    return SI32_SUCCESS;
}

/* --- Losses -------------------------------------------------------------- */

si32_error_t si32_ml_mse_loss_step_f(const si32_t acc, const si32_t pred, const si32_t target, si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_i64_t)pred - (si32_i64_t)target;
    {
        si32_u64_t d_bits_u64 = (si32_u64_t)0U;
        si32_u64_t sq_bits_u64 = (si32_u64_t)0U;
        si32_u64_t sq_shift_u64 = (si32_u64_t)0U;
        si32_u64_t sign_mask_u64 = (si32_u64_t)0U;
        si32_u64_t sign_fill_u64 = (si32_u64_t)0U;
        si32_u64_t sq_signed_u64 = (si32_u64_t)0U;
        si32_i64_t sq = (si32_i64_t)0;
        si32_i64_t sum = (si32_i64_t)0;

        d_bits_u64 = (si32_u64_t)d;
        sq_bits_u64 = d_bits_u64 * d_bits_u64;
        sq_shift_u64 = sq_bits_u64 >> 16U;
        sign_mask_u64 = sq_bits_u64 >> 63U;
        sign_fill_u64 = (~((si32_u64_t)0U)) << 48U;
        sq_signed_u64 = sq_shift_u64 | (((si32_u64_t)0U - sign_mask_u64) & sign_fill_u64);
        sq = (si32_i64_t)sq_signed_u64;

        sum = (si32_i64_t)acc + sq;
        if(sum > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)sum;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_ml_mae_loss_step_f(const si32_t acc, const si32_t pred, const si32_t target, si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_i64_t)pred - (si32_i64_t)target;
    if(d < 0)
    {
        d = -d;
    }

    *result = (si32_t)((si32_i64_t)acc + d);
    return SI32_SUCCESS;
}

si32_error_t si32_ml_huber_loss_step_f(const si32_t acc, const si32_t pred, const si32_t target, const si32_t delta,
                                       si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;
    si32_u64_t d_abs_u64 = (si32_u64_t)0U;
    si32_i64_t d_abs_i64 = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_i64_t)pred - (si32_i64_t)target;
    d_abs_u64 = ml_abs_u64(d);
    d_abs_i64 = (si32_i64_t)d_abs_u64;

    if(d_abs_i64 <= (si32_i64_t)delta)
    {
        si32_u64_t quad_u64 = (d_abs_u64 * d_abs_u64) / (si32_u64_t)2U;
        *result = (si32_t)((si32_i64_t)acc + (si32_i64_t)quad_u64);
    }

    else
    {
        *result = (si32_t)((si32_i64_t)acc + ((si32_i64_t)delta * d_abs_i64) - ((si32_i64_t)delta * delta / 2));
    }

    return SI32_SUCCESS;
}

/* --- Optimization -------------------------------------------------------- */

si32_error_t si32_ml_gradient_clip_f(const si32_t grad, const si32_t max_norm, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(max_norm < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(grad > max_norm)
    {
        *result = max_norm;
    }

    else if(grad < -max_norm)
    {
        *result = -max_norm;
    }

    else
    {
        *result = grad;
    }

    return SI32_SUCCESS;
}

/* --- Layer Norm ---------------------------------------------------------- */

si32_error_t si32_ml_layernorm_mean_step_f(const si32_t acc, const si32_t x, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        si32_i64_t final_val = (si32_i64_t)acc + (si32_i64_t)x;
        if((final_val > (si32_i64_t)2147483647) || (final_val < (si32_i64_t)(-2147483647) - (si32_i64_t)1))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)final_val;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_ml_layernorm_var_step_f(const si32_t acc, const si32_t x, const si32_t mean, si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_i64_t)x - (si32_i64_t)mean;
    {
        si32_u64_t d_bits_u64 = (si32_u64_t)0U;
        si32_u64_t sq_bits_u64 = (si32_u64_t)0U;
        si32_u64_t sq_shift_u64 = (si32_u64_t)0U;
        si32_u64_t sign_mask_u64 = (si32_u64_t)0U;
        si32_u64_t sign_fill_u64 = (si32_u64_t)0U;
        si32_u64_t sq_signed_u64 = (si32_u64_t)0U;
        si32_i64_t sq = (si32_i64_t)0;
        si32_i64_t sum = (si32_i64_t)0;

        d_bits_u64 = (si32_u64_t)d;
        sq_bits_u64 = d_bits_u64 * d_bits_u64;
        sq_shift_u64 = sq_bits_u64 >> 16U;
        sign_mask_u64 = sq_bits_u64 >> 63U;
        sign_fill_u64 = (~((si32_u64_t)0U)) << 48U;
        sq_signed_u64 = sq_shift_u64 | (((si32_u64_t)0U - sign_mask_u64) & sign_fill_u64);
        sq = (si32_i64_t)sq_signed_u64;

        sum = (si32_i64_t)acc + sq;
        if(sum > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)sum;
    }
    return SI32_SUCCESS;
}

/* --- Top-K --------------------------------------------------------------- */

si32_error_t si32_ml_topk_insert_f(si32_t* const arr, const si32_t k, const si32_t value)
{
    si32_t i = (si32_t)0;
    si32_t last = (si32_t)0;
    if(arr == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(k <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    last = k - (si32_t)1;

    /* If value is larger than smallest, insert and maintain sorted (descending) */
    if(value <= arr[last])
    {
        return SI32_SUCCESS;
    }

    arr[last] = value;
    for(i = last; i > (si32_t)0; i--)
    {
        si32_t prev = i - (si32_t)1;

        if(arr[prev] < arr[i])
        {
            si32_t tmp = arr[prev];
            arr[prev] = arr[i];
            arr[i] = tmp;
        }

        else
        {
            break;
        }
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_ml_topk_threshold_f(const si32_t kth_value, const si32_t candidate)
{
    return (candidate >= kth_value) ? SI32_TRUE : SI32_FALSE;
}

/* --- Attention ----------------------------------------------------------- */

si32_error_t si32_ml_attention_dot_step_f(const si32_t acc, const si32_t q, const si32_t k, const si32_t inv_sqrt_d_q16,
                                          si32_t* const result)
{
    si32_i64_t prod = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Two-stage multiply: (q*k)>>16 first, then scale by inv_sqrt_d */
    prod = ml_div_floor_i64(((si32_i64_t)q * (si32_i64_t)k), SI32_Q16_SCALE);
    prod = ml_div_floor_i64((prod * (si32_i64_t)inv_sqrt_d_q16), SI32_Q16_SCALE);
    {
        si32_i64_t final_val = (si32_i64_t)acc + prod;
        if((final_val > (si32_i64_t)2147483647) || (final_val < (si32_i64_t)(-2147483647) - (si32_i64_t)1))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)final_val;
    }
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ml_attention_mask_apply_f(const si32_t score_q16, const si32_bool_t mask,
                                                      const si32_t negative_inf_q16)
{
    return (mask == SI32_TRUE) ? score_q16 : negative_inf_q16;
}

/* --- Depthwise convolution ----------------------------------------------- */

si32_error_t si32_ml_depthwise_dot_step_f(const si32_t acc, const si32_t input, const si32_t weight,
                                          si32_t* const result)
{
    si32_i64_t scaled = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    scaled = ml_div_floor_i64(((si32_i64_t)input * (si32_i64_t)weight), SI32_Q16_SCALE);
    {
        si32_i64_t final_val = (si32_i64_t)acc + scaled;
        if((final_val > (si32_i64_t)2147483647) || (final_val < (si32_i64_t)(-2147483647) - (si32_i64_t)1))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)final_val;
    }
    return SI32_SUCCESS;
}

/* hard_sigmoid: clamp((x + 3)/6) in Q16. Q16(3)=196608, Q16(6)=393216 */
SI32_ATTR_CONST si32_t si32_ml_hard_sigmoid_q16_f(const si32_t x_q16)
{
    si32_i64_t y = ml_div_floor_i64((((si32_i64_t)x_q16 + (si32_i64_t)196608) * (si32_i64_t)10923), SI32_Q16_SCALE);
    if(y < 0)
    {
        return (si32_t)0;
    }

    if(y > (si32_i64_t)65536)
    {
        return (si32_t)65536;
    }

    return (si32_t)y;
}

/* hard_tanh: clamp(x, -1, 1) in Q16 */
SI32_ATTR_CONST si32_t si32_ml_hard_tanh_q16_f(const si32_t x_q16)
{
    if(x_q16 < -(si32_t)65536)
    {
        return -(si32_t)65536;
    }

    if(x_q16 > (si32_t)65536)
    {
        return (si32_t)65536;
    }

    return x_q16;
}

/* softplus: log(1 + e^x) ~= max(x, 0) + log(1 + e^(-|x|)), approx as relu for large |x| */
SI32_ATTR_CONST si32_t si32_ml_softplus_approx_q16_f(const si32_t x_q16)
{
    /* Approx: softplus(x) ~= x for x>>0, ~= e^x for x<<0 */
    if(x_q16 >= (si32_t)(4 * 65536))
    {
        return x_q16;
    }

    if(x_q16 <= -(si32_t)(4 * 65536))
    {
        return (si32_t)0;
    }

    /* Piecewise: log(1+exp(x)) ~= max(x,0) + ln2 * exp(-|x|) / 2 */
    {
        si32_u64_t ax_u64 = ml_abs_u64((si32_i64_t)x_q16);
        si32_i64_t base = (x_q16 > 0) ? (si32_i64_t)x_q16 : (si32_i64_t)0;
        si32_u64_t correction_u64 = (si32_u64_t)0U;
        si32_i64_t correction_q16 = (si32_i64_t)0;
        /* log(1+e^(-ax)) ~= e^(-ax) for ax>1 */
        correction_u64 = (ax_u64 * (si32_u64_t)45426) / (si32_u64_t)SI32_Q16_FOUR;
        correction_q16 = (si32_i64_t)correction_u64;

        return (si32_t)(base + ((si32_i64_t)45426 - correction_q16));
    }
}

/* elu: alpha*(e^x - 1) for x<0, x for x>=0. Approximated in Q16. */
SI32_ATTR_CONST si32_t si32_ml_elu_approx_q16_f(const si32_t x_q16, const si32_t alpha_q16)
{
    if(x_q16 >= 0)
    {
        return x_q16;
    }

    /* e^x ~= 1 + x + x^2/2 for small x, clamp at -1 */
    {
        si32_i64_t ex = (si32_i64_t)0;
        si32_i64_t xn = (si32_i64_t)x_q16;
        if(xn < -SI32_Q16_FOUR)
        {
            ex = 0;
        }

        else
        {
            si32_u64_t x_abs_u64 = ml_abs_u64(xn);
            si32_u64_t x_sq_u64 = (x_abs_u64 * x_abs_u64) / (si32_u64_t)SI32_Q16_SCALE;
            si32_i64_t x_sq_q16 = (si32_i64_t)x_sq_u64;
            ex = (si32_i64_t)65536 + xn + (x_sq_q16 / (si32_i64_t)2);
        }

        return (si32_t)ml_div_floor_i64(((si32_i64_t)alpha_q16 * (ex - (si32_i64_t)65536)), SI32_Q16_SCALE);
    }
}

si32_error_t si32_ml_int8_mac_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)acc + ((si32_i64_t)(si32_i8_t)(a & 0xFF) * (si32_i64_t)(si32_i8_t)(b & 0xFF));
    if((r > (si32_i64_t)2147483647) || (r < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ml_int8_dot4_f(const si32_t a_packed, const si32_t b_packed)
{
    si32_t sum = 0;
    si32_t i = (si32_t)0;
    for(i = 0; i < 4; i++)
    {
        si32_u32_t ai_u8 = (((si32_u32_t)a_packed >> (SI32_Q8_SHIFT * (si32_u32_t)i)) & 0xFFU);
        si32_u32_t bi_u8 = (((si32_u32_t)b_packed >> (SI32_Q8_SHIFT * (si32_u32_t)i)) & 0xFFU);
        si32_i8_t ai = (si32_i8_t)ai_u8;
        si32_i8_t bi = (si32_i8_t)bi_u8;
        sum += (si32_t)ai * (si32_t)bi;
    }

    return sum;
}

SI32_ATTR_CONST si32_t si32_ml_argmax2_f(const si32_t a, const si32_t b)
{
    return (a >= b) ? (si32_t)0 : (si32_t)1;
}

si32_error_t si32_ml_l1_step_f(const si32_t acc, const si32_t x, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)acc + ((x < 0) ? -(si32_i64_t)x : (si32_i64_t)x);
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_ml_l2_sq_step_f(const si32_t acc, const si32_t x, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)acc + ((si32_i64_t)x * (si32_i64_t)x);
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_ml_cosine_dot_step_q16_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)acc + ml_div_floor_i64(((si32_i64_t)a * (si32_i64_t)b), SI32_Q16_SCALE);
    if((r > (si32_i64_t)2147483647) || (r < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_ml_batchnorm_q16_f(const si32_t x, const si32_t mean, const si32_t inv_std_q16,
                                     const si32_t gamma_q16, const si32_t beta_q16, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ml_div_floor_i64((((si32_i64_t)x - (si32_i64_t)mean) * (si32_i64_t)inv_std_q16), SI32_Q16_SCALE);
    r = ml_div_floor_i64((r * (si32_i64_t)gamma_q16), SI32_Q16_SCALE) + (si32_i64_t)beta_q16;
    if((r > (si32_i64_t)2147483647) || (r < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_ml_pos_encoding_q16_f(const si32_t pos, const si32_t dim, const si32_t d_model, si32_t* const result)
{
    /* sin or cos depending on dim parity: approx sin/cos using nav-style piecewise */
    si32_i64_t angle = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(pos < 0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(d_model <= 0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    /* angle = pos / 10000^(2i/d_model), approximate via integer division */
    {
        si32_i64_t denom = (si32_i64_t)d_model;
        si32_t even_dim = dim - (dim % (si32_t)2);
        si32_i64_t exponent_q16 = ((si32_i64_t)even_dim * (si32_i64_t)65536) / denom;
        /* 10000^(e/65536) ~= 1 + e * ln(10000)/65536 for small e */
        si32_i64_t scale = (si32_i64_t)65536 + ((exponent_q16 * (si32_i64_t)601379) / (si32_i64_t)65536);
        if(scale <= 0)
        {
            scale = 1;
        }

        angle = ((si32_i64_t)pos * (si32_i64_t)65536) / scale;
        /* Reduce angle to [0, 9000] * 65536 / 9000 in 0.01deg space and compute sin/cos */
        if((dim & 1) == 0)
        {
            /* sin */
            si32_i64_t a = angle % (si32_i64_t)(36000);

            if(a > 18000)
            {
                a = 36000 - a;
            }

            *result = (si32_t)((a * (si32_i64_t)65536) / (si32_i64_t)9000);
        }

        else
        {
            /* cos */
            si32_i64_t a = (angle + 9000) % (si32_i64_t)(36000);

            if(a > 18000)
            {
                a = 36000 - a;
            }

            *result = (si32_t)((a * (si32_i64_t)65536) / (si32_i64_t)9000);
        }
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ml_mish_approx_q16_f(const si32_t x_q16)
{
    /* mish(x) = x * tanh(softplus(x)) */
    si32_t sp = si32_ml_softplus_approx_q16_f(x_q16);
    /* tanh(sp) ~= hard_tanh mapped: tanh_approx from prior implementation */
    si32_t tanh_sp = (si32_t)0;
    {
        if(sp >= (si32_t)65536)
        {
            tanh_sp = (si32_t)65536;
        }

        else
        {
            tanh_sp = sp;
        }
    }

    return (si32_t)ml_div_floor_i64(((si32_i64_t)x_q16 * (si32_i64_t)tanh_sp), SI32_Q16_SCALE);
}

si32_error_t si32_ml_minmax_normalize_q16_f(const si32_t value, const si32_t min, const si32_t max,
                                            si32_t* const result)
{
    si32_i64_t range = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    range = (si32_i64_t)max - (si32_i64_t)min;
    if(range == 0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    if(range < (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)((((si32_i64_t)value - (si32_i64_t)min) * (si32_i64_t)65536) / range);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_ml_argmax3_f(const si32_t a, const si32_t b, const si32_t c)
{
    if((a >= b) && (a >= c))
    {
        return (si32_t)0;
    }

    if(b >= c)
    {
        return (si32_t)1;
    }

    return (si32_t)2;
}

SI32_ATTR_CONST si32_t si32_ml_argmax4_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d)
{
    si32_t best = a;
    si32_t idx = 0;
    if(b > best)
    {
        best = b;
        idx = 1;
    }

    if(c > best)
    {
        best = c;
        idx = 2;
    }

    if(d > best)
    {
        (void)best;
        idx = 3;
    }

    return idx;
}

si32_error_t si32_ml_softmax_prob_q16_f(const si32_t value_q16, const si32_t max_q16, const si32_t denom_q16,
                                        si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(denom_q16 == 0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* numerator = e^(value - max) ~= value - max for small differences; simplified integer */
    {
        si32_i64_t diff = (si32_i64_t)value_q16 - max_q16;
        /* e^diff ~= 65536 + diff for small diff */
        si32_i64_t num = (si32_i64_t)65536 + diff;
        if(num < 0)
        {
            num = 0;
        }

        *result_q16 = (si32_t)((num * (si32_i64_t)65536) / (si32_i64_t)denom_q16);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_ml_conv1d_mac_step_f(const si32_t acc, const si32_t input, const si32_t weight, const si32_t bias,
                                       si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    si32_i64_t scaled = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    scaled = ml_div_floor_i64(((si32_i64_t)input * (si32_i64_t)weight), SI32_Q16_SCALE);
    r = (si32_i64_t)acc + scaled + (si32_i64_t)bias;
    if((r > (si32_i64_t)2147483647) || (r < -(si32_i64_t)2147483647 - 1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}
