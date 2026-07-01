// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_signal.c
 * @brief DSP signal processing primitives.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_signal.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_Q16_SCALE ((si32_i64_t)65536)

/** @endcond */


SI32_ATTR_CONST static si32_i64_t sig_div_floor_i64(const si32_i64_t value, const si32_i64_t scale)
{
    if(value >= (si32_i64_t)0)
    {
        return value / scale;
    }

    return -(((-value) + (scale - (si32_i64_t)1)) / scale);
}

SI32_ATTR_CONST static si32_i64_t sig_arshift_i64(const si32_i64_t value, const si32_t shift)
{
    const si32_u64_t scale_u = ((si32_u64_t)1U << (si32_u32_t)shift);
    const si32_i64_t scale = (si32_i64_t)scale_u;
    return sig_div_floor_i64(value, scale);
}

SI32_ATTR_CONST static si32_u64_t sig_abs_u64(const si32_i64_t value)
{
    if(value < (si32_i64_t)0)
    {
        return ((si32_u64_t)0U - (si32_u64_t)value);
    }

    return (si32_u64_t)value;
}


/* Biquad IIR step (Direct Form II transposed), Q16 coefficients */
si32_error_t si32_sig_biquad_step_q16_f(const si32_t x, const si32_t b0, const si32_t b1, const si32_t b2,
                                        const si32_t a1, const si32_t a2, si32_t* const w1, si32_t* const w2,
                                        si32_t* const y)
{
    si32_i64_t a1_out = (si32_i64_t)0;
    si32_i64_t a2_out = (si32_i64_t)0;
    si32_i64_t b1_x = (si32_i64_t)0;
    si32_i64_t b2_x = (si32_i64_t)0;
    si32_i64_t out = (si32_i64_t)0;

    if((w1 == SI32_NULL_PTR) || (w2 == SI32_NULL_PTR) || (y == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    out = sig_div_floor_i64(((si32_i64_t)b0 * (si32_i64_t)x), SI32_Q16_SCALE) + (si32_i64_t)*w1;
    b1_x = sig_div_floor_i64(((si32_i64_t)b1 * (si32_i64_t)x), SI32_Q16_SCALE);
    b2_x = sig_div_floor_i64(((si32_i64_t)b2 * (si32_i64_t)x), SI32_Q16_SCALE);
    a1_out = sig_div_floor_i64(((si32_i64_t)a1 * out), SI32_Q16_SCALE);
    a2_out = sig_div_floor_i64(((si32_i64_t)a2 * out), SI32_Q16_SCALE);
    *w1 = (si32_t)(b1_x - a1_out + (si32_i64_t)*w2);
    *w2 = (si32_t)(b2_x - a2_out);
    *y = (si32_t)out;
    return SI32_SUCCESS;
}

/* FIR single tap accumulate */
SI32_ATTR_CONST si32_t si32_sig_fir_tap_q16_f(const si32_t acc, const si32_t coeff, const si32_t sample)
{
    return (si32_t)((si32_i64_t)acc + sig_div_floor_i64(((si32_i64_t)coeff * (si32_i64_t)sample), SI32_Q16_SCALE));
}

/* EMA: out = prev + alpha*(x - prev) / 65536 */
SI32_ATTR_CONST si32_t si32_sig_ema_step_q16_f(const si32_t prev, const si32_t x, const si32_t alpha_q16)
{
    return (si32_t)((si32_i64_t)prev
                    + sig_div_floor_i64(((si32_i64_t)alpha_q16 * ((si32_i64_t)x - (si32_i64_t)prev)), SI32_Q16_SCALE));
}

/* Moving sum: new_sum = sum + add - remove */
si32_error_t si32_sig_moving_sum_step_f(const si32_t sum, const si32_t add, const si32_t remove, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)sum + (si32_i64_t)add - (si32_i64_t)remove);
    return SI32_SUCCESS;
}

/* Peak hold: max(peak, |sample|) with decay */
SI32_ATTR_CONST si32_t si32_sig_peak_hold_step_f(const si32_t peak, const si32_t sample, const si32_t decay_q16)
{
    si32_t abs_s = (sample < (si32_t)0) ? -sample : sample;
    si32_t new_peak = (abs_s > peak) ? abs_s : (si32_t)((si32_i64_t)peak - (si32_i64_t)decay_q16);
    return (new_peak < (si32_t)0) ? (si32_t)0 : new_peak;
}

