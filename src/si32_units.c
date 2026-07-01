// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_units.c
 * @brief Physical unit conversions and scaling utilities.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_units.h"
#include "si32_types.h"


si32_error_t si32_uni_ppm_scale_f(const si32_t value, const si32_t ppm, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)value + ((si32_i64_t)value * (si32_i64_t)ppm / (si32_i64_t)1000000));
    return SI32_SUCCESS;
}

si32_error_t si32_uni_ppb_scale_f(const si32_t value, const si32_t ppb, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)value + ((si32_i64_t)value * (si32_i64_t)ppb / (si32_i64_t)1000000000LL));
    return SI32_SUCCESS;
}

si32_error_t si32_uni_bps_scale_f(const si32_t value, const si32_t bps, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)value + ((si32_i64_t)value * (si32_i64_t)bps / (si32_i64_t)10000));
    return SI32_SUCCESS;
}

si32_error_t si32_uni_scale_pow10_f(const si32_t value, const si32_t exponent, si32_t* const result)
{
    si32_t e = (si32_t)0;
    si32_i64_t acc = (si32_i64_t)0;
    si32_i64_t mult = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    acc = (si32_i64_t)value;
    if(exponent >= (si32_t)0)
    {
        mult = (si32_i64_t)1;
        for(e = (si32_t)0; e < exponent; e++)
        {
            mult *= (si32_i64_t)10;
        }

        *result = (si32_t)(acc * mult);
    }

    else
    {
        mult = (si32_i64_t)1;
        for(e = (si32_t)0; e < -exponent; e++)
        {
            mult *= (si32_i64_t)10;
        }

        *result = (si32_t)(acc / mult);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_uni_scale_pow2_f(const si32_t value, const si32_t exponent, si32_t* const result)
{
    si32_t e = (si32_t)0;
    si32_i64_t factor = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((exponent > (si32_t)31) || (exponent < (si32_t)-31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(exponent >= (si32_t)0)
    {
        factor = (si32_i64_t)1;
        for(e = (si32_t)0; e < exponent; e++)
        {
            factor *= (si32_i64_t)2;
        }

        *result = (si32_t)((si32_i64_t)value * factor);
    }

    else
    {
        factor = (si32_i64_t)1;
        for(e = (si32_t)0; e < -exponent; e++)
        {
            factor *= (si32_i64_t)2;
        }

        *result = (si32_t)((si32_i64_t)value / factor);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_uni_calibrate_linear_f(const si32_t raw, const si32_t gain_q16, const si32_t offset,
                                         si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)raw * (si32_i64_t)gain_q16 / (si32_i64_t)65536) + offset;
    return SI32_SUCCESS;
}

si32_error_t si32_uni_calibrate_two_point_q16_f(const si32_t raw, const si32_t raw0, const si32_t phys0_q16,
                                                const si32_t raw1, const si32_t phys1_q16, si32_t* const result_q16)
{
    si32_i64_t dr = (si32_i64_t)0;
    si32_i64_t dp = (si32_i64_t)0;
    si32_i64_t t = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    dr = (si32_i64_t)raw1 - (si32_i64_t)raw0;
    dp = (si32_i64_t)phys1_q16 - (si32_i64_t)phys0_q16;
    if(dr == (si32_i64_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    t = ((si32_i64_t)raw - (si32_i64_t)raw0) * dp / dr;
    *result_q16 = phys0_q16 + (si32_t)t;
    return SI32_SUCCESS;
}

si32_error_t si32_uni_calibrate_piecewise_f(const si32_t* const raw_points, const si32_t* const phys_points,
                                            const si32_t count, const si32_t raw, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t last_idx = (si32_t)0;
    si32_i64_t dr = (si32_i64_t)0;
    si32_i64_t t = (si32_i64_t)0;
    if((raw_points == SI32_NULL_PTR) || (phys_points == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)2)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    last_idx = count;
    last_idx--;

    if(raw <= raw_points[0])
    {
        *result = phys_points[0];
        return SI32_SUCCESS;
    }

    if(raw >= raw_points[last_idx])
    {
        *result = phys_points[last_idx];
        return SI32_SUCCESS;
    }

    for(i = (si32_t)1; i < last_idx; i++)
    {
        if(raw <= raw_points[i])
        {
            dr = (si32_i64_t)raw_points[i] - (si32_i64_t)raw_points[i - (si32_t)1];
            t = (((si32_i64_t)raw - (si32_i64_t)raw_points[i - (si32_t)1])
                 * ((si32_i64_t)phys_points[i] - (si32_i64_t)phys_points[i - (si32_t)1]))
                / dr;
            *result = phys_points[i - (si32_t)1] + (si32_t)t;
            return SI32_SUCCESS;
        }
    }

    dr = (si32_i64_t)raw_points[last_idx] - (si32_i64_t)raw_points[last_idx - (si32_t)1];
    t = (((si32_i64_t)raw - (si32_i64_t)raw_points[last_idx - (si32_t)1])
         * ((si32_i64_t)phys_points[last_idx] - (si32_i64_t)phys_points[last_idx - (si32_t)1]))
        / dr;
    *result = phys_points[last_idx - (si32_t)1] + (si32_t)t;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_uni_rate_of_change_ok_f(const si32_t previous, const si32_t current,
                                                         const si32_t limit)
{
    si32_i64_t d = (si32_i64_t)current - (si32_i64_t)previous;
    if(d < (si32_i64_t)0)
    {
        d = -d;
    }

    return (d <= (si32_i64_t)limit) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_uni_plausibility_window_f(const si32_t value, const si32_t minimum,
                                                           const si32_t maximum, const si32_t tolerance)
{
    si32_i64_t lo = (si32_i64_t)minimum - (si32_i64_t)tolerance;
    si32_i64_t hi = (si32_i64_t)maximum + (si32_i64_t)tolerance;
    return (((si32_i64_t)value >= lo) && ((si32_i64_t)value <= hi)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_uni_percent_to_q16_f(const si32_t percent, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)((si32_i64_t)percent * (si32_i64_t)65536 / (si32_i64_t)100);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_q16_to_percent_f(const si32_t value_q16, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)value_q16 * (si32_i64_t)100 / (si32_i64_t)65536);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_kmh_to_mmps_f(const si32_t speed_kmh, si32_t* const result)
{
    /* 1 km/h = 1000000/3600 mm/s ~= 277.78 mm/s; use 10000/36 = 2500/9 */
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)speed_kmh * (si32_i64_t)10000 / (si32_i64_t)36);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_mmps_to_kmh_q16_f(const si32_t speed_mmps, si32_t* const result_q16)
{
    /* 1 mm/s = 3600/1000000 km/h = 0.0036 km/h */
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)((si32_i64_t)speed_mmps * (si32_i64_t)36 * (si32_i64_t)65536 / (si32_i64_t)10000);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_rpm_to_q16_rad_per_s_f(const si32_t rpm, si32_t* const result_q16)
{
    /* omega = rpm * 2*pi / 60; pi_q16 = 205887 (pi * 65536) */
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)((si32_i64_t)rpm * (si32_i64_t)2 * (si32_i64_t)205887 / (si32_i64_t)60);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_q16_rad_per_s_to_rpm_f(const si32_t omega_q16, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)omega_q16 * (si32_i64_t)60 / ((si32_i64_t)2 * (si32_i64_t)205887));
    return SI32_SUCCESS;
}

si32_error_t si32_uni_celsius_to_kelvin_checked_f(const si32_t celsius, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(celsius < (si32_t)(-27315))
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = celsius + (si32_t)27315;
    return SI32_SUCCESS;
}

si32_error_t si32_uni_kelvin_to_celsius_checked_f(const si32_t kelvin, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(kelvin < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = kelvin - (si32_t)27315;
    return SI32_SUCCESS;
}

si32_error_t si32_uni_ms_to_hz_q16_f(const si32_t period_ms, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period_ms <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result_q16 = (si32_t)((si32_i64_t)1000 * (si32_i64_t)65536 / (si32_i64_t)period_ms);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_hz_to_period_us_f(const si32_t freq_hz, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(freq_hz <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)((si32_i64_t)1000000 / (si32_i64_t)freq_hz);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_mg_to_q16_ms2_f(const si32_t mg, si32_t* const result_q16)
{
    /* 1 g = 9.80665 m/s^2; g_q16 = 642706 (9.80665 * 65536) */
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)((si32_i64_t)mg * (si32_i64_t)642706 / (si32_i64_t)1000);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_q16_ms2_to_mg_f(const si32_t accel_q16, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)accel_q16 * (si32_i64_t)1000 / (si32_i64_t)642706);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_pa_to_mbar_f(const si32_t value_pa, si32_t* const result)
{
    /* 1 Pa = 0.01 mbar; 1000 Pa = 10 mbar */
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)value_pa / (si32_i64_t)100);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_mbar_to_pa_f(const si32_t value_mbar, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)value_mbar * (si32_i64_t)100);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_mph_to_mmps_f(const si32_t speed_mph, si32_t* const result)
{
    /* 1 mph = 1609344 mm / 3600 s ~= 447.04 mm/s */
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)speed_mph * (si32_i64_t)1609344 / (si32_i64_t)3600);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_celsius_to_fahrenheit_f(const si32_t celsius_c100, si32_t* const result)
{
    /* F = C * 9/5 + 32; units in c100 and f100 */
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)(((si32_i64_t)celsius_c100 * (si32_i64_t)9 / (si32_i64_t)5) + (si32_i64_t)3200);
    return SI32_SUCCESS;
}

si32_error_t si32_uni_fahrenheit_to_celsius_f(const si32_t fahrenheit_f100, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)(((si32_i64_t)fahrenheit_f100 - (si32_i64_t)3200) * (si32_i64_t)5 / (si32_i64_t)9);
    return SI32_SUCCESS;
}
