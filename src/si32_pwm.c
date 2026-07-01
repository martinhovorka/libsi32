// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_pwm.c
 * @brief PWM duty, frequency, complementary, servo, BLDC sector functions.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_pwm.h"
#include "si32_types.h"

si32_error_t si32_pwm_duty_from_fraction_q16_f(const si32_t period, const si32_t fraction_q16, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)((si32_i64_t)period * (si32_i64_t)fraction_q16 / (si32_i64_t)65536);
    return SI32_SUCCESS;
}

si32_error_t si32_pwm_fraction_from_duty_q16_f(const si32_t period, const si32_t duty, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)((si32_i64_t)duty * (si32_i64_t)65536 / (si32_i64_t)period);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_pwm_deadtime_guard_ok_f(const si32_t duty_high, const si32_t duty_low,
                                                         const si32_t period, const si32_t deadtime)
{
    si32_i64_t sum = (si32_i64_t)duty_high + (si32_i64_t)duty_low + ((si32_i64_t)deadtime * (si32_i64_t)2);
    if(period <= (si32_t)0)
    {
        return SI32_FALSE;
    }
    return (sum <= (si32_i64_t)period) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_pwm_complementary_low_f(const si32_t duty_high, const si32_t period, const si32_t deadtime,
                                          si32_t* const result)
{
    si32_t low = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    low = (period - duty_high) - ((si32_t)2 * deadtime);
    if(low < (si32_t)0)
    {
        low = (si32_t)0;
    }

    *result = low;
    return SI32_SUCCESS;
}

si32_error_t si32_pwm_servo_pulse_us_f(const si32_t angle_q16, const si32_t min_us, const si32_t max_us,
                                       const si32_t full_scale_q16, si32_t* const result)
{
    si32_i64_t range = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(full_scale_q16 == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    range = (si32_i64_t)max_us - (si32_i64_t)min_us;
    *result = min_us + (si32_t)((si32_i64_t)angle_q16 * range / (si32_i64_t)full_scale_q16);
    return SI32_SUCCESS;
}

si32_error_t si32_pwm_prescaler_f(const si32_t clock_hz, const si32_t desired_hz, const si32_t max_arr,
                                  const si32_t max_prescaler, si32_t* const prescaler, si32_t* const arr)
{
    si32_t p = (si32_t)0;
    si32_t a = (si32_t)0;
    if((prescaler == SI32_NULL_PTR) || (arr == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((desired_hz <= (si32_t)0) || (clock_hz <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    for(p = (si32_t)1; p <= max_prescaler; p++)
    {
        a = (si32_t)((si32_i64_t)clock_hz / ((si32_i64_t)p * (si32_i64_t)desired_hz));
        if((a >= (si32_t)1) && (a <= max_arr))
        {
            *prescaler = p;
            *arr = a;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_OUT_OF_RANGE;
}

SI32_ATTR_CONST si32_t si32_pwm_bldc_sector_f(const si32_t electrical_angle, const si32_t period)
{
    si32_t norm = (si32_t)0;
    if(period <= (si32_t)0)
    {
        return (si32_t)0;
    }

    norm = ((electrical_angle % period) + period) % period;
    return (norm * (si32_t)6) / period;
}

si32_error_t si32_pwm_duty_clamp_f(const si32_t duty, const si32_t period, const si32_t min_duty, const si32_t max_duty,
                                   si32_t* const result)
{
    si32_t clamped = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)period;
    clamped = duty;
    if(clamped < min_duty)
    {
        clamped = min_duty;
    }

    if(clamped > max_duty)
    {
        clamped = max_duty;
    }

    *result = clamped;
    return SI32_SUCCESS;
}

si32_error_t si32_pwm_phase_shift_f(const si32_t duty, const si32_t period, const si32_t phase_shift,
                                    si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = ((((duty + phase_shift) % period) + period) % period);
    return SI32_SUCCESS;
}

si32_error_t si32_pwm_frequency_hz_f(const si32_t clock_hz, const si32_t prescaler, const si32_t arr,
                                     si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((prescaler <= (si32_t)0) || (arr <= (si32_t)0))
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)((si32_i64_t)clock_hz / ((si32_i64_t)prescaler * (si32_i64_t)arr));
    return SI32_SUCCESS;
}

si32_error_t si32_pwm_duty_percent_x100_f(const si32_t duty, const si32_t period, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(period <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)((si32_i64_t)duty * (si32_i64_t)10000 / (si32_i64_t)period);
    return SI32_SUCCESS;
}

si32_error_t si32_pwm_soft_start_step_f(const si32_t current_duty, const si32_t target_duty, const si32_t step,
                                        si32_t* const result)
{
    si32_t next = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current_duty < target_duty)
    {
        next = current_duty + step;
        if(next > target_duty)
        {
            next = target_duty;
        }
    }

    else if(current_duty > target_duty)
    {
        next = current_duty - step;
        if(next < target_duty)
        {
            next = target_duty;
        }
    }

    else
    {
        next = current_duty;
    }

    *result = next;
    return SI32_SUCCESS;
}

si32_error_t si32_pwm_bldc_hall_sector_f(const si32_t hall_a, const si32_t hall_b, const si32_t hall_c,
                                         si32_t* const result)
{
    si32_u32_t hall = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(((hall_a != (si32_t)0) && (hall_a != (si32_t)1)) || ((hall_b != (si32_t)0) && (hall_b != (si32_t)1))
       || ((hall_c != (si32_t)0) && (hall_c != (si32_t)1)))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    hall = ((si32_u32_t)hall_a << 2U) | ((si32_u32_t)hall_b << 1U) | ((si32_u32_t)hall_c);
    switch(hall)
    {
        case 5U:
            *result = (si32_t)1;
            break;
        case 4U:
            *result = (si32_t)2;
            break;
        case 6U:
            *result = (si32_t)3;
            break;
        case 2U:
            *result = (si32_t)4;
            break;
        case 3U:
            *result = (si32_t)5;
            break;
        case 1U:
            *result = (si32_t)6;
            break;
        default:
            return SI32_ERROR_INVALID_ARGUMENT;
    }

    return SI32_SUCCESS;
}
