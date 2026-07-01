// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_nav.c
 * @brief Navigation and dead reckoning primitives.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_nav.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define NAV_ISQRT_START_BIT ((si32_i64_t)1073741824)

/** @brief Floor division by power-of-two using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t nav_floor_div_pow2_i64(const si32_i64_t value, const si32_u32_t shift)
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

/* Integer sin/cos in Q16 for angle in 0.01deg (full circle = 36000) */

/** @endcond */


si32_error_t si32_nav_sin_q16_f(const si32_t angle_deg100, si32_t* const result)
{
    si32_t a = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Normalize to [0, 36000) */
    a = angle_deg100 % (si32_t)36000;
    if(a < (si32_t)0)
    {
        a += (si32_t)36000;
    }

    /* Reduce to [0, 9000] first quadrant */
    {
        si32_t sign = 1;
        si32_t x = (si32_t)0;
        if(a > (si32_t)18000)
        {
            sign = -1;
            a = a - (si32_t)18000;
        }

        if(a > (si32_t)9000)
        {
            x = (si32_t)18000 - a;
        }

        else
        {
            x = a;
        }

        /* Piecewise linear: sin(x) ~= x * PI/9000 using Q16 scaling */
        /* At x=9000 (90deg), sin=1.0=65536. So factor = 65536/9000 ~= 7.28 */
        /* Use Q16: 65536 * x / 9000 but clip */
        {
            si32_i64_t s = ((si32_i64_t)x * (si32_i64_t)65536) / (si32_i64_t)9000;
            /* Parabolic correction: sin ~= linear + C*x*(9000-x), exact at 0deg and 90deg */
            /* C ~= 44/65536 minimises midrange error. Correction is 0 at endpoints. */
            s = s + ((((si32_i64_t)44 * (si32_i64_t)x) * ((si32_i64_t)9000 - (si32_i64_t)x)) / (si32_i64_t)65536);
            *result = (sign * (si32_t)s);
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_nav_cos_q16_f(const si32_t angle_deg100, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    return si32_nav_sin_q16_f(angle_deg100 + (si32_t)9000, result);
}

si32_error_t si32_nav_bearing_approx_f(const si32_t dlat, const si32_t dlon, si32_t* const result)
{
    si32_t bearing = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((dlat == (si32_t)0) && (dlon == (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    /* Integer atan2 approximation: bearing in 0.01deg */
    if(dlat == (si32_t)0)
    {
        *result = (dlon > 0) ? (si32_t)9000 : (si32_t)27000;
        return SI32_SUCCESS;
    }

    if(dlon == (si32_t)0)
    {
        *result = (dlat > 0) ? (si32_t)0 : (si32_t)18000;
        return SI32_SUCCESS;
    }
    {
        si32_i64_t ax = (dlon < 0) ? -(si32_i64_t)dlon : (si32_i64_t)dlon;
        si32_i64_t ay = (dlat < 0) ? -(si32_i64_t)dlat : (si32_i64_t)dlat;
        /* atan2(y,x) in degrees*100: atan(y/x)*9000/90 */
        si32_i64_t angle = (si32_i64_t)0;
        if(ax >= ay)
        {
            angle = ((si32_i64_t)4500 * ay) / ax; /* ~= atan(ay/ax) mapped to [0..4500] */
        }

        else
        {
            angle = (si32_i64_t)9000 - (((si32_i64_t)4500 * ax) / ay);
        }

        /* Map to compass bearing (0=N, 9000=E, 18000=S, 27000=W) */
        /* angle is measured from East axis toward North in [0..9000] */
        if((dlat > 0) && (dlon >= 0))
        {
            bearing = (si32_t)(9000 - angle);
        } /* NE */
        else if((dlat <= 0) && (dlon > 0))
        {
            bearing = (si32_t)(9000 + angle);
        } /* SE */
        else if(dlat < 0)
        {
            bearing = (si32_t)(27000 - angle);
        } /* SW */
        else
        {
            bearing = (si32_t)(27000 + angle);
        } /* NW */
    }

    bearing = bearing % (si32_t)36000;

    *result = bearing;
    return SI32_SUCCESS;
}

si32_error_t si32_nav_dead_reckon_step_f(const si32_t x, const si32_t y, const si32_t speed,
                                         const si32_t heading_deg100, const si32_t dt, si32_t* const next_x,
                                         si32_t* const next_y)
{
    si32_t sin_h = (si32_t)0;
    si32_t cos_h = (si32_t)0;
    if((next_x == SI32_NULL_PTR) || (next_y == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_nav_sin_q16_f(heading_deg100, &sin_h);
    (void)si32_nav_cos_q16_f(heading_deg100, &cos_h);
    {
        si32_i64_t dx = nav_floor_div_pow2_i64(((si32_i64_t)speed * sin_h * dt), 16U);
        si32_i64_t dy = nav_floor_div_pow2_i64(((si32_i64_t)speed * cos_h * dt), 16U);
        *next_x = (si32_t)((si32_i64_t)x + dx);
        *next_y = (si32_t)((si32_i64_t)y + dy);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_nav_flat_earth_dist_f(const si32_t dlat_mas, const si32_t dlon_mas, const si32_t cos_lat_q16,
                                        si32_t* const result_mm)
{
    if(result_mm == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        /* 1 mas ~= 1852000/3600000 = 0.514 mm */
        si32_i64_t dlat_mm = ((si32_i64_t)dlat_mas * (si32_i64_t)514) / (si32_i64_t)1000;
        si32_i64_t dlon_mm =
            ((si32_i64_t)dlon_mas * (si32_i64_t)cos_lat_q16 / (si32_i64_t)65536 * (si32_i64_t)514) / (si32_i64_t)1000;
        si32_i64_t dist_sq = (dlat_mm * dlat_mm) + (dlon_mm * dlon_mm);
        /* Integer sqrt */
        si32_i64_t r = 0;
        si32_i64_t bit = (si32_i64_t)0;
        for(bit = NAV_ISQRT_START_BIT; bit > 0; bit >>= 1)
        {
            if((r + bit) * (r + bit) <= dist_sq)
            {
                r += bit;
            }
        }

        *result_mm = (si32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_nav_ned_to_body_2d_f(const si32_t north, const si32_t east, const si32_t yaw_deg100,
                                       si32_t* const body_x, si32_t* const body_y)
{
    si32_t sin_y = (si32_t)0;
    si32_t cos_y = (si32_t)0;
    if((body_x == SI32_NULL_PTR) || (body_y == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)si32_nav_sin_q16_f(yaw_deg100, &sin_y);
    (void)si32_nav_cos_q16_f(yaw_deg100, &cos_y);
    *body_x = (si32_t)nav_floor_div_pow2_i64((((si32_i64_t)north * cos_y) + ((si32_i64_t)east * sin_y)), 16U);
    *body_y = (si32_t)nav_floor_div_pow2_i64((((-((si32_i64_t)north) * sin_y) + ((si32_i64_t)east * cos_y))), 16U);
    return SI32_SUCCESS;
}

si32_error_t si32_nav_position_error_f(const si32_t est_x, const si32_t est_y, const si32_t ref_x, const si32_t ref_y,
                                       si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_i64_t dx = (si32_i64_t)est_x - (si32_i64_t)ref_x;
        si32_i64_t dy = (si32_i64_t)est_y - (si32_i64_t)ref_y;
        si32_i64_t dist_sq = (dx * dx) + (dy * dy);
        si32_i64_t r = 0;
        si32_i64_t bit = (si32_i64_t)0;
        for(bit = NAV_ISQRT_START_BIT; bit > 0; bit >>= 1)
        {
            if((r + bit) * (r + bit) <= dist_sq)
            {
                r += bit;
            }
        }

        *result = (si32_t)r;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_nav_course_deviation_f(const si32_t actual_deg100, const si32_t desired_deg100, si32_t* const result)
{
    si32_t d = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = actual_deg100 - desired_deg100;
    d = d % (si32_t)36000;
    if(d > (si32_t)18000)
    {
        d -= (si32_t)36000;
    }

    if(d <= -(si32_t)18000)
    {
        d += (si32_t)36000;
    }

    *result = d;
    return SI32_SUCCESS;
}

si32_error_t si32_nav_cross_track_error_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                          const si32_t px, const si32_t py, si32_t* const result)
{
    si32_i64_t cross = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }
    {
        si32_i64_t abx = (si32_i64_t)bx - ax;
        si32_i64_t aby = (si32_i64_t)by - ay;
        si32_i64_t len_sq = (abx * abx) + (aby * aby);
        if(len_sq == 0)
        {
            return SI32_ERROR_DOMAIN;
        }

        cross = (abx * ((si32_i64_t)py - ay)) - (aby * ((si32_i64_t)px - ax));
        /* Normalize by length (integer sqrt) */
        {
            si32_i64_t len = 0;
            si32_i64_t bit = (si32_i64_t)0;
            for(bit = NAV_ISQRT_START_BIT; bit > 0; bit >>= 1)
            {
                if((len + bit) * (len + bit) <= len_sq)
                {
                    len += bit;
                }
            }

            *result = (si32_t)(cross / len);
        }
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_nav_geofence_circle_f(const si32_t px, const si32_t py, const si32_t cx,
                                                       const si32_t cy, const si32_t radius)
{
    si32_i64_t dx = (si32_i64_t)px - cx;
    si32_i64_t dy = (si32_i64_t)py - cy;
    si32_i64_t r2 = (si32_i64_t)radius * radius;
    si32_i64_t d2 = (dx * dx) + (dy * dy);
    return (d2 <= r2) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_nav_geofence_rect_f(const si32_t px, const si32_t py, const si32_t x_min,
                                                     const si32_t x_max, const si32_t y_min, const si32_t y_max)
{
    si32_t xlo = (x_min < x_max) ? x_min : x_max;
    si32_t xhi = (x_min < x_max) ? x_max : x_min;
    si32_t ylo = (y_min < y_max) ? y_min : y_max;
    si32_t yhi = (y_min < y_max) ? y_max : y_min;
    si32_u32_t c0 = (px >= xlo) ? 1U : 0U;
    si32_u32_t c1 = (px <= xhi) ? 1U : 0U;
    si32_u32_t c2 = (py >= ylo) ? 1U : 0U;
    si32_u32_t c3 = (py <= yhi) ? 1U : 0U;
    si32_u32_t inside = c0 & c1 & c2 & c3;
    return (inside != 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_nav_wp_reached_f(const si32_t px, const si32_t py, const si32_t wx, const si32_t wy,
                                                  const si32_t proximity_radius)
{
    return si32_nav_geofence_circle_f(px, py, wx, wy, proximity_radius);
}

si32_error_t si32_nav_heading_rate_f(const si32_t prev_deg100, const si32_t curr_deg100, const si32_t dt_ticks,
                                     si32_t* const result)
{
    si32_t d = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(dt_ticks <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    d = curr_deg100 - prev_deg100;
    d = d % (si32_t)36000;
    if(d > (si32_t)18000)
    {
        d -= (si32_t)36000;
    }

    if(d <= -(si32_t)18000)
    {
        d += (si32_t)36000;
    }

    *result = d / dt_ticks;
    return SI32_SUCCESS;
}

si32_error_t si32_nav_trip_distance_step_f(const si32_t trip_mm, const si32_t speed_mmps, const si32_t dt_ms,
                                           si32_t* const result)
{
    si32_i64_t dist = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((speed_mmps < (si32_t)0) || (dt_ms < (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    dist = (si32_i64_t)trip_mm + (((si32_i64_t)speed_mmps * dt_ms) / (si32_i64_t)1000);
    if(dist > (si32_i64_t)2147483647)
    {
        dist = (si32_i64_t)2147483647;
    }

    *result = (si32_t)dist;
    return SI32_SUCCESS;
}

si32_error_t si32_nav_doppler_speed_f(const si32_t x0, const si32_t y0, const si32_t x1, const si32_t y1,
                                      const si32_t dt_ms, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(dt_ms <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }
    {
        si32_i64_t dx = (si32_i64_t)x1 - x0;
        si32_i64_t dy = (si32_i64_t)y1 - y0;
        si32_i64_t dist_sq = (dx * dx) + (dy * dy);
        si32_i64_t r = 0;
        si32_i64_t bit = (si32_i64_t)0;
        for(bit = NAV_ISQRT_START_BIT; bit > 0; bit >>= 1)
        {
            if((r + bit) * (r + bit) <= dist_sq)
            {
                r += bit;
            }
        }

        *result = (si32_t)((r * (si32_i64_t)1000) / (si32_i64_t)dt_ms);
    }

    return SI32_SUCCESS;
}
