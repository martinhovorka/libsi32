// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_power.c
 * @brief Power management and battery state functions.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_power.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define PWR_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define PWR_I64_BOUND_MIN (((si32_i64_t) - 2147483647) - (si32_i64_t)1)

/** @endcond */


si32_error_t si32_pwr_coulomb_step_f(const si32_t charge_uah, const si32_t current_ma, const si32_t dt_ms,
                                     si32_t* const result)
{
    si32_i64_t delta = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* delta_uah = current_ma * dt_ms / 3600 (milliamp * ms -> uAh) */
    delta = (si32_i64_t)current_ma * (si32_i64_t)dt_ms / (si32_i64_t)3600;
    if((delta > PWR_I64_BOUND_MAX) || (delta < PWR_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }
    {
        si32_i64_t sum = (si32_i64_t)charge_uah + delta;
        if((sum > PWR_I64_BOUND_MAX) || (sum < PWR_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)sum;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_pwr_soc_permille_f(const si32_t charge_uah, const si32_t capacity_uah, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity_uah <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)((si32_i64_t)charge_uah * (si32_i64_t)1000 / (si32_i64_t)capacity_uah);
    if(*result < (si32_t)0)
    {
        *result = (si32_t)0;
    }

    if(*result > (si32_t)1000)
    {
        *result = (si32_t)1000;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_pwr_cell_voltage_ok_f(const si32_t mv, const si32_t min_mv, const si32_t max_mv)
{
    return ((mv >= min_mv) && (mv <= max_mv)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_pwr_budget_consume_f(const si32_t budget_uw, const si32_t cost_uw, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (cost_uw > budget_uw) ? (si32_t)0 : (budget_uw - cost_uw);
    return SI32_SUCCESS;
}

si32_error_t si32_pwr_budget_replenish_f(const si32_t budget_uw, const si32_t refill_uw, const si32_t cap_uw,
                                         si32_t* const result)
{
    si32_t n = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((cap_uw <= (si32_t)0) || (refill_uw < (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    if(budget_uw > (cap_uw - refill_uw))
    {
        n = cap_uw;
    }

    else
    {
        n = budget_uw + refill_uw;
    }

    *result = n;
    return SI32_SUCCESS;
}

si32_error_t si32_pwr_energy_step_f(const si32_t energy_uj, const si32_t power_mw, const si32_t dt_ms,
                                    si32_t* const result)
{
    si32_i64_t added = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    added = (si32_i64_t)power_mw * (si32_i64_t)dt_ms;
    if((added > PWR_I64_BOUND_MAX) || (added < PWR_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }
    {
        si32_i64_t sum = (si32_i64_t)energy_uj + added;
        if((sum > PWR_I64_BOUND_MAX) || (sum < PWR_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
        *result = (si32_t)sum;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_pwr_thermal_derate_f(const si32_t capacity, const si32_t temp_mc, const si32_t ref_temp_mc,
                                       const si32_t derate_q16, si32_t* const result)
{
    si32_i64_t excess = (si32_i64_t)0;
    si32_i64_t reduction = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    excess = (si32_i64_t)temp_mc - (si32_i64_t)ref_temp_mc;
    if(excess < (si32_i64_t)0)
    {
        excess = -excess;
    }
    reduction = excess * (si32_i64_t)derate_q16 / (si32_i64_t)65536;
    *result = capacity - (si32_t)reduction;
    if(*result < (si32_t)0)
    {
        *result = (si32_t)0;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_pwr_inrush_ok_f(const si32_t current_ma, const si32_t limit_ma,
                                                 const si32_t duration_ms, const si32_t max_ms)
{
    return ((current_ma <= limit_ma) || (duration_ms <= max_ms)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_pwr_vi_to_mw_f(const si32_t voltage_mv, const si32_t current_ma, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)voltage_mv * (si32_i64_t)current_ma / (si32_i64_t)1000);
    return SI32_SUCCESS;
}

SI32_ATTR_PURE si32_bool_t si32_pwr_cell_balance_ok_f(const si32_t* const voltages, const si32_t count,
                                                      const si32_t max_deviation_mv)
{
    si32_t i = (si32_t)0;
    si32_t mn = (si32_t)0;
    si32_t mx = (si32_t)0;
    if((voltages == SI32_NULL_PTR) || (count < (si32_t)1))
    {
        return SI32_FALSE;
    }

    mn = voltages[0];
    mx = voltages[0];
    for(i = (si32_t)1; i < count; i++)
    {
        if(voltages[i] < mn)
        {
            mn = voltages[i];
        }

        if(voltages[i] > mx)
        {
            mx = voltages[i];
        }
    }

    return ((mx - mn) <= max_deviation_mv) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_pwr_pack_temperature_ok_f(const si32_t temp_x10, const si32_t min_x10,
                                                           const si32_t max_x10)
{
    return ((temp_x10 >= min_x10) && (temp_x10 <= max_x10)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_pwr_soh_estimate_f(const si32_t measured_mah, const si32_t rated_mah, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(rated_mah <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)((si32_i64_t)measured_mah * (si32_i64_t)1000 / (si32_i64_t)rated_mah);
    if(*result < (si32_t)0)
    {
        *result = (si32_t)0;
    }
    if(*result > (si32_t)1000)
    {
        *result = (si32_t)1000;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_pwr_low_soc_warning_f(const si32_t soc_permille, const si32_t warn_threshold,
                                        const si32_t crit_threshold, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(soc_permille <= crit_threshold)
    {
        *result = (si32_t)2;
    }

    else if(soc_permille <= warn_threshold)
    {
        *result = (si32_t)1;
    }

    else
    {
        *result = (si32_t)0;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_pwr_cutoff_holdoff_f(const si32_t voltage_mv, const si32_t cutoff_mv, si32_t* const counter,
                                       const si32_t hysteresis_ticks, si32_bool_t* const tripped)
{
    if((counter == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(voltage_mv <= cutoff_mv)
    {
        if(*counter < (si32_t)2147483647)
        {
            (*counter)++;
        }
    }

    else
    {
        *counter = (si32_t)0;
    }

    *tripped = (*counter >= hysteresis_ticks) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}
