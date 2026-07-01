// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_schedule.c
 * @brief Scheduling arithmetic: deadlines, jitter, budgets, hyperperiods.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_schedule.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_SCH_I64_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/** @endcond */


si32_error_t si32_sch_deadline_margin_f(const si32_t now, const si32_t deadline, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = deadline - now;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_jitter_from_period_f(const si32_t actual_delta, const si32_t nominal_period, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = actual_delta - nominal_period;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_jitter_bounds_step_f(const si32_t jitter, si32_t* const min_jitter, si32_t* const max_jitter)
{
    if((min_jitter == SI32_NULL_PTR) || (max_jitter == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(jitter < *min_jitter)
    {
        *min_jitter = jitter;
    }

    if(jitter > *max_jitter)
    {
        *max_jitter = jitter;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_sch_release_time_next_f(const si32_t release_time, const si32_t period, const si32_t phase,
                                          si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    {
        si32_i64_t sum = (si32_i64_t)release_time + (si32_i64_t)period + (si32_i64_t)phase;
        if((sum > (si32_i64_t)2147483647) || (sum < SI32_SCH_I64_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)sum;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_sch_slot_index_f(const si32_t now, const si32_t epoch, const si32_t slot_period,
                                   const si32_t slot_count, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((slot_period <= (si32_t)0) || (slot_count <= (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(now < epoch)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = ((now - epoch) / slot_period) % slot_count;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_budget_consume_f(const si32_t remaining_budget, const si32_t cost, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(cost < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (cost > remaining_budget) ? (si32_t)0 : (remaining_budget - cost);
    return SI32_SUCCESS;
}

si32_error_t si32_sch_budget_replenish_f(const si32_t remaining_budget, const si32_t refill, const si32_t capacity,
                                         si32_t* const result)
{
    si32_t new_val = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((capacity <= (si32_t)0) || (refill < (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    if(remaining_budget > (capacity - refill))
    {
        new_val = capacity;
    }

    else
    {
        new_val = remaining_budget + refill;
    }

    *result = new_val;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_age_of_information_f(const si32_t now, const si32_t sample_time, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(now < sample_time)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    *result = now - sample_time;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_sch_timestamp_fresh_f(const si32_t now, const si32_t sample_time, const si32_t max_age)
{
    return ((now - sample_time) <= max_age) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_sch_hyperperiod_lcm_f(const si32_t* const periods, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t a = (si32_t)0;
    si32_t b = (si32_t)0;
    si32_t t = (si32_t)0;
    si32_t lcm = (si32_t)0;
    if((periods == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    lcm = periods[0];
    if(lcm <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    for(i = (si32_t)1; i < count; i++)
    {
        a = lcm;
        b = periods[i];
        if(b <= (si32_t)0)
        {
            return SI32_ERROR_DOMAIN;
        }

        while(b != (si32_t)0)
        {
            t = b;
            b = a % b;
            a = t;
        } /* GCD */

        /* LCM = lcm * periods[i] / gcd */
        if(lcm > (si32_t)2147483647 / periods[i])
        {
            return SI32_ERROR_OVERFLOW;
        }

        lcm = (lcm * periods[i]) / a;
    }

    *result = lcm;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_period_miss_count_f(const si32_t now, const si32_t last_trigger, const si32_t period,
                                          si32_t* const result)
{
    si32_t elapsed = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    elapsed = now - last_trigger;
    if(elapsed < (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    *result = elapsed / period;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_backoff_exp2_f(const si32_t base_delay, const si32_t exponent, const si32_t cap_delay,
                                     si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t d = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((base_delay < (si32_t)0) || (cap_delay < base_delay))
    {
        return SI32_ERROR_DOMAIN;
    }

    if(exponent < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    d = base_delay;
    for(i = (si32_t)0; i < exponent; i++)
    {
        if(d > (cap_delay / 2))
        {
            d = cap_delay;
            break;
        }

        d *= 2;
    }

    *result = d;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_phase_error_mod_f(const si32_t now, const si32_t phase, const si32_t period, si32_t* const result)
{
    si32_t offset = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    offset = now % period;
    *result = offset - phase;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_schedule_slack_f(const si32_t now, const si32_t finish_by, const si32_t worst_case_cost,
                                       si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = finish_by - now - worst_case_cost;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_tdm_slot_f(const si32_t tick, const si32_t num_slots, const si32_t slot_duration,
                                 si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((num_slots <= (si32_t)0) || (slot_duration <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (tick / slot_duration) % num_slots;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_utilization_sum_q16_f(const si32_t* const util_q16, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_i64_t sum = (si32_i64_t)0;
    if((util_q16 == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    sum = (si32_i64_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        sum += (si32_i64_t)util_q16[i];
    }

    {
        const si32_i64_t k_int32_min = -2147483648LL;
        if((sum > (si32_i64_t)65536) || (sum < k_int32_min))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    *result = (si32_t)sum;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_overrun_step_f(si32_t* const overrun_count, const si32_bool_t overran, const si32_t threshold,
                                     si32_bool_t* const tripped)
{
    if((overrun_count == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(threshold <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(overran == SI32_TRUE)
    {
        if(*overrun_count < (si32_t)2147483647)
        {
            (*overrun_count)++;
        }
    }
    else
    {
        *overrun_count = (si32_t)0;
    }

    *tripped = (*overrun_count >= threshold) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_sch_earliest_deadline_f(const si32_t* const deadlines, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t idx = (si32_t)0;
    if((deadlines == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    idx = (si32_t)0;
    for(i = (si32_t)1; i < count; i++)
    {
        if(deadlines[i] < deadlines[idx])
        {
            idx = i;
        }
    }

    *result = idx;
    return SI32_SUCCESS;
}
