// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_health.c
 * @brief System health aggregation, SIL tracking, and degradation monitoring.
 * @version 1.0.0
 * @date 2026-05-20
 * Health scores
 * are in permille (0..1000).
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_health.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define HLT_MAX 1000

/** @endcond */


si32_error_t si32_hlt_min_score_f(const si32_t* const scores, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t m = (si32_t)0;
    if((scores == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    m = scores[0];
    for(i = (si32_t)1; i < count; i++)
    {
        if(scores[i] < m)
        {
            m = scores[i];
        }
    }

    *result = m;
    return SI32_SUCCESS;
}

si32_error_t si32_hlt_weighted_score_f(const si32_t* const scores, const si32_t* const weights, const si32_t count,
                                       si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_i64_t wsum = (si32_i64_t)0;
    si32_i64_t sum = (si32_i64_t)0;
    if((scores == SI32_NULL_PTR) || (weights == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    wsum = (si32_i64_t)0;
    sum = (si32_i64_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        if(weights[i] < (si32_t)0)
        {
            return SI32_ERROR_DOMAIN;
        }

        wsum += (si32_i64_t)weights[i];
        sum += (si32_i64_t)weights[i] * (si32_i64_t)scores[i];
    }

    if(wsum == (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)(sum / wsum);
    return SI32_SUCCESS;
}

si32_error_t si32_hlt_sil_level_f(const si32_t score, const si32_t* const thresholds, const si32_t count,
                                  si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t level = (si32_t)0;
    if((thresholds == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    level = (si32_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        if(score >= thresholds[i])
        {
            level = i + (si32_t)1;
        }
    }

    *result = level;
    return SI32_SUCCESS;
}

si32_error_t si32_hlt_trend_f(const si32_t prev, const si32_t curr, const si32_t dead_band, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(dead_band < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(curr > (prev + dead_band))
    {
        *result = (si32_t)1;
    }

    else if(curr < (prev - dead_band))
    {
        *result = (si32_t)-1;
    }

    else
    {
        *result = (si32_t)0;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_hlt_channel_online_step_f(const si32_t score, const si32_bool_t online, const si32_t online_threshold,
                                            const si32_t offline_threshold, si32_bool_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(online_threshold < offline_threshold)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(score >= online_threshold)
    {
        *result = SI32_TRUE;
    }

    else if(score < offline_threshold)
    {
        *result = SI32_FALSE;
    }

    else
    {
        *result = online;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_hlt_decay_step_f(const si32_t prev_score, const si32_t target, const si32_t alpha_q16,
                                   si32_t* const result)
{
    si32_i64_t diff = (si32_i64_t)0;
    si32_t step = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((alpha_q16 < (si32_t)0) || (alpha_q16 > (si32_t)65536))
    {
        return SI32_ERROR_DOMAIN;
    }

    diff = ((si32_i64_t)target - (si32_i64_t)prev_score) * (si32_i64_t)alpha_q16;
    step = (si32_t)(diff / (si32_i64_t)65536);
    *result = prev_score + step;
    if(*result < (si32_t)0)
    {
        *result = (si32_t)0;
    }

    if(*result > (si32_t)HLT_MAX)
    {
        *result = (si32_t)HLT_MAX;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_hlt_penalize_f(const si32_t score, const si32_t penalty, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(penalty < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = score - penalty;
    if(*result < (si32_t)0)
    {
        *result = (si32_t)0;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_hlt_credit_f(const si32_t score, const si32_t credit, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(credit < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    {
        si32_i64_t sum = (si32_i64_t)score + (si32_i64_t)credit;
        if(sum > (si32_i64_t)HLT_MAX)
        {
            *result = (si32_t)HLT_MAX;
        }
        else if(sum < (si32_i64_t)0)
        {
            *result = (si32_t)0;
        }
        else
        {
            *result = (si32_t)sum;
        }
    }

    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_bool_t si32_hlt_all_above_f(const si32_t* const scores, const si32_t count, const si32_t minimum)
{
    si32_t i = (si32_t)0;
    if((scores == SI32_NULL_PTR) || (count < (si32_t)1))
    {
        return SI32_FALSE;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if(scores[i] < minimum)
        {
            return SI32_FALSE;
        }
    }

    return SI32_TRUE;
}

si32_error_t si32_hlt_degraded_count_f(const si32_t* const scores, const si32_t count, const si32_t threshold,
                                       si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t n = (si32_t)0;
    if((scores == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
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
        if(scores[i] < threshold)
        {
            n++;
        }
    }

    *result = n;
    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_bool_t si32_hlt_all_below_f(const si32_t* const scores, const si32_t count, const si32_t threshold)
{
    si32_t i = (si32_t)0;
    if((scores == SI32_NULL_PTR) || (count <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if(scores[i] >= threshold)
        {
            return SI32_FALSE;
        }
    }

    return SI32_TRUE;
}

si32_error_t si32_hlt_recovery_gate_f(const si32_t score, const si32_t recovery_threshold, const si32_t quiet_ticks,
                                      const si32_t min_quiet, si32_bool_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(min_quiet < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = ((score >= recovery_threshold) && (quiet_ticks >= min_quiet)) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_hlt_score_floor_f(const si32_t score, const si32_t floor_penalty, si32_t* const result)
{
    si32_t ceiling = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(floor_penalty < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    ceiling = (si32_t)HLT_MAX - floor_penalty;
    if(ceiling < (si32_t)0)
    {
        ceiling = (si32_t)0;
    }

    *result = (score < ceiling) ? score : ceiling;
    return SI32_SUCCESS;
}

si32_error_t si32_hlt_audit_fail_step_f(si32_t* const fail_count, const si32_bool_t event, const si32_t threshold,
                                        si32_bool_t* const tripped)
{
    if((fail_count == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(threshold <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(event == SI32_TRUE)
    {
        if(*fail_count < (si32_t)2147483647)
        {
            (*fail_count)++;
        }
    }

    else
    {
        *fail_count = (si32_t)0;
    }

    *tripped = (*fail_count >= threshold) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_t si32_hlt_component_isolate_mask_f(const si32_t* const health_scores, const si32_t count,
                                                        const si32_t threshold)
{
    si32_t i = (si32_t)0;
    si32_t mask = (si32_t)0;
    si32_u32_t next_mask = (si32_u32_t)0U;

    if((health_scores == SI32_NULL_PTR) || (count < (si32_t)1) || (count > (si32_t)32))
    {
        return (si32_t)0;
    }

    mask = (si32_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        if(health_scores[i] < threshold)
        {
            next_mask = (si32_u32_t)mask;
            next_mask |= (si32_u32_t)1U << (si32_u32_t)i;
            mask = (si32_t)next_mask;
        }
    }

    return mask;
}
