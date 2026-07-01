// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_redundancy.c
 * @brief Redundant voting, confidence-weighted fusion, and disagreement detection.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_redundancy.h"
#include "si32_types.h"

/** @cond INTERNAL */


/* Compute |a - b| using 64-bit arithmetic to avoid signed-overflow UB. */
SI32_ATTR_CONST static si32_i64_t red_abs_diff(const si32_t a, const si32_t b)
{
    const si32_i64_t d = (si32_i64_t)a - (si32_i64_t)b;
    return (d < (si32_i64_t)0) ? -d : d;
}

/** @endcond */


SI32_ATTR_CONST si32_bool_t si32_red_pair_consistent_f(const si32_t left, const si32_t right, const si32_t tolerance)
{
    return (red_abs_diff(left, right) <= (si32_i64_t)tolerance) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_red_vote_2oo2_f(const si32_t left, const si32_t right, const si32_t tolerance, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(red_abs_diff(left, right) > (si32_i64_t)tolerance)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* Overflow-safe average: split LSBs to avoid (left+right) overflow. */
    *result = (left / (si32_t)2) + (right / (si32_t)2) + ((((si32_t)1 & left) + ((si32_t)1 & right)) / (si32_t)2);
    return SI32_SUCCESS;
}

si32_error_t si32_red_vote_1oo2_f(const si32_t left, const si32_t right, const si32_t preferred_index,
                                  si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (preferred_index == (si32_t)0) ? left : right;
    return SI32_SUCCESS;
}

si32_error_t si32_red_vote_2oo3_f(const si32_t a, const si32_t b, const si32_t c, const si32_t tolerance,
                                  si32_t* const result)
{
    si32_i64_t dab = (si32_i64_t)0;
    si32_i64_t dac = (si32_i64_t)0;
    si32_i64_t dbc = (si32_i64_t)0;
    const si32_i64_t tol = (si32_i64_t)tolerance;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    dab = red_abs_diff(a, b);
    dac = red_abs_diff(a, c);
    dbc = red_abs_diff(b, c);

    if(dab <= tol)
    {
        *result = a;
        return SI32_SUCCESS;
    }

    if(dac <= tol)
    {
        *result = a;
        return SI32_SUCCESS;
    }

    if(dbc <= tol)
    {
        *result = b;
        return SI32_SUCCESS;
    }

    return SI32_ERROR_DOMAIN;
}

si32_error_t si32_red_outlier_index3_f(const si32_t a, const si32_t b, const si32_t c, const si32_t tolerance,
                                       si32_t* const result)
{
    si32_i64_t dab = (si32_i64_t)0;
    si32_i64_t dac = (si32_i64_t)0;
    si32_i64_t dbc = (si32_i64_t)0;
    const si32_i64_t tol = (si32_i64_t)tolerance;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    dab = red_abs_diff(a, b);
    dac = red_abs_diff(a, c);
    dbc = red_abs_diff(b, c);

    if((dab > tol) && (dac > tol))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if((dab > tol) && (dbc > tol))
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    if((dac > tol) && (dbc > tol))
    {
        *result = (si32_t)2;
        return SI32_SUCCESS;
    }

    return SI32_ERROR_NOT_FOUND;
}

si32_error_t si32_red_channel_disagreement_span_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t mn = (si32_t)0;
    si32_t mx = (si32_t)0;
    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    mn = values[0];
    mx = values[0];
    for(i = (si32_t)1; i < count; i++)
    {
        if(values[i] < mn)
        {
            mn = values[i];
        }

        if(values[i] > mx)
        {
            mx = values[i];
        }
    }

    {
        const si32_i64_t span = (si32_i64_t)mx - (si32_i64_t)mn;
        /* span of [INT32_MIN, INT32_MAX] = 2^32 - 1 which exceeds INT32_MAX */
        if(span > (si32_i64_t)0x7FFFFFFF)
        {
            return SI32_ERROR_OVERFLOW;
        }

        *result = (si32_t)span;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_red_confidence_weighted_mean_q16_f(const si32_t* const values, const si32_t* const weights_q16,
                                                     const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_i64_t wsum = (si32_i64_t)0;
    si32_i64_t vsum = (si32_i64_t)0;
    if((values == SI32_NULL_PTR) || (weights_q16 == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    wsum = (si32_i64_t)0;
    vsum = (si32_i64_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        wsum += (si32_i64_t)weights_q16[i];
        vsum += (si32_i64_t)weights_q16[i] * (si32_i64_t)values[i];
    }

    if(wsum == (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)(vsum / wsum);
    return SI32_SUCCESS;
}

si32_error_t si32_red_confidence_update_q16_f(const si32_t confidence_q16, const si32_t innovation_q16,
                                              const si32_t gain_q16, si32_t* const result)
{
    si32_i64_t update = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    update = (si32_i64_t)innovation_q16 * (si32_i64_t)gain_q16 / (si32_i64_t)65536;
    *result = confidence_q16 - (si32_t)update;
    if(*result < (si32_t)0)
    {
        *result = (si32_t)0;
    }

    if(*result > (si32_t)65536)
    {
        *result = (si32_t)65536;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_red_crosscheck_rate_f(const si32_t left_prev, const si32_t left_curr, const si32_t right_prev,
                                        const si32_t right_curr, const si32_t tolerance, si32_bool_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        /* Use 64-bit to avoid overflow when deltas span the full int32 range. */
        const si32_i64_t dl64 = (si32_i64_t)left_curr - (si32_i64_t)left_prev;
        const si32_i64_t dr64 = (si32_i64_t)right_curr - (si32_i64_t)right_prev;
        const si32_i64_t raw = dl64 - dr64;
        const si32_i64_t abs_d = (raw < (si32_i64_t)0) ? -raw : raw;
        *result = (abs_d <= (si32_i64_t)tolerance) ? SI32_TRUE : SI32_FALSE;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_red_sensor_fuse_dual_q16_f(const si32_t primary_q16, const si32_t secondary_q16,
                                             const si32_t weight_primary_q16, const si32_t tolerance_q16,
                                             si32_t* const result_q16)
{
    si32_i64_t w = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(red_abs_diff(primary_q16, secondary_q16) > (si32_i64_t)tolerance_q16)
    {
        *result_q16 = primary_q16;
        return SI32_SUCCESS;
    }

    w = (si32_i64_t)weight_primary_q16;
    *result_q16 = (si32_t)(((w * (si32_i64_t)primary_q16) + (((si32_i64_t)65536 - w) * (si32_i64_t)secondary_q16))
                           / (si32_i64_t)65536);
    return SI32_SUCCESS;
}

si32_error_t si32_red_sensor_fuse_triple_median_f(const si32_t a, const si32_t b, const si32_t c, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((((a <= b) && (b <= c)) || ((c <= b) && (b <= a))))
    {
        *result = b;
    }

    else if((((b <= a) && (a <= c)) || ((c <= a) && (a <= b))))
    {
        *result = a;
    }

    else
    {
        *result = c;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_red_vote_2oo4_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d,
                                  const si32_t tolerance, si32_t* const result)
{
    si32_t vals[4] = {0};
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_t agree = (si32_t)0;
    si32_t best = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    vals[0] = a;
    vals[1] = b;
    vals[2] = c;
    vals[3] = d;
    best = (si32_t)-1;
    for(i = (si32_t)0; i < (si32_t)4; i++)
    {
        agree = (si32_t)0;
        for(j = (si32_t)0; j < (si32_t)4; j++)
        {
            if(red_abs_diff(vals[i], vals[j]) <= (si32_i64_t)tolerance)
            {
                agree++;
            }
        }

        if(agree >= (si32_t)2)
        {
            best = i;
            break;
        }
    }

    if(best < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = vals[best];
    return SI32_SUCCESS;
}

si32_error_t si32_red_vote_masked_f(const si32_t* const values, const si32_t count, const si32_t valid_mask,
                                    const si32_t tolerance, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_t agree = (si32_t)0;
    si32_t best = (si32_t)0;
    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((count < (si32_t)1) || (count > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    best = (si32_t)-1;
    for(i = (si32_t)0; i < count; i++)
    {
        if(((si32_u32_t)valid_mask & ((si32_u32_t)1U << (si32_u32_t)i)) == 0U)
        {
            continue;
        }

        agree = (si32_t)0;
        for(j = (si32_t)0; j < count; j++)
        {
            if(((si32_u32_t)valid_mask & ((si32_u32_t)1U << (si32_u32_t)j)) == 0U)
            {
                continue;
            }

            if(red_abs_diff(values[i], values[j]) <= (si32_i64_t)tolerance)
            {
                agree++;
            }
        }

        if(agree > (count / 2))
        {
            best = i;
            break;
        }
    }

    if(best < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = values[best];
    return SI32_SUCCESS;
}

si32_error_t si32_red_disagreement_matrix_f(const si32_t* const values, const si32_t count, const si32_t tolerance,
                                            si32_t* const matrix)
{
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_u32_t row_mask = (si32_u32_t)0U;

    if((values == SI32_NULL_PTR) || (matrix == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((count < (si32_t)1) || (count > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        matrix[i] = (si32_t)0;
        for(j = (si32_t)0; j < count; j++)
        {
            const si32_i64_t dv = red_abs_diff(values[i], values[j]);
            if(dv > (si32_i64_t)tolerance)
            {
                row_mask = (si32_u32_t)matrix[i];
                row_mask |= (si32_u32_t)1U << (si32_u32_t)j;
                matrix[i] = (si32_t)row_mask;
            }
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_red_agreement_count_f(const si32_t reference, const si32_t* const values, const si32_t count,
                                        const si32_t tolerance, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t n = (si32_t)0;
    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    n = (si32_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        const si32_i64_t dv = red_abs_diff(values[i], reference);
        if(dv <= (si32_i64_t)tolerance)
        {
            n++;
        }
    }

    *result = n;
    return SI32_SUCCESS;
}