/* --- removed simple envelope variant - only pointer output version below --- */

/* Zero crossing detection */
SI32_ATTR_CONST si32_bool_t si32_sig_zero_crossing_f(const si32_t a, const si32_t b)
{
    return (((a >= (si32_t)0) && (b < (si32_t)0)) || ((a < (si32_t)0) && (b >= (si32_t)0))) ? SI32_TRUE : SI32_FALSE;
}

/* Zero crossing counter step */
SI32_ATTR_CONST si32_t si32_sig_zc_count_step_f(const si32_t count, const si32_t prev, const si32_t curr)
{
    if(si32_sig_zero_crossing_f(prev, curr) == SI32_TRUE)
    {
        return count + (si32_t)1;
    }

    return count;
}

/* Schmitt trigger */
SI32_ATTR_CONST si32_t si32_sig_schmitt_trigger_f(const si32_t state, const si32_t value, const si32_t threshold_low,
                                                  const si32_t threshold_high)
{
    if(value >= threshold_high)
    {
        return (si32_t)1;
    }

    if(value <= threshold_low)
    {
        return (si32_t)0;
    }

    return state;
}

/* CORDIC rotation step */
si32_error_t si32_sig_cordic_rotate_step_f(const si32_t x, const si32_t y, const si32_t z, const si32_t i,
                                           si32_t* const xo, si32_t* const yo, si32_t* const zo)
{
    /* CORDIC atan table (Q16 radians): atan(2^-i) for i=0..15 */
    static const si32_t atan_table[16] = {51472, 30386, 16055, 8150, 4090, 2047, 1024, 512,
                                          256,   128,   64,    32,   16,   8,    4,    2};
    si32_t d = (si32_t)0;
    if((xo == SI32_NULL_PTR) || (yo == SI32_NULL_PTR) || (zo == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((i < (si32_t)0) || (i > (si32_t)15))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    d = (z >= (si32_t)0) ? (si32_t)1 : (si32_t)-1;
    *xo = (si32_t)((si32_i64_t)x - ((si32_i64_t)d * sig_arshift_i64((si32_i64_t)y, i)));
    *yo = (si32_t)((si32_i64_t)y + ((si32_i64_t)d * sig_arshift_i64((si32_i64_t)x, i)));
    *zo = (si32_t)((si32_i64_t)z - ((si32_i64_t)d * (si32_i64_t)atan_table[i]));
    return SI32_SUCCESS;
}

/* Goertzel step: s[n] = x + coeff * s[n-1] - s[n-2] */
si32_error_t si32_sig_goertzel_step_f(const si32_t s_prev2, const si32_t s_prev1, const si32_t x,
                                      const si32_t coeff_q16, si32_t* const s_next)
{
    si32_i64_t weighted = (si32_i64_t)0;

    if(s_next == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    weighted = sig_div_floor_i64(((si32_i64_t)coeff_q16 * (si32_i64_t)s_prev1), SI32_Q16_SCALE);
    *s_next = (si32_t)((si32_i64_t)x + weighted - (si32_i64_t)s_prev2);
    return SI32_SUCCESS;
}

/* Goertzel magnitude squared */
si32_error_t si32_sig_goertzel_mag_sq_q16_f(const si32_t s1, const si32_t s2, const si32_t coeff_q16,
                                            si32_t* const mag_sq)
{
    si32_i64_t r = (si32_i64_t)0;
    if(mag_sq == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)s1 * (si32_i64_t)s1) + ((si32_i64_t)s2 * (si32_i64_t)s2)
        - (sig_div_floor_i64(((si32_i64_t)coeff_q16 * (si32_i64_t)s1), SI32_Q16_SCALE) * (si32_i64_t)s2);
    *mag_sq = (si32_t)r;
    return SI32_SUCCESS;
}

/* FFT butterfly: (or+j*oi, pr+j*pi) = (ar+br*wr-bi*wi, ai+bi*wr+br*wi), (ar-..., ai-...) */
si32_error_t si32_sig_fft_butterfly_q16_f(const si32_t ar, const si32_t ai, const si32_t br, const si32_t bi,
                                          const si32_t wr, const si32_t wi, si32_t* const or_, si32_t* const oi,
                                          si32_t* const pr, si32_t* const pi)
{
    si32_i64_t tr = (si32_i64_t)0;
    si32_i64_t ti = (si32_i64_t)0;
    if((or_ == SI32_NULL_PTR) || (oi == SI32_NULL_PTR) || (pr == SI32_NULL_PTR) || (pi == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    tr = sig_div_floor_i64(((si32_i64_t)br * (si32_i64_t)wr), SI32_Q16_SCALE)
         - sig_div_floor_i64(((si32_i64_t)bi * (si32_i64_t)wi), SI32_Q16_SCALE);
    ti = sig_div_floor_i64(((si32_i64_t)bi * (si32_i64_t)wr), SI32_Q16_SCALE)
         + sig_div_floor_i64(((si32_i64_t)br * (si32_i64_t)wi), SI32_Q16_SCALE);
    *or_ = (si32_t)((si32_i64_t)ar + tr);
    *oi = (si32_t)((si32_i64_t)ai + ti);
    *pr = (si32_t)((si32_i64_t)ar - tr);
    *pi = (si32_t)((si32_i64_t)ai - ti);
    return SI32_SUCCESS;
}

/* Bit-reversal index */
si32_error_t si32_sig_bit_rev_index_f(const si32_t i, const si32_t log2n, si32_t* const result)
{
    si32_u32_t v = (si32_u32_t)0U;
    si32_u32_t r = (si32_u32_t)0U;
    si32_u32_t k = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((log2n <= (si32_t)0) || (log2n > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    {
        si32_u32_t lo2n_u = (si32_u32_t)1U << (si32_u32_t)log2n;
        if((i < (si32_t)0) || (i >= (si32_t)lo2n_u))
        {
            return SI32_ERROR_OUT_OF_RANGE;
        }
    }

    v = (si32_u32_t)i;
    r = 0U;
    for(k = 0U; k < (si32_u32_t)log2n; k++)
    {
        r = (r << 1U) | (v & 1U);
        v >>= 1U;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* Walsh-Hadamard butterfly: p = a+b, q = a-b */
si32_error_t si32_sig_wht_butterfly_f(const si32_t a, const si32_t b, si32_t* const p, si32_t* const q)
{
    if((p == SI32_NULL_PTR) || (q == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *p = (si32_t)((si32_i64_t)a + (si32_i64_t)b);
    *q = (si32_t)((si32_i64_t)a - (si32_i64_t)b);
    return SI32_SUCCESS;
}

/* NCO phase accumulator */
SI32_ATTR_CONST si32_t si32_sig_nco_step_f(const si32_t phase, const si32_t freq_word)
{
    si32_u32_t phase_next_u = (si32_u32_t)phase + (si32_u32_t)freq_word;
    return (si32_t)phase_next_u;
}

/* 8-entry sin LUT (phase in [0, 255] maps to full period) */
SI32_ATTR_CONST si32_t si32_sig_sin_lut8_f(const si32_t phase)
{
    /* 8-sample approximation: sin(2*pi*p/256) in Q16 */
    static const si32_t lut[8] = {0, 46341, 65536, 46341, 0, -46341, -65536, -46341};
    return lut[(((si32_u32_t)phase >> 5U) & 7U)];
}

SI32_ATTR_CONST si32_t si32_sig_cos_lut8_f(const si32_t phase)
{
    si32_u32_t phase_shifted_u = (si32_u32_t)phase + 64U;

    /* cos = sin + 64 phase shift in 256-period space */
    return si32_sig_sin_lut8_f((si32_t)phase_shifted_u);
}

/* atan2 Q16: use CORDIC-based approximation */
si32_error_t si32_sig_atan2_q16_f(const si32_t y, const si32_t x, si32_t* const result)
{
    si32_i64_t ax = (si32_i64_t)0;
    si32_i64_t ay = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((x == (si32_t)0) && (y == (si32_t)0))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    ax = (x < (si32_t)0) ? -(si32_i64_t)x : (si32_i64_t)x;
    ay = (y < (si32_t)0) ? -(si32_i64_t)y : (si32_i64_t)y;
    /* Linear approximation: atan ~= (ay/(ax+ay)) in Q16 for first octant */
    {
        si32_i64_t r = (ay * SI32_Q16_SCALE) / (ax + ay);
        if(x < (si32_t)0)
        {
            r = (si32_i64_t)65536 - r;
        }

        if(y < (si32_t)0)
        {
            r = -r;
        }

        *result = (si32_t)r;
    }

    return SI32_SUCCESS;
}

/* RMS accumulate: acc + sample*sample */
si32_error_t si32_sig_rms_accumulate_f(const si32_t acc, const si32_t sample, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)acc + ((si32_i64_t)sample * (si32_i64_t)sample);
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* DTMF decode: identify strongest row/col bin */
si32_error_t si32_sig_dtmf_decode_f(const si32_t row_bin_energy, const si32_t col_bin_energy, si32_t* const row,
                                    si32_t* const col)
{
    if((row == SI32_NULL_PTR) || (col == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *row = (row_bin_energy > (si32_t)0) ? (si32_t)(row_bin_energy % (si32_t)4) : (si32_t)-1;
    *col = (col_bin_energy > (si32_t)0) ? (si32_t)(col_bin_energy % (si32_t)4) : (si32_t)-1;
    return SI32_SUCCESS;
}

/* Median of 3 */
SI32_ATTR_CONST si32_t si32_sig_median_filter3_f(const si32_t a, const si32_t b, const si32_t c)
{
    if((((a >= b) && (a <= c)) || ((a >= c) && (a <= b))))
    {
        return a;
    }

    if((((b >= a) && (b <= c)) || ((b >= c) && (b <= a))))
    {
        return b;
    }

    return c;
}

/* DC block: y[n] = x[n] - x[n-1] + alpha*y[n-1] */
si32_error_t si32_sig_dc_block_step_q16_f(const si32_t prev_in, const si32_t prev_out, const si32_t input,
                                          const si32_t alpha_q16, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)input - (si32_i64_t)prev_in
        + sig_div_floor_i64(((si32_i64_t)alpha_q16 * (si32_i64_t)prev_out), SI32_Q16_SCALE);
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* AGC step: adjust gain towards target */
si32_error_t si32_sig_agc_step_q16_f(const si32_t signal, const si32_t gain_q16, const si32_t target_q16,
                                     const si32_t attack_q16, si32_t* const result)
{
    si32_i64_t output = (si32_i64_t)0;
    si32_i64_t err = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    output = sig_div_floor_i64(((si32_i64_t)gain_q16 * (si32_i64_t)signal), SI32_Q16_SCALE);
    err = (si32_i64_t)target_q16 - ((output < 0) ? -output : output);
    *result = (si32_t)((si32_i64_t)gain_q16 + sig_div_floor_i64(((si32_i64_t)attack_q16 * err), SI32_Q16_SCALE));
    return SI32_SUCCESS;
}

/* Asymmetric slew rate limiter */
SI32_ATTR_CONST si32_t si32_sig_slew_rate_limit_f(const si32_t prev, const si32_t input, const si32_t max_rise,
                                                  const si32_t max_fall)
{
    si32_i64_t diff = (si32_i64_t)input - (si32_i64_t)prev;
    if(diff > (si32_i64_t)max_rise)
    {
        diff = (si32_i64_t)max_rise;
    }

    if(diff < -(si32_i64_t)max_fall)
    {
        diff = -(si32_i64_t)max_fall;
    }

    return (si32_t)((si32_i64_t)prev + diff);
}

/* Resonator (2nd-order) step */
si32_error_t si32_sig_resonator_step_q16_f(const si32_t s0, const si32_t s1, const si32_t coeff_q16, const si32_t x,
                                           si32_t* const next_s0, si32_t* const next_s1)
{
    si32_i64_t weighted = (si32_i64_t)0;

    if((next_s0 == SI32_NULL_PTR) || (next_s1 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *next_s1 = s0;
    weighted = sig_div_floor_i64(((si32_i64_t)coeff_q16 * (si32_i64_t)s0), SI32_Q16_SCALE);
    *next_s0 = (si32_t)((si32_i64_t)x + weighted - (si32_i64_t)s1);
    return SI32_SUCCESS;
}

/* Hann window coefficient: w(i) = 0.5 - 0.5*cos(2pi*i/n) ~= Q16 */
si32_error_t si32_sig_window_hann_q16_f(const si32_t i, const si32_t n, si32_t* const result)
{
    si32_i64_t cos_approx = (si32_i64_t)0;
    si32_i64_t span = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* cos_approx in Q16: use phase=(2*i/n)*65536, cos ~= 32768 - ... linear for integer math */
    span = (si32_i64_t)n - (((si32_i64_t)2 * (si32_i64_t)i));
    cos_approx = ((si32_i64_t)32768 * span) / (si32_i64_t)n;
    *result = (si32_t)(32768 - cos_approx);
    return SI32_SUCCESS;
}

/* Hamming window: w(i) = 0.54 - 0.46*cos(2pi*i/n) in Q16 */
si32_error_t si32_sig_window_hamming_q16_f(const si32_t i, const si32_t n, si32_t* const result)
{
    si32_i64_t cos_approx = (si32_i64_t)0;
    si32_i64_t span = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    span = (si32_i64_t)n - (((si32_i64_t)2 * (si32_i64_t)i));
    cos_approx = ((si32_i64_t)30147 * span) / (si32_i64_t)n;
    *result = (si32_t)(35389 - cos_approx);
    return SI32_SUCCESS;
}

/* Crest factor squared = peak^2 / rms_sq */
SI32_ATTR_CONST si32_t si32_sig_crest_factor_sq_f(const si32_t peak, const si32_t rms_sq)
{
    if(rms_sq <= (si32_t)0)
    {
        return (si32_t)-1;
    }

    return (si32_t)(((si32_i64_t)peak * (si32_i64_t)peak) / (si32_i64_t)rms_sq);
}

/* Energy accumulate: acc + sample*sample */
si32_error_t si32_sig_energy_accumulate_f(const si32_t acc, const si32_t sample, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)acc + ((si32_i64_t)sample * (si32_i64_t)sample);
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* Correlation step: acc + left * right */
si32_error_t si32_sig_corr_step_f(const si32_t acc, const si32_t left, const si32_t right, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)acc + ((si32_i64_t)left * (si32_i64_t)right);
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* Linear resample */
si32_error_t si32_sig_resample_linear_step_f(const si32_t prev, const si32_t next, const si32_t frac_q16,
                                             si32_t* const result)
{
    si32_i64_t delta = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    delta = (si32_i64_t)next - (si32_i64_t)prev;
    *result = (si32_t)((si32_i64_t)prev + sig_div_floor_i64(((si32_i64_t)frac_q16 * delta), SI32_Q16_SCALE));
    return SI32_SUCCESS;
}

/* PLL step: integrator, frequency, phase update */
si32_error_t si32_sig_pll_step_q16_f(const si32_t phase_error_q16, const si32_t kp_q16, const si32_t ki_q16,
                                     si32_t* const integrator_q16, si32_t* const freq_q16, si32_t* const phase_q16)
{
    si32_i64_t prop = (si32_i64_t)0;
    si32_i64_t integ = (si32_i64_t)0;
    if((integrator_q16 == SI32_NULL_PTR) || (freq_q16 == SI32_NULL_PTR) || (phase_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    prop = sig_div_floor_i64(((si32_i64_t)kp_q16 * (si32_i64_t)phase_error_q16), SI32_Q16_SCALE);
    integ = (si32_i64_t)*integrator_q16
            + sig_div_floor_i64(((si32_i64_t)ki_q16 * (si32_i64_t)phase_error_q16), SI32_Q16_SCALE);
    *integrator_q16 = (si32_t)integ;
    *freq_q16 = (si32_t)(prop + integ);
    *phase_q16 = (si32_t)((si32_i64_t)*phase_q16 + (si32_i64_t)*freq_q16);
    return SI32_SUCCESS;
}

/* I/Q magnitude squared */
si32_error_t si32_sig_iq_magnitude_sq_f(const si32_t i, const si32_t q, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)i * (si32_i64_t)i) + ((si32_i64_t)q * (si32_i64_t)q);
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* I/Q phase in Q16 */
si32_error_t si32_sig_iq_phase_q16_f(const si32_t i, const si32_t q, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_sig_atan2_q16_f(q, i, result);
}

/* Blackman window: w(i) = 0.42 - 0.5*cos + 0.08*cos(2x), Q16 approx */
si32_error_t si32_sig_window_blackman_q16_f(const si32_t i, const si32_t n, si32_t* const result)
{
    si32_i64_t span1 = (si32_i64_t)0;
    si32_i64_t span2 = (si32_i64_t)0;
    si32_i64_t c1 = (si32_i64_t)0;
    si32_i64_t c2 = (si32_i64_t)0;
    si32_t half_period = (si32_t)0;
    si32_t i_mod = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    half_period = (n / (si32_t)2) + (si32_t)1;
    i_mod = (si32_t)(i % half_period);
    span1 = (si32_i64_t)n - (((si32_i64_t)2 * (si32_i64_t)i));
    span2 = (si32_i64_t)n - (((si32_i64_t)4 * (si32_i64_t)i_mod));
    c1 = ((si32_i64_t)32768 * span1) / (si32_i64_t)n;
    c2 = ((si32_i64_t)5243 * span2) / ((si32_i64_t)n + (si32_i64_t)1);
    *result = (si32_t)(27526 - c1 + c2);
    return SI32_SUCCESS;
}

/* DC estimator step */
si32_error_t si32_sig_dc_estimator_step_q16_f(const si32_t dc_q16, const si32_t sample_q16, const si32_t alpha_q16,
                                              si32_t* const result_q16)
{
    si32_i64_t delta = (si32_i64_t)0;

    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    delta = (si32_i64_t)sample_q16 - (si32_i64_t)dc_q16;
    *result_q16 = (si32_t)((si32_i64_t)dc_q16 + sig_div_floor_i64(((si32_i64_t)alpha_q16 * delta), SI32_Q16_SCALE));
    return SI32_SUCCESS;
}

/* RMS finalize: sqrt(sum_sq / count) approximated as sum_sq/count */
si32_error_t si32_sig_rms_finalize_q16_f(const si32_t sum_sq, const si32_t count, si32_t* const result_q16)
{
    si32_i64_t mean_sq = (si32_i64_t)0;
    si32_i64_t s = (si32_i64_t)0;
    si32_i64_t x = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    mean_sq = (si32_i64_t)sum_sq / (si32_i64_t)count;
    if(mean_sq <= 0)
    {
        *result_q16 = (si32_t)0;
        return SI32_SUCCESS;
    }

    /* Integer sqrt (Newton's method) */
    x = mean_sq;
    s = (mean_sq + 1) / 2;
    while(s < x)
    {
        x = s;
        s = (s + (mean_sq / s)) / 2;
    }

    *result_q16 = (si32_t)x;
    return SI32_SUCCESS;
}

/* Notch filter step (2nd-order IIR) */
si32_error_t si32_sig_notch_step_q16_f(const si32_t x_q16, si32_t* const s1_q16, si32_t* const s2_q16,
                                       const si32_t cos_q16, const si32_t r_q16, si32_t* const result_q16)
{
    si32_i64_t feedback_q16 = (si32_i64_t)0;
    si32_i64_t pole_q16 = (si32_i64_t)0;
    si32_i64_t zero_q16 = (si32_i64_t)0;
    si32_u64_t r_abs_u64 = (si32_u64_t)0U;
    si32_u64_t r2_u64 = (si32_u64_t)0U;
    si32_i64_t w = (si32_i64_t)0;
    si32_i64_t r2_q16 = (si32_i64_t)0;
    if((s1_q16 == SI32_NULL_PTR) || (s2_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r_abs_u64 = sig_abs_u64((si32_i64_t)r_q16);
    r2_u64 = (r_abs_u64 * r_abs_u64) / (si32_u64_t)SI32_Q16_SCALE;
    r2_q16 = (si32_i64_t)r2_u64;
    feedback_q16 = sig_div_floor_i64(((si32_i64_t)2 * (si32_i64_t)r_q16 * (si32_i64_t)cos_q16), SI32_Q16_SCALE);
    pole_q16 = sig_div_floor_i64((feedback_q16 * (si32_i64_t)*s1_q16), SI32_Q16_SCALE);
    zero_q16 = sig_div_floor_i64(((si32_i64_t)2 * (si32_i64_t)cos_q16 * (si32_i64_t)*s1_q16), SI32_Q16_SCALE);
    w = (si32_i64_t)x_q16 + pole_q16 - sig_div_floor_i64((r2_q16 * (si32_i64_t)*s2_q16), SI32_Q16_SCALE);
    *result_q16 = (si32_t)(w - zero_q16 + (si32_i64_t)*s2_q16);
    *s2_q16 = *s1_q16;
    *s1_q16 = (si32_t)w;
    return SI32_SUCCESS;
}

/* Median of 5 (sorting network) */
/* NOLINTNEXTLINE(readability-function-cognitive-complexity) */
SI32_ATTR_CONST si32_t si32_sig_median5_f(si32_t a, si32_t b, si32_t c, si32_t d, si32_t e)
{
    si32_t values[5] = {0};
    si32_t i = (si32_t)0;

    values[0] = a;
    values[1] = b;
    values[2] = c;
    values[3] = d;
    values[4] = e;

    for(i = (si32_t)1; i < (si32_t)5; i++)
    {
        si32_t key = values[i];
        si32_t j = i;

        while(j > (si32_t)0)
        {
            if(values[j - (si32_t)1] <= key)
            {
                break;
            }

            values[j] = values[j - (si32_t)1];
            j--;
        }

        values[j] = key;
    }

    return values[2];
}

/* Welford online variance step */
si32_error_t si32_sig_variance_welford_step_f(const si32_t count, const si32_t prev_mean, const si32_t prev_m2,
                                              const si32_t sample, si32_t* const new_mean, si32_t* const new_m2)
{
    si32_i64_t delta = (si32_i64_t)0;
    si32_i64_t delta2 = (si32_i64_t)0;
    si32_i64_t mean = (si32_i64_t)0;
    if((new_mean == SI32_NULL_PTR) || (new_m2 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_DOMAIN;
    }

    delta = (si32_i64_t)sample - (si32_i64_t)prev_mean;
    mean = (si32_i64_t)prev_mean + (delta / (si32_i64_t)count);
    delta2 = (si32_i64_t)sample - mean;
    *new_mean = (si32_t)mean;
    *new_m2 = (si32_t)((si32_i64_t)prev_m2 + (delta * delta2));
    return SI32_SUCCESS;
}

/* Dithered quantization */
si32_error_t si32_sig_quantize_dither_f(const si32_t value, si32_t* const dither_state, const si32_t bits,
                                        si32_t* const result)
{
    si32_u32_t dither_u32 = (si32_u32_t)0U;
    si32_u32_t step_u32 = (si32_u32_t)0U;
    si32_t step = (si32_t)0;
    si32_t dithered = (si32_t)0;
    if((dither_state == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((bits <= (si32_t)0) || (bits > (si32_t)30))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    step_u32 = ((si32_u32_t)1U << (si32_u32_t)bits);
    step = (si32_t)step_u32;
    /* Simple TPDF dither from previous state */
    dither_u32 = ((((si32_u32_t)*dither_state * 1664525U) + 1013904223U) & 0x7FFFFFFFU);
    *dither_state = (si32_t)dither_u32;
    dithered = value + (*dither_state % step) - (step / (si32_t)2);
    *result = (dithered / step) * step;
    return SI32_SUCCESS;
}

/* Envelope follower with output pointer variant */
si32_error_t si32_sig_envelope_step_q16_f(const si32_t input, si32_t* const envelope, const si32_t decay_q16,
                                          si32_t* const result)
{
    si32_t abs_in = (si32_t)0;
    si32_i64_t decay_step = (si32_i64_t)0;

    if((envelope == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    abs_in = (input < (si32_t)0) ? -input : input;
    if(abs_in > *envelope)
    {
        *envelope = abs_in;
    }

    else
    {
        decay_step = sig_div_floor_i64(((si32_i64_t)decay_q16 * (si32_i64_t)*envelope), SI32_Q16_SCALE);
        *envelope = (si32_t)((si32_i64_t)*envelope - decay_step);
    }

    *result = *envelope;
    return SI32_SUCCESS;
}
