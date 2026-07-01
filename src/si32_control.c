// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_control.c
 * @brief Feedback control primitives (PID, state observers, filters).
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_control.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_i64_t ctl_floor_div_q16_i64(const si32_i64_t value)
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

/** @brief Multiply two Q16 values with 64-bit intermediate precision. */
SI32_ATTR_CONST static si32_i64_t ctl_mul_q16_i64(const si32_i64_t lhs, const si32_i64_t rhs)
{
    return ctl_floor_div_q16_i64(lhs * rhs);
}

/** @brief Scale a Q16 value by an integer with 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t ctl_scale_q16_i64(const si32_i64_t value)
{
    return value * (si32_i64_t)65536;
}

/* --- PI controller ------------------------------------------------------- */

/** @endcond */


si32_error_t si32_ctl_pi_step_q16_f(const si32_t error_q16, si32_t* const integral_q16, const si32_t kp_q16,
                                    const si32_t ki_q16, si32_t* const result_q16)
{
    if((integral_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *integral_q16 = (si32_t)((si32_i64_t)*integral_q16 + (si32_i64_t)error_q16);
    *result_q16 = (si32_t)(ctl_mul_q16_i64((si32_i64_t)kp_q16, (si32_i64_t)error_q16)
                           + ctl_mul_q16_i64((si32_i64_t)ki_q16, (si32_i64_t)*integral_q16));
    return SI32_SUCCESS;
}

/* --- PID with anti-windup ------------------------------------------------ */

si32_error_t si32_ctl_pid_antiwindup_q16_f(const si32_t error_q16, si32_t* const integral_q16,
                                           const si32_t derivative_q16, const si32_t kp_q16, const si32_t ki_q16,
                                           const si32_t kd_q16, const si32_t limit_q16, si32_t* const result_q16)
{
    si32_i64_t raw = (si32_i64_t)0;
    if((integral_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Clamp integral before adding */
    {
        si32_i64_t new_int = (si32_i64_t)*integral_q16 + (si32_i64_t)error_q16;
        if(new_int > (si32_i64_t)limit_q16)
        {
            new_int = (si32_i64_t)limit_q16;
        }

        if(new_int < -(si32_i64_t)limit_q16)
        {
            new_int = -(si32_i64_t)limit_q16;
        }

        *integral_q16 = (si32_t)new_int;
    }

    raw = ctl_mul_q16_i64((si32_i64_t)kp_q16, (si32_i64_t)error_q16)
          + ctl_mul_q16_i64((si32_i64_t)ki_q16, (si32_i64_t)*integral_q16)
          + ctl_mul_q16_i64((si32_i64_t)kd_q16, (si32_i64_t)derivative_q16);
    *result_q16 = (si32_t)raw;
    return SI32_SUCCESS;
}

/* --- Integrator with saturation ------------------------------------------ */

si32_error_t si32_ctl_integrator_sat_step_q16_f(const si32_t input_q16, const si32_t limit_q16, si32_t* const state_q16)
{
    si32_i64_t s = (si32_i64_t)0;
    if(state_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    s = (si32_i64_t)*state_q16 + (si32_i64_t)input_q16;
    if(s > (si32_i64_t)limit_q16)
    {
        s = (si32_i64_t)limit_q16;
    }

    if(s < -(si32_i64_t)limit_q16)
    {
        s = -(si32_i64_t)limit_q16;
    }

    *state_q16 = (si32_t)s;
    return SI32_SUCCESS;
}

/* --- Lead-lag filter ------------------------------------------------------ */

si32_error_t si32_ctl_lead_lag_step_q16_f(const si32_t input_q16, const si32_t alpha_q16, const si32_t beta_q16,
                                          si32_t* const state_q16, si32_t* const result_q16)
{
    if((state_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)(ctl_mul_q16_i64((si32_i64_t)alpha_q16, (si32_i64_t)input_q16)
                           + ctl_mul_q16_i64((si32_i64_t)beta_q16, (si32_i64_t)*state_q16));
    *state_q16 = input_q16;
    return SI32_SUCCESS;
}

/* --- Alpha-beta tracker --------------------------------------------------- */

si32_error_t si32_ctl_alpha_beta_step_q16_f(const si32_t measurement_q16, const si32_t dt_q16, const si32_t alpha_q16,
                                            const si32_t beta_q16, si32_t* const position_q16,
                                            si32_t* const velocity_q16)
{
    si32_t residual = (si32_t)0;
    if((position_q16 == SI32_NULL_PTR) || (velocity_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Predict */
    *position_q16 =
        (si32_t)((si32_i64_t)*position_q16 + ctl_mul_q16_i64((si32_i64_t)*velocity_q16, (si32_i64_t)dt_q16));
    /* Update residual */
    residual = measurement_q16 - *position_q16;
    *position_q16 = (si32_t)((si32_i64_t)*position_q16 + ctl_mul_q16_i64((si32_i64_t)alpha_q16, (si32_i64_t)residual));
    *velocity_q16 = (si32_t)((si32_i64_t)*velocity_q16 + ctl_mul_q16_i64((si32_i64_t)beta_q16, (si32_i64_t)residual));
    return SI32_SUCCESS;
}

/* --- 1D Kalman ------------------------------------------------------------- */

si32_error_t si32_ctl_kalman1d_predict_q16_f(const si32_t control_q16, const si32_t process_noise_q16,
                                             si32_t* const state_q16, si32_t* const covariance_q16)
{
    if((state_q16 == SI32_NULL_PTR) || (covariance_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *state_q16 = (si32_t)((si32_i64_t)*state_q16 + (si32_i64_t)control_q16);
    *covariance_q16 = (si32_t)((si32_i64_t)*covariance_q16 + (si32_i64_t)process_noise_q16);
    return SI32_SUCCESS;
}

si32_error_t si32_ctl_kalman1d_update_q16_f(const si32_t measurement_q16, const si32_t measurement_noise_q16,
                                            si32_t* const state_q16, si32_t* const covariance_q16)
{
    si32_i64_t K = (si32_i64_t)0;
    si32_i64_t denom = (si32_i64_t)0;
    if((state_q16 == SI32_NULL_PTR) || (covariance_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    denom = (si32_i64_t)*covariance_q16 + (si32_i64_t)measurement_noise_q16;
    if(denom == 0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    K = ctl_scale_q16_i64((si32_i64_t)*covariance_q16) / denom;
    *state_q16 =
        (si32_t)((si32_i64_t)*state_q16 + ctl_mul_q16_i64(K, (si32_i64_t)measurement_q16 - (si32_i64_t)*state_q16));
    *covariance_q16 = (si32_t)ctl_mul_q16_i64((si32_i64_t)65536 - K, (si32_i64_t)*covariance_q16);
    return SI32_SUCCESS;
}

/* --- Rate limiters -------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_ctl_accel_limit_step_f(const si32_t current, const si32_t target, const si32_t max_velocity,
                                                   const si32_t max_acceleration)
{
    si32_t delta = target - current;
    if(delta > max_acceleration)
    {
        delta = max_acceleration;
    }

    if(delta < -max_acceleration)
    {
        delta = -max_acceleration;
    }

    if(delta > max_velocity)
    {
        delta = max_velocity;
    }

    if(delta < -max_velocity)
    {
        delta = -max_velocity;
    }

    return current + delta;
}

SI32_ATTR_CONST si32_t si32_ctl_jerk_limit_step_f(const si32_t current, const si32_t target, const si32_t max_delta,
                                                  const si32_t max_jerk)
{
    si32_t delta = target - current;

    /* Clamp to maximum velocity */
    if(delta > max_delta)
    {
        delta = max_delta;
    }

    if(delta < -max_delta)
    {
        delta = -max_delta;
    }

    /* Clamp to maximum jerk (per-step acceleration limit) */
    if(delta > max_jerk)
    {
        delta = max_jerk;
    }

    if(delta < -max_jerk)
    {
        delta = -max_jerk;
    }

    return current + delta;
}

/* --- Holdoff -------------------------------------------------------------- */

si32_error_t si32_ctl_holdoff_state_step_f(const si32_bool_t input_active, const si32_t holdoff_ticks,
                                           si32_t* const counter, si32_bool_t* const output_active)
{
    if((counter == SI32_NULL_PTR) || (output_active == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(input_active == SI32_TRUE)
    {
        if(*counter < holdoff_ticks)
        {
            (*counter)++;
        }

        *output_active = (*counter >= holdoff_ticks) ? SI32_TRUE : SI32_FALSE;
    }

    else
    {
        *counter = (si32_t)0;
        *output_active = SI32_FALSE;
    }

    return SI32_SUCCESS;
}

/* --- Back-calculation anti-windup ---------------------------------------- */

si32_error_t si32_ctl_pid_backcalc_q16_f(const si32_t error_q16, si32_t* const integral_q16,
                                         const si32_t controller_q16, const si32_t saturated_q16, const si32_t kb_q16,
                                         si32_t* const result_q16)
{
    if((integral_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        const si32_i64_t antiwindup_delta = (si32_i64_t)saturated_q16 - (si32_i64_t)controller_q16;
        const si32_i64_t back_calc = ctl_mul_q16_i64((si32_i64_t)kb_q16, antiwindup_delta);

        *integral_q16 = (si32_t)((si32_i64_t)*integral_q16 + (si32_i64_t)error_q16 + (si32_i64_t)((si32_t)back_calc));
    }

    *result_q16 = controller_q16;
    return SI32_SUCCESS;
}

/* --- Bumpless transfer ---------------------------------------------------- */

si32_error_t si32_ctl_pid_bumpless_q16_f(const si32_t manual_output_q16, const si32_t auto_output_q16,
                                         si32_t* const integral_q16, si32_t* const result_q16)
{
    if((integral_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Track manual output in integral to avoid bump when switching to auto */
    *integral_q16 = (si32_t)((si32_i64_t)*integral_q16 + ((si32_i64_t)manual_output_q16 - (si32_i64_t)auto_output_q16));
    *result_q16 = manual_output_q16;
    return SI32_SUCCESS;
}

/* --- Derivative filter ---------------------------------------------------- */

si32_error_t si32_ctl_derivative_filter_step_q16_f(const si32_t input_q16, const si32_t alpha_q16,
                                                   si32_t* const state_q16, si32_t* const result_q16)
{
    if((state_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = input_q16 - *state_q16;
    *state_q16 = (si32_t)((si32_i64_t)*state_q16 + ctl_mul_q16_i64((si32_i64_t)alpha_q16, (si32_i64_t)(*result_q16)));
    return SI32_SUCCESS;
}

/* --- Notch filter step ---------------------------------------------------- */

si32_error_t si32_ctl_notch_step_q16_f(const si32_t input_q16, const si32_t* const coeffs_q16, si32_t* const state_q16,
                                       si32_t* const result_q16)
{
    si32_i64_t y = (si32_i64_t)0;
    si32_i64_t b1_term = (si32_i64_t)0;
    si32_i64_t a1_term = (si32_i64_t)0;
    si32_i64_t b2_term = (si32_i64_t)0;
    si32_i64_t a2_term = (si32_i64_t)0;

    if((coeffs_q16 == SI32_NULL_PTR) || (state_q16 == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Second-order Direct Form II transposed: coeffs = {b0, b1, b2, a1, a2} */
    y = ctl_mul_q16_i64((si32_i64_t)coeffs_q16[0], (si32_i64_t)input_q16) + (si32_i64_t)state_q16[0];
    b1_term = ctl_floor_div_q16_i64((si32_i64_t)coeffs_q16[1] * (si32_i64_t)input_q16);
    a1_term = ctl_floor_div_q16_i64((si32_i64_t)coeffs_q16[3] * (si32_i64_t)((si32_t)y));
    b2_term = ctl_floor_div_q16_i64((si32_i64_t)coeffs_q16[2] * (si32_i64_t)input_q16);
    a2_term = ctl_floor_div_q16_i64((si32_i64_t)coeffs_q16[4] * (si32_i64_t)((si32_t)y));
    state_q16[0] = (si32_t)(b1_term - a1_term + (si32_i64_t)state_q16[1]);
    state_q16[1] = (si32_t)(b2_term - a2_term);
    *result_q16 = (si32_t)y;
    return SI32_SUCCESS;
}

/* --- Deadband ------------------------------------------------------------- */

si32_error_t si32_ctl_deadband_step_f(const si32_t value, const si32_t low, const si32_t high, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = ((value >= low) && (value <= high)) ? (si32_t)0 : value;
    return SI32_SUCCESS;
}

si32_error_t si32_ctl_deadband_q16_f(const si32_t error_q16, const si32_t deadband_q16, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((error_q16 > -deadband_q16) && (error_q16 < deadband_q16))
    {
        *result_q16 = (si32_t)0;
    }

    else
    {
        *result_q16 = error_q16;
    }

    return SI32_SUCCESS;
}

/* --- Hysteresis ----------------------------------------------------------- */

si32_error_t si32_ctl_hysteresis_step_f(const si32_t value, const si32_t on_threshold, const si32_t off_threshold,
                                        const si32_bool_t state, si32_bool_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(state == SI32_FALSE)
    {
        *result = (value >= on_threshold) ? SI32_TRUE : SI32_FALSE;
    }

    else
    {
        *result = (value <= off_threshold) ? SI32_FALSE : SI32_TRUE;
    }

    return SI32_SUCCESS;
}

/* --- Setpoint ramp -------------------------------------------------------- */

si32_error_t si32_ctl_setpoint_ramp_step_f(const si32_t current, const si32_t target, const si32_t step,
                                           si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current < target)
    {
        const si32_i64_t next = (si32_i64_t)current + (si32_i64_t)step;
        *result = (next < (si32_i64_t)target) ? (si32_t)next : target;
    }

    else if(current > target)
    {
        const si32_i64_t next = (si32_i64_t)current - (si32_i64_t)step;
        *result = (next > (si32_i64_t)target) ? (si32_t)next : target;
    }

    else
    {
        *result = target;
    }

    return SI32_SUCCESS;
}

/* --- Feedforward ---------------------------------------------------------- */

si32_error_t si32_ctl_feedforward_sum_q16_f(const si32_t feedback_q16, const si32_t feedforward_q16,
                                            si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)((si32_i64_t)feedback_q16 + (si32_i64_t)feedforward_q16);
    return SI32_SUCCESS;
}

si32_error_t si32_ctl_feedforward_add_q16_f(const si32_t feedback_out, const si32_t ff_gain_q16, const si32_t setpoint,
                                            si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = (si32_t)((si32_i64_t)feedback_out + ctl_mul_q16_i64((si32_i64_t)ff_gain_q16, (si32_i64_t)setpoint));
    return SI32_SUCCESS;
}

/* --- Residual ------------------------------------------------------------- */

si32_error_t si32_ctl_residual_q16_f(const si32_t measurement_q16, const si32_t estimate_q16, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result_q16 = measurement_q16 - estimate_q16;
    return SI32_SUCCESS;
}

/* --- State lockout -------------------------------------------------------- */

si32_error_t si32_ctl_state_lockout_step_f(const si32_t requested_state, const si32_t current_state,
                                           const si32_t min_dwell, const si32_t elapsed, si32_t* const result_state)
{
    if(result_state == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((requested_state != current_state) && (elapsed < min_dwell))
    {
        *result_state = current_state; /* locked out */
    }

    else
    {
        *result_state = requested_state;
    }

    return SI32_SUCCESS;
}

/* --- Gain schedule -------------------------------------------------------- */

si32_error_t si32_ctl_gain_schedule_f(const si32_t param, const si32_t* const breakpoints, const si32_t* const gains,
                                      const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    if((breakpoints == SI32_NULL_PTR) || (gains == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)2)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    /* Clamp below range to lowest gain */
    if(param < breakpoints[0])
    {
        *result = gains[0];
        return SI32_SUCCESS;
    }

    for(i = (si32_t)1; i < count; i++)
    {
        /* Invariant: param >= breakpoints[i-1] is guaranteed by the below-range * guard above and by the fact that we
         * only reach iteration i when * param >= breakpoints[i-1] (monotonic breakpoints assumed). * Only the upper
         * bound needs checking. */
        if(param < breakpoints[i])
        {
            si32_i64_t span = (si32_i64_t)breakpoints[i] - breakpoints[i - (si32_t)1];
            si32_i64_t t = ctl_scale_q16_i64((si32_i64_t)param - (si32_i64_t)breakpoints[i - (si32_t)1]) / span;

            *result = (si32_t)((si32_i64_t)gains[i - (si32_t)1]
                               + ctl_mul_q16_i64(t, (si32_i64_t)gains[i] - (si32_i64_t)gains[i - (si32_t)1]));

            return SI32_SUCCESS;
        }
    }

    /* Clamp above range to highest gain */
    *result = gains[count - 1];
    return SI32_SUCCESS;
}

/* --- Anti-windup clamp ---------------------------------------------------- */

si32_error_t si32_ctl_antiwindup_clamp_q16_f(const si32_t integral, const si32_t raw_output, const si32_t out_min,
                                             const si32_t out_max, const si32_t ki_q16, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(raw_output > out_max)
    {
        /* Back-calculate: reduce integral by (raw_output - out_max) / ki */
        const si32_i64_t error_to_high = (si32_i64_t)raw_output - (si32_i64_t)out_max;
        const si32_i64_t correction = ctl_scale_q16_i64(error_to_high) / (si32_i64_t)ki_q16;

        *result_q16 = (si32_t)((si32_i64_t)integral - correction);
    }

    else if(raw_output < out_min)
    {
        /* Back-calculate: increase integral by (out_min - raw_output) / ki */
        const si32_i64_t error_to_low = (si32_i64_t)out_min - (si32_i64_t)raw_output;
        const si32_i64_t correction = ctl_scale_q16_i64(error_to_low) / (si32_i64_t)ki_q16;

        *result_q16 = (si32_t)((si32_i64_t)integral + correction);
    }

    else
    {
        *result_q16 = integral;
    }

    return SI32_SUCCESS;
}

/* --- Smith predictor ------------------------------------------------------ */

si32_error_t si32_ctl_smith_predictor_f(const si32_t setpoint, const si32_t process_out, const si32_t model_out,
                                        const si32_t* const delay_buf, const si32_t buf_size, const si32_t delay_steps,
                                        const si32_t buf_head, si32_t* const result)
{
    si32_t delayed_idx = (si32_t)0;
    if((delay_buf == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((buf_size <= 0) || (delay_steps < 0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    delayed_idx = (buf_head - (delay_steps % buf_size) + buf_size) % buf_size;
    *result = setpoint - process_out - model_out + delay_buf[(si32_u32_t)delayed_idx];
    return SI32_SUCCESS;
}
