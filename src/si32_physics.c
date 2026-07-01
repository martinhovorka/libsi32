// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_physics.c
 * @brief Physics simulation primitives (Q16 fixed-point, integer scaled).
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_physics.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_i64_t phy_floor_div_pow2_i64(const si32_i64_t value, const si32_u32_t shift)
{
    si32_u64_t magnitude = (si32_u64_t)0U;
    si32_u64_t quotient = (si32_u64_t)0U;
    si32_u64_t remainder_mask = (si32_u64_t)0U;

    magnitude = (value < (si32_i64_t)0) ? ((si32_u64_t)0U - (si32_u64_t)value) : (si32_u64_t)value;
    quotient = magnitude >> shift;
    remainder_mask = ((si32_u64_t)1U << shift) - (si32_u64_t)1U;

    if((value < (si32_i64_t)0) && ((magnitude & remainder_mask) != (si32_u64_t)0U))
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

/** @brief Floor division in Q16 format using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t phy_floor_div_q16_i64(const si32_i64_t value)
{
    return phy_floor_div_pow2_i64(value, (si32_u32_t)16U);
}

/** @brief Floor division in Q17 format using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t phy_floor_div_q17_i64(const si32_i64_t value)
{
    return phy_floor_div_pow2_i64(value, (si32_u32_t)17U);
}

/** @brief Multiply two Q16 values with 64-bit intermediate precision. */
SI32_ATTR_CONST static si32_i64_t phy_mul_q16_i64(const si32_i64_t lhs, const si32_i64_t rhs)
{
    return phy_floor_div_q16_i64(lhs * rhs);
}

/** @brief Scale a Q16 value by an integer with 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t phy_scale_q16_i64(const si32_i64_t value)
{
    return value * (si32_i64_t)65536;
}


/* x = v0*t + 0.5*a*t^2 in Q16 arithmetic */

/** @endcond */

si32_error_t si32_phy_displacement_q16_f(const si32_t v0, const si32_t a, const si32_t t, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    {
        const si32_i64_t accel_term = phy_mul_q16_i64((si32_i64_t)a, (si32_i64_t)t);

        r = phy_mul_q16_i64((si32_i64_t)v0, (si32_i64_t)t) + phy_floor_div_q17_i64(accel_term * (si32_i64_t)t);
    }
    if((r > (si32_i64_t)2147483647) || (r < (si32_i64_t)-2147483648LL))
    {
        return SI32_ERROR_OVERFLOW;
    }
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* v = v0 + a*t in Q16 */
si32_error_t si32_phy_velocity_q16_f(const si32_t v0, const si32_t a, const si32_t t, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)v0 + phy_mul_q16_i64((si32_i64_t)a, (si32_i64_t)t);
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < (si32_i64_t)-2147483648LL)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* h = v0y*t - (g*t^2)/2 (integer scaled, not Q16) */
si32_error_t si32_phy_projectile_height_f(const si32_t v0y, const si32_t g, const si32_t t, si32_t* const result)
{
    si32_i64_t h = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    h = ((si32_i64_t)v0y * (si32_i64_t)t) - (((si32_i64_t)g * (si32_i64_t)t * (si32_i64_t)t) / (si32_i64_t)2);
    if((h > (si32_i64_t)2147483647) || (h < (si32_i64_t)-2147483648LL))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)h;
    return SI32_SUCCESS;
}

/* t_peak = v0y / g */
si32_error_t si32_phy_projectile_peak_time_f(const si32_t v0y, const si32_t g, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(g == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = v0y / g;
    return SI32_SUCCESS;
}

/* Verlet: x_next = 2*x_curr - x_prev + a * dt_sq_q16 (>>16) */
si32_error_t si32_phy_verlet_step_q16_f(const si32_t x_curr, const si32_t x_prev, const si32_t a,
                                        const si32_t dt_sq_q16, si32_t* const x_next)
{
    si32_i64_t r = (si32_i64_t)0;
    if(x_next == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)2 * (si32_i64_t)x_curr) - (si32_i64_t)x_prev
        + phy_mul_q16_i64((si32_i64_t)a, (si32_i64_t)dt_sq_q16);
    *x_next = (si32_t)r;
    return SI32_SUCCESS;
}

