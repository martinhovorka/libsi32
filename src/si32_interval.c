// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_interval.c
 * @brief Implementation of si32_interval.h -- closed-interval arithmetic (si32_ivl_* API).
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_interval.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t) - 2147483647) - (si32_i64_t)1)

/* ------------------------------------------------------------------------- * Construction and normalization *
 * ---------------------------------------------------------------------- */

/** @endcond */


si32_error_t si32_ivl_make_f(const si32_t minimum, const si32_t maximum, si32_interval_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(minimum > maximum)
    {
        return SI32_ERROR_DOMAIN;
    }

    result->minimum = minimum;
    result->maximum = maximum;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_normalize_f(const si32_interval_t interval, si32_interval_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(interval.minimum <= interval.maximum)
    {
        result->minimum = interval.minimum;
        result->maximum = interval.maximum;
    }

    else
    {
        result->minimum = interval.maximum;
        result->maximum = interval.minimum;
    }

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Predicates *
 * ---------------------------------------------------------------------- */

SI32_ATTR_CONST si32_bool_t si32_ivl_contains_f(const si32_interval_t interval, const si32_t value)
{
    return ((value >= interval.minimum) && (value <= interval.maximum)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_ivl_overlaps_f(const si32_interval_t left, const si32_interval_t right)
{
    return ((left.maximum >= right.minimum) && (right.maximum >= left.minimum)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_ivl_equal_f(const si32_interval_t a, const si32_interval_t b)
{
    /* Normalize both intervals before comparison so that inverted-bound
     * representations of the same interval compare as equal. */
    si32_t a_lo = (a.minimum <= a.maximum) ? a.minimum : a.maximum;
    si32_t a_hi = (a.minimum <= a.maximum) ? a.maximum : a.minimum;
    si32_t b_lo = (b.minimum <= b.maximum) ? b.minimum : b.maximum;
    si32_t b_hi = (b.minimum <= b.maximum) ? b.maximum : b.minimum;
    return ((a_lo == b_lo) && (a_hi == b_hi)) ? SI32_TRUE : SI32_FALSE;
}

/* ------------------------------------------------------------------------- * Measurements *
 * ---------------------------------------------------------------------- */

si32_error_t si32_ivl_width_f(const si32_interval_t interval, si32_t* const result)
{
    si32_i64_t w = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    w = (si32_i64_t)interval.maximum - (si32_i64_t)interval.minimum;

    if(w > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)w;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_midpoint_f(const si32_interval_t interval, si32_t* const result)
{
    si32_i64_t mid = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    mid = ((si32_i64_t)interval.minimum + (si32_i64_t)interval.maximum) / 2;
    *result = (si32_t)mid;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_dist_to_edge_f(const si32_t value, const si32_interval_t ivl, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value < ivl.minimum)
    {
        *result = ivl.minimum - value;
    }

    else if(value > ivl.maximum)
    {
        *result = value - ivl.maximum;
    }

    else
    {
        /* Interior point: distance to boundary is zero. */
        *result = (si32_t)0;
    }

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Set operations *
 * ---------------------------------------------------------------------- */

si32_error_t si32_ivl_intersect_f(const si32_interval_t left, const si32_interval_t right,
                                  si32_interval_t* const result)
{
    si32_t lo = (si32_t)0;
    si32_t hi = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    lo = (left.minimum >= right.minimum) ? left.minimum : right.minimum;
    hi = (left.maximum <= right.maximum) ? left.maximum : right.maximum;

    if(lo > hi)
    {
        return SI32_ERROR_DOMAIN;
    }

    result->minimum = lo;
    result->maximum = hi;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_hull_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    result->minimum = (left.minimum < right.minimum) ? left.minimum : right.minimum;
    result->maximum = (left.maximum > right.maximum) ? left.maximum : right.maximum;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Transformations *
 * ---------------------------------------------------------------------- */

si32_error_t si32_ivl_expand_f(const si32_interval_t interval, const si32_t amount, si32_interval_t* const result)
{
    si32_i64_t new_min = (si32_i64_t)0;
    si32_i64_t new_max = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    new_min = (si32_i64_t)interval.minimum - (si32_i64_t)amount;
    new_max = (si32_i64_t)interval.maximum + (si32_i64_t)amount;

    if((new_min < SI32_I64_BOUND_MIN) || (new_max > SI32_I64_BOUND_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->minimum = (si32_t)new_min;
    result->maximum = (si32_t)new_max;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_clamp_f(const si32_t value, const si32_interval_t interval, si32_t* const result)
{
    si32_t actual_lo = (interval.minimum <= interval.maximum) ? interval.minimum : interval.maximum;
    si32_t actual_hi = (interval.minimum <= interval.maximum) ? interval.maximum : interval.minimum;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(value < actual_lo)
    {
        *result = actual_lo;
    }

    else if(value > actual_hi)
    {
        *result = actual_hi;
    }

    else
    {
        *result = value;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_ivl_shift_f(const si32_interval_t ivl, const si32_t offset, si32_interval_t* const result)
{
    si32_i64_t new_min = (si32_i64_t)0;
    si32_i64_t new_max = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    new_min = (si32_i64_t)ivl.minimum + (si32_i64_t)offset;
    new_max = (si32_i64_t)ivl.maximum + (si32_i64_t)offset;

    if((new_min < SI32_I64_BOUND_MIN) || (new_max > SI32_I64_BOUND_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->minimum = (si32_t)new_min;
    result->maximum = (si32_t)new_max;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_scale_q16_f(const si32_interval_t ivl, const si32_t scale_q16, si32_interval_t* const result)
{
    si32_i64_t new_min = (si32_i64_t)0;
    si32_i64_t new_max = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    new_min = (si32_i64_t)ivl.minimum * (si32_i64_t)scale_q16 / (si32_i64_t)65536;
    new_max = (si32_i64_t)ivl.maximum * (si32_i64_t)scale_q16 / (si32_i64_t)65536;

    /* Normalize if scale negative */
    if(new_min > new_max)
    {
        si32_i64_t tmp = new_min;
        new_min = new_max;
        new_max = tmp;
    }

    if((new_min < SI32_I64_BOUND_MIN) || (new_max > SI32_I64_BOUND_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->minimum = (si32_t)new_min;
    result->maximum = (si32_t)new_max;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Interval arithmetic (Minkowski
 * operations) * ---------------------------------------------------------------------- */

si32_error_t si32_ivl_add_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result)
{
    si32_i64_t new_min = (si32_i64_t)0;
    si32_i64_t new_max = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    new_min = (si32_i64_t)left.minimum + (si32_i64_t)right.minimum;
    new_max = (si32_i64_t)left.maximum + (si32_i64_t)right.maximum;

    if((new_min < SI32_I64_BOUND_MIN) || (new_max > SI32_I64_BOUND_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->minimum = (si32_t)new_min;
    result->maximum = (si32_t)new_max;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_sub_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result)
{
    si32_i64_t new_min = (si32_i64_t)0;
    si32_i64_t new_max = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    new_min = (si32_i64_t)left.minimum - (si32_i64_t)right.maximum;
    new_max = (si32_i64_t)left.maximum - (si32_i64_t)right.minimum;

    if((new_min < SI32_I64_BOUND_MIN) || (new_max > SI32_I64_BOUND_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->minimum = (si32_t)new_min;
    result->maximum = (si32_t)new_max;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_mul_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result)
{
    si32_i64_t candidates[4] = {0};
    si32_i64_t mn = (si32_i64_t)0;
    si32_i64_t mx = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    candidates[0] = (si32_i64_t)left.minimum * (si32_i64_t)right.minimum;
    candidates[1] = (si32_i64_t)left.minimum * (si32_i64_t)right.maximum;
    candidates[2] = (si32_i64_t)left.maximum * (si32_i64_t)right.minimum;
    candidates[3] = (si32_i64_t)left.maximum * (si32_i64_t)right.maximum;

    mn = candidates[0];
    mx = candidates[0];

    for(i = (si32_t)1; i < (si32_t)4; i++)
    {
        if(candidates[i] < mn)
        {
            mn = candidates[i];
        }

        if(candidates[i] > mx)
        {
            mx = candidates[i];
        }
    }

    if((mn < SI32_I64_BOUND_MIN) || (mx > SI32_I64_BOUND_MAX))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->minimum = (si32_t)mn;
    result->maximum = (si32_t)mx;
    return SI32_SUCCESS;
}

si32_error_t si32_ivl_div_f(const si32_interval_t left, const si32_interval_t right, si32_interval_t* const result)
{
    si32_i64_t candidates[4] = {0};
    si32_i64_t mn = (si32_i64_t)0;
    si32_i64_t mx = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Error if right contains 0 */
    if((right.minimum <= (si32_t)0) && (right.maximum >= (si32_t)0))
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    candidates[0] = (si32_i64_t)left.minimum / (si32_i64_t)right.minimum;
    candidates[1] = (si32_i64_t)left.minimum / (si32_i64_t)right.maximum;
    candidates[2] = (si32_i64_t)left.maximum / (si32_i64_t)right.minimum;
    candidates[3] = (si32_i64_t)left.maximum / (si32_i64_t)right.maximum;

    mn = candidates[0];
    mx = candidates[0];

    for(i = (si32_t)1; i < (si32_t)4; i++)
    {
        if(candidates[i] < mn)
        {
            mn = candidates[i];
        }

        if(candidates[i] > mx)
        {
            mx = candidates[i];
        }
    }

    if(mx > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->minimum = (si32_t)mn;
    result->maximum = (si32_t)mx;
    return SI32_SUCCESS;
}