/* Euler: x_next = x + v * dt_q16 / 65536 */
si32_error_t si32_phy_euler_step_q16_f(const si32_t x, const si32_t v, const si32_t dt_q16, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)x + phy_mul_q16_i64((si32_i64_t)v, (si32_i64_t)dt_q16);
    if((r > (si32_i64_t)2147483647) || (r < (si32_i64_t)-2147483648LL))
    {
        return SI32_ERROR_OVERFLOW;
    }
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* p = m * v / 65536 (Q16) */
si32_error_t si32_phy_momentum_q16_f(const si32_t m, const si32_t v, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = phy_mul_q16_i64((si32_i64_t)m, (si32_i64_t)v);
    if((r > (si32_i64_t)2147483647) || (r < (si32_i64_t)-2147483648LL))
    {
        return SI32_ERROR_OVERFLOW;
    }
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* KE = m * v^2 / (2 * 65536^2) scaled */
si32_error_t si32_phy_kinetic_energy_q16_f(const si32_t m, const si32_t v, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    si32_u64_t v_mag = (si32_u64_t)0U;
    si32_u64_t v2_q16 = (si32_u64_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    v_mag = (v < 0) ? (si32_u64_t)(-((si32_i64_t)v)) : (si32_u64_t)v;
    v2_q16 = (v_mag * v_mag) >> 16U;
    r = phy_floor_div_q17_i64((si32_i64_t)m * (si32_i64_t)v2_q16);
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* F = k * x */
si32_error_t si32_phy_spring_force_f(const si32_t k, const si32_t x, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = -((si32_i64_t)k * (si32_i64_t)x);
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < (si32_i64_t)-2147483648LL)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* 1D elastic collision: v1' = (m1-m2)*v1 + 2*m2*v2 / (m1+m2), similarly v2' */
si32_error_t si32_phy_elastic_collision_1d_f(const si32_t m1, const si32_t v1, const si32_t m2, const si32_t v2,
                                             si32_t* const v1_out, si32_t* const v2_out)
{
    si32_i64_t total_m = (si32_i64_t)0;
    if((v1_out == SI32_NULL_PTR) || (v2_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((m1 <= (si32_t)0) || (m2 <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    total_m = (si32_i64_t)m1 + (si32_i64_t)m2;
    {
        const si32_i64_t delta_m12 = (si32_i64_t)m1 - (si32_i64_t)m2;
        const si32_i64_t delta_m21 = (si32_i64_t)m2 - (si32_i64_t)m1;

        *v1_out =
            (si32_t)((((delta_m12 * (si32_i64_t)v1) + ((si32_i64_t)2 * (si32_i64_t)m2 * (si32_i64_t)v2))) / total_m);
        *v2_out =
            (si32_t)((((delta_m21 * (si32_i64_t)v2) + ((si32_i64_t)2 * (si32_i64_t)m1 * (si32_i64_t)v1))) / total_m);
    }
    return SI32_SUCCESS;
}

/* Center of mass: xcm = (m1*x1 + m2*x2) / (m1+m2) */
si32_error_t si32_phy_center_of_mass_1d_f(const si32_t m1, const si32_t x1, const si32_t m2, const si32_t x2,
                                          si32_t* const result)
{
    si32_i64_t total_m = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((m1 <= (si32_t)0) || (m2 <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    total_m = (si32_i64_t)m1 + (si32_i64_t)m2;
    *result = (si32_t)((((si32_i64_t)m1 * (si32_i64_t)x1) + ((si32_i64_t)m2 * (si32_i64_t)x2)) / total_m);
    return SI32_SUCCESS;
}

/* J = F * dt_q16 / 65536 */
si32_error_t si32_phy_impulse_q16_f(const si32_t f, const si32_t dt_q16, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = phy_mul_q16_i64((si32_i64_t)f, (si32_i64_t)dt_q16);
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* Newton cooling: dT/dt = -k*(T-Tamb) => T_new = T - k_q16*(T-Tamb)>>16 */
SI32_ATTR_CONST si32_t si32_phy_newton_cooling_step_q16_f(const si32_t t, const si32_t t_amb, const si32_t alpha_q16)
{
    si32_i64_t delta = (si32_i64_t)t - (si32_i64_t)t_amb;
    si32_i64_t cooling = phy_mul_q16_i64((si32_i64_t)alpha_q16, delta);
    return (si32_t)((si32_i64_t)t - cooling);
}

/* V = I * R: v_mv = i_ma * r_ohm / 1000 */
si32_error_t si32_phy_ohms_law_f(const si32_t i_ma, const si32_t r_ohm, si32_t* const v_mv)
{
    if(v_mv == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *v_mv = (si32_t)((si32_i64_t)i_ma * (si32_i64_t)r_ohm);
    return SI32_SUCCESS;
}

/* P = V * I: p_mw = v_mv * i_ma / 1000 */
si32_error_t si32_phy_electric_power_f(const si32_t v_mv, const si32_t i_ma, si32_t* const p_uw)
{
    if(p_uw == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *p_uw = (si32_t)((si32_i64_t)v_mv * (si32_i64_t)i_ma);
    return SI32_SUCCESS;
}

/* AABB overlap check: (ax,ay,aw,ah) vs (bx,by,bw,bh) */
SI32_ATTR_CONST si32_bool_t si32_phy_aabb_overlap_f(const si32_t ax, const si32_t ay, const si32_t aw, const si32_t ah,
                                                    const si32_t bx, const si32_t by, const si32_t bw, const si32_t bh)
{
    if(((si32_i64_t)ax + (si32_i64_t)aw <= (si32_i64_t)bx) || ((si32_i64_t)bx + (si32_i64_t)bw <= (si32_i64_t)ax))
    {
        return SI32_FALSE;
    }

    if(((si32_i64_t)ay + (si32_i64_t)ah <= (si32_i64_t)by) || ((si32_i64_t)by + (si32_i64_t)bh <= (si32_i64_t)ay))
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

/* Circle overlap: (x1,y1,r1) and (x2,y2,r2) */
SI32_ATTR_CONST si32_bool_t si32_phy_circle_overlap_f(const si32_t x1, const si32_t y1, const si32_t r1,
                                                      const si32_t x2, const si32_t y2, const si32_t r2)
{
    si32_i64_t dx = (si32_i64_t)x1 - (si32_i64_t)x2;
    si32_i64_t dy = (si32_i64_t)y1 - (si32_i64_t)y2;
    si32_i64_t sr = (si32_i64_t)r1 + (si32_i64_t)r2;
    return (((dx * dx) + (dy * dy)) <= (sr * sr)) ? SI32_TRUE : SI32_FALSE;
}

/* Point in AABB */
SI32_ATTR_CONST si32_bool_t si32_phy_point_in_aabb_f(const si32_t px, const si32_t py, const si32_t ax, const si32_t ay,
                                                     const si32_t aw, const si32_t ah)
{
    if((px < ax) || ((si32_i64_t)px >= (si32_i64_t)ax + (si32_i64_t)aw))
    {
        return SI32_FALSE;
    }

    if((py < ay) || ((si32_i64_t)py >= (si32_i64_t)ay + (si32_i64_t)ah))
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

/* atan2 approximation in Q16 (result in Q16 radians * 1000) */
si32_error_t si32_phy_angle_approx_q16_f(const si32_t dx, const si32_t dy, si32_t* const result)
{
    /* Use integer atan2 approximation: result in Q16 milliradians */
    si32_i64_t ax = (si32_i64_t)0;
    si32_i64_t ay = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    si32_t sign = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((dx == (si32_t)0) && (dy == (si32_t)0))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    ax = (((si32_i64_t)dx < 0) ? -(si32_i64_t)dx : (si32_i64_t)dx);
    ay = (((si32_i64_t)dy < 0) ? -(si32_i64_t)dy : (si32_i64_t)dy);
    sign = ((dy < (si32_t)0) ^ (dx < (si32_t)0)) ? (si32_t)-1 : (si32_t)1;
    /* Simplified: angle ~= (ay / (ax + ay)) * 90 in tenths of degree * Q16 */
    r = (ay * (si32_i64_t)65536) / (ax + ay); /* Q16 fraction of 90 deg */
    *result = (si32_t)(r * sign);
    return SI32_SUCCESS;
}

/* Gravitational force (Newton): F = G*m1*m2 / r^2, scaled */
si32_error_t si32_phy_gravity_scaled_f(const si32_t m1, const si32_t m2, const si32_t dist_sq, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(dist_sq <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)(((si32_i64_t)m1 * (si32_i64_t)m2) / (si32_i64_t)dist_sq);
    return SI32_SUCCESS;
}

/* Pack flags and state_id: flags in upper bits, state_id in lower log2(max_states) bits */
SI32_ATTR_CONST si32_t si32_phy_state_encode_f(const si32_t flags, const si32_t state_id, const si32_t max_states)
{
    si32_u32_t max_states_u = (si32_u32_t)0U;
    si32_u32_t encoded = (si32_u32_t)0U;

    if(max_states <= (si32_t)0)
    {
        return (si32_t)-1;
    }

    max_states_u = (si32_u32_t)max_states;
    encoded = ((si32_u32_t)flags * max_states_u) + ((si32_u32_t)state_id % max_states_u);

    return (si32_t)encoded;
}

si32_error_t si32_phy_state_decode_f(const si32_t word, const si32_t max_states, si32_t* const flags,
                                     si32_t* const state_id)
{
    si32_u32_t flags_u = (si32_u32_t)0U;
    si32_u32_t max_states_u = (si32_u32_t)0U;
    si32_u32_t state_id_u = (si32_u32_t)0U;
    si32_u32_t word_u = (si32_u32_t)0U;

    if((flags == SI32_NULL_PTR) || (state_id == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(max_states <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    max_states_u = (si32_u32_t)max_states;
    word_u = (si32_u32_t)word;
    state_id_u = word_u % max_states_u;
    flags_u = word_u / max_states_u;

    *state_id = (si32_t)state_id_u;
    *flags = (si32_t)flags_u;
    return SI32_SUCCESS;
}

/* F = mu * N */
si32_error_t si32_phy_friction_force_f(const si32_t normal, const si32_t mu_q16, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)(-phy_mul_q16_i64((si32_i64_t)normal, (si32_i64_t)mu_q16));
    return SI32_SUCCESS;
}

/* F = -(k*x + c*v) */
si32_error_t si32_phy_damped_spring_force_f(const si32_t k, const si32_t x, const si32_t c, const si32_t v,
                                            si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = -(((si32_i64_t)k * (si32_i64_t)x) + ((si32_i64_t)c * (si32_i64_t)v));
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < (si32_i64_t)-2147483648LL)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* a_c = v^2 / r */
si32_error_t si32_phy_centripetal_accel_f(const si32_t v, const si32_t r, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(r <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)(((si32_i64_t)v * (si32_i64_t)v) / (si32_i64_t)r);
    return SI32_SUCCESS;
}

/* Point in circle */
SI32_ATTR_CONST si32_bool_t si32_phy_point_in_circle_f(const si32_t px, const si32_t py, const si32_t cx,
                                                       const si32_t cy, const si32_t r)
{
    si32_i64_t dx = (si32_i64_t)px - (si32_i64_t)cx;
    si32_i64_t dy = (si32_i64_t)py - (si32_i64_t)cy;
    return (((dx * dx) + (dy * dy)) <= ((si32_i64_t)r * (si32_i64_t)r)) ? SI32_TRUE : SI32_FALSE;
}

/* Sign of cross product: which side is point P relative to line AB */
SI32_ATTR_CONST si32_t si32_phy_line_segment_side_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                                    const si32_t px, const si32_t py)
{
    const si32_i64_t dx_ab = (si32_i64_t)bx - (si32_i64_t)ax;
    const si32_i64_t dy_ab = (si32_i64_t)by - (si32_i64_t)ay;
    const si32_i64_t dx_ap = (si32_i64_t)px - (si32_i64_t)ax;
    const si32_i64_t dy_ap = (si32_i64_t)py - (si32_i64_t)ay;
    si32_i64_t cross = (dx_ab * dy_ap) - (dy_ab * dx_ap);
    if(cross > 0)
    {
        return (si32_t)1;
    }

    if(cross < 0)
    {
        return (si32_t)-1;
    }

    return (si32_t)0;
}

/* Symplectic Euler: v_new = v + a*dt, x_new = x + v_new*dt */
si32_error_t si32_phy_symplectic_euler_step_q16_f(const si32_t x, const si32_t v, const si32_t a, const si32_t dt_q16,
                                                  si32_t* const x_out, si32_t* const v_out)
{
    si32_i64_t v_new = (si32_i64_t)0;
    if((x_out == SI32_NULL_PTR) || (v_out == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    v_new = (si32_i64_t)v + phy_mul_q16_i64((si32_i64_t)a, (si32_i64_t)dt_q16);
    *v_out = (si32_t)v_new;
    *x_out = (si32_t)((si32_i64_t)x + phy_mul_q16_i64(v_new, (si32_i64_t)dt_q16));
    return SI32_SUCCESS;
}

/* Distance squared from point P to line AB */
si32_error_t si32_phy_distance_point_line_sq_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                               const si32_t px, const si32_t py, si32_t* const result)
{
    si32_i64_t dx = (si32_i64_t)bx - (si32_i64_t)ax;
    si32_i64_t dy = (si32_i64_t)by - (si32_i64_t)ay;
    si32_i64_t len_sq = (dx * dx) + (dy * dy);
    si32_i64_t cross = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(len_sq == 0)
    {
        return SI32_ERROR_DOMAIN;
    }

    cross = (dx * ((si32_i64_t)py - (si32_i64_t)ay)) - (dy * ((si32_i64_t)px - (si32_i64_t)ax));
    *result = (si32_t)((cross * cross) / len_sq);
    return SI32_SUCCESS;
}

/* PE = m * g * h */
si32_error_t si32_phy_gravitational_pe_f(const si32_t m, const si32_t g, const si32_t h, si32_t* const result)
{
    si32_i64_t mg = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    mg = (si32_i64_t)m * (si32_i64_t)g;
    /* Check mg * h won't overflow int64: |mg| <= INT64_MAX / |h| */
    if((h != (si32_t)0)
       && (((mg > 0) && (mg > (si32_i64_t)9223372036854775807LL / ((h > 0) ? h : -h)))
           || ((mg < 0) && (-mg > (si32_i64_t)9223372036854775807LL / ((h > 0) ? h : -h)))))
    {
        return SI32_ERROR_OVERFLOW;
    }

    r = mg * (si32_i64_t)h;
    if((r > (si32_i64_t)2147483647) || (r < (si32_i64_t)-2147483648LL))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* Drag force: F = 0.5 * coeff * speed^2 (Q16) */
si32_error_t si32_phy_drag_force_scaled_f(const si32_t speed_q16, const si32_t coeff_q16, si32_t* const result)
{
    si32_i64_t v2 = (si32_i64_t)0;
    si32_u64_t speed_mag = (si32_u64_t)0U;
    si32_u64_t v2_u = (si32_u64_t)0U;
    si32_i64_t force = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    speed_mag = (speed_q16 < 0) ? (si32_u64_t)(-((si32_i64_t)speed_q16)) : (si32_u64_t)speed_q16;
    v2_u = (speed_mag * speed_mag) >> 16U;
    if(v2_u > (si32_u64_t)2147483647ULL)
    {
        return SI32_ERROR_OVERFLOW;
    }
    v2 = (si32_i64_t)v2_u;
    force = phy_floor_div_q17_i64((si32_i64_t)coeff_q16 * v2);
    if((force > (si32_i64_t)2147483647) || (force < (si32_i64_t)-2147483648LL))
    {
        return SI32_ERROR_OVERFLOW;
    }
    *result = (si32_t)force;
    return SI32_SUCCESS;
}

/* d = v0^2 / (2*decel) */
si32_error_t si32_phy_braking_distance_f(const si32_t v0, const si32_t decel, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(decel <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)(((si32_i64_t)v0 * (si32_i64_t)v0) / ((si32_i64_t)2 * (si32_i64_t)decel));
    return SI32_SUCCESS;
}

/* t = v0 / decel */
si32_error_t si32_phy_time_to_stop_f(const si32_t v0, const si32_t decel, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(decel <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = v0 / decel;
    return SI32_SUCCESS;
}

/* t_headway_q16 = distance / speed */
si32_error_t si32_phy_headway_time_q16_f(const si32_t distance, const si32_t speed, si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(speed <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result_q16 = (si32_t)(phy_scale_q16_i64((si32_i64_t)distance) / (si32_i64_t)speed);
    return SI32_SUCCESS;
}

/* slip = (wheel_speed - vehicle_speed) / vehicle_speed in Q16 */
si32_error_t si32_phy_wheel_slip_ratio_q16_f(const si32_t vehicle_speed, const si32_t wheel_speed,
                                             si32_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(vehicle_speed == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result_q16 =
        (si32_t)(phy_scale_q16_i64((si32_i64_t)wheel_speed - (si32_i64_t)vehicle_speed) / (si32_i64_t)vehicle_speed);
    return SI32_SUCCESS;
}

/* Thermal RC model: T_new = T + dt*(P*Rth + (Tamb-T)) / (Rth*Cth) all in Q16 */
si32_error_t si32_phy_thermal_rc_step_q16_f(const si32_t temp_q16, const si32_t ambient_q16, const si32_t power_q16,
                                            const si32_t rth_q16, const si32_t cth_q16, const si32_t dt_q16,
                                            si32_t* const result_q16)
{
    si32_i64_t dT = (si32_i64_t)0;
    si32_i64_t thermal_den = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((rth_q16 <= (si32_t)0) || (cth_q16 <= (si32_t)0))
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    /* dT = (power * Rth + (ambient - temp)) / (Rth * Cth / 65536) * dt */
    thermal_den = phy_mul_q16_i64((si32_i64_t)rth_q16, (si32_i64_t)cth_q16);

    dT = phy_mul_q16_i64((si32_i64_t)power_q16, (si32_i64_t)rth_q16) + ((si32_i64_t)ambient_q16 - (si32_i64_t)temp_q16);
    dT = phy_mul_q16_i64(dT, (si32_i64_t)dt_q16) * (si32_i64_t)65536 / thermal_den;
    *result_q16 = (si32_t)((si32_i64_t)temp_q16 + dT);
    return SI32_SUCCESS;
}

/* F = pressure * area */
si32_error_t si32_phy_pressure_force_f(const si32_t area, const si32_t pressure, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)area * (si32_i64_t)pressure;
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < (si32_i64_t)-2147483648LL)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* Torque = force * arm */
si32_error_t si32_phy_torque_from_force_f(const si32_t force, const si32_t arm, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = (si32_i64_t)force * (si32_i64_t)arm;
    if(r > (si32_i64_t)2147483647)
    {
        return SI32_ERROR_OVERFLOW;
    }

    if(r < (si32_i64_t)-2147483648LL)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* P = torque * omega_q16 / 65536 */
si32_error_t si32_phy_power_from_torque_speed_f(const si32_t torque, const si32_t omega_q16, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)phy_mul_q16_i64((si32_i64_t)torque, (si32_i64_t)omega_q16);
    return SI32_SUCCESS;
}

/* Is brake margin OK? stopping_distance <= available_distance */
SI32_ATTR_CONST si32_bool_t si32_phy_brake_margin_ok_f(const si32_t stopping_distance, const si32_t available_distance)
{
    return (stopping_distance <= available_distance) ? SI32_TRUE : SI32_FALSE;
}

/* RC charge time: t = -ln(1-fraction) * RC; approximate as fraction * RC (simplified) */
si32_error_t si32_phy_rc_charge_time_f(const si32_t fraction_q16, si32_t* const result_mtau)
{
    si32_i64_t f = (si32_i64_t)0;
    if(result_mtau == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((fraction_q16 <= (si32_t)0) || (fraction_q16 >= (si32_t)65536))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    /* -ln(1-f) approximated by f + f^2/2 + f^3/3 for small f; use table-free estimate */
    f = (si32_i64_t)fraction_q16;
    /* result in milli-tau: fraction_q16 / 65536 * 1000 (linear approximation) */
    *result_mtau = (si32_t)phy_floor_div_q16_i64(f * (si32_i64_t)1000);
    return SI32_SUCCESS;
}

/* Integrate gyroscope rate with drift compensation */
si32_error_t si32_phy_gyro_drift_integrate_f(const si32_t angle_deg100, const si32_t rate_deg100,
                                             const si32_t drift_q16, const si32_t dt_ms, si32_t* const result)
{
    si32_i64_t delta = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    delta = ((si32_i64_t)rate_deg100 * (si32_i64_t)dt_ms) / (si32_i64_t)1000;
    delta -= phy_mul_q16_i64((si32_i64_t)drift_q16, (si32_i64_t)dt_ms) / (si32_i64_t)1000;
    {
        si32_i64_t angle = (si32_i64_t)angle_deg100 + delta;
        /* Wrap to [-18000, +18000) representing +/-180.00deg */
        angle = ((angle + (si32_i64_t)18000) % (si32_i64_t)36000) - (si32_i64_t)18000;
        if(angle < (si32_i64_t)(-18000))
        {
            angle += (si32_i64_t)36000;
        }
        *result = (si32_t)angle;
    }
    return SI32_SUCCESS;
}

/* Air mass flow: F = k * sqrt(delta_p) -- approximate with linear: F ~= k * delta_p >> 16 */
si32_error_t si32_phy_air_mass_flow_f(const si32_t delta_p_pa, const si32_t k_q16, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(delta_p_pa < (si32_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)phy_mul_q16_i64((si32_i64_t)k_q16, (si32_i64_t)delta_p_pa);
    return SI32_SUCCESS;
}

/* Slip angle ~= atan(vy/vx) ~= vy/vx in Q16 for small angles */
si32_error_t si32_phy_slip_angle_approx_f(const si32_t vy_mmps, const si32_t vx_mmps, si32_t* const result)
{
    const si32_i64_t vy_q16 = (si32_i64_t)vy_mmps * (si32_i64_t)65536;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(vx_mmps == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)(vy_q16 / (si32_i64_t)vx_mmps);
    return SI32_SUCCESS;
}

/* Load transfer: dW = mass * ay * hcg / track */
si32_error_t si32_phy_load_transfer_q16_f(const si32_t mass_g, const si32_t ay_mg, const si32_t hcg_mm,
                                          const si32_t track_mm, si32_t* const result_mg)
{
    if(result_mg == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(track_mm <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result_mg = (si32_t)(((si32_i64_t)mass_g * (si32_i64_t)ay_mg) / (si32_i64_t)1000 * (si32_i64_t)hcg_mm
                          / (si32_i64_t)track_mm);
    return SI32_SUCCESS;
}
