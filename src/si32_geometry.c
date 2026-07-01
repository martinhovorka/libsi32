// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_geometry.c
 * @brief 2D geometry: intersections, polygon area, winding, clipping.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_geometry.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_t si32_geo_nonzero_guard_i32(const si32_t value)
{
    const si32_u32_t u_value = (si32_u32_t)value;
    const si32_u32_t nz = (u_value | ((si32_u32_t)0U - u_value)) >> 31U;
    const si32_u32_t guarded = u_value | (nz ^ 1U);

    return (si32_t)guarded;
}

/* Signed cross product of vectors (b-a) and (c-a) */
SI32_ATTR_CONST static si32_i64_t cross2d(si32_vec2_t a, si32_vec2_t b, si32_vec2_t c)
{
    return ((si32_i64_t)(b.x - a.x) * (si32_i64_t)(c.y - a.y)) - ((si32_i64_t)(b.y - a.y) * (si32_i64_t)(c.x - a.x));
}

/** @endcond */


si32_error_t si32_geo_segment_intersect_f(const si32_vec2_t a0, const si32_vec2_t a1, const si32_vec2_t b0,
                                          const si32_vec2_t b1, si32_bool_t* const result)
{
    si32_i64_t d1 = (si32_i64_t)0;
    si32_i64_t d2 = (si32_i64_t)0;
    si32_i64_t d3 = (si32_i64_t)0;
    si32_i64_t d4 = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d1 = cross2d(b0, b1, a0);
    d2 = cross2d(b0, b1, a1);
    d3 = cross2d(a0, a1, b0);
    d4 = cross2d(a0, a1, b1);
    if(((((d1 > 0) && (d2 < 0)) || ((d1 < 0) && (d2 > 0))) && (((d3 > 0) && (d4 < 0)) || ((d3 < 0) && (d4 > 0)))))
    {
        *result = SI32_TRUE;
        return SI32_SUCCESS;
    }

    *result = SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_geo_segment_intersection_point_q16_f(const si32_vec2_t a0, const si32_vec2_t a1, const si32_vec2_t b0,
                                                       const si32_vec2_t b1, si32_vec2_t* const result_q16)
{
    si32_i64_t denom = (si32_i64_t)0;
    si32_i64_t t_num = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    denom = ((si32_i64_t)(a1.x - a0.x) * (si32_i64_t)(b1.y - b0.y))
            - ((si32_i64_t)(a1.y - a0.y) * (si32_i64_t)(b1.x - b0.x));
    if(denom == (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    t_num = ((si32_i64_t)(b0.x - a0.x) * (si32_i64_t)(b1.y - b0.y))
            - ((si32_i64_t)(b0.y - a0.y) * (si32_i64_t)(b1.x - b0.x));
    result_q16->x = (si32_t)(((si32_i64_t)a0.x * (si32_i64_t)65536)
                             + ((si32_i64_t)(a1.x - a0.x) * t_num * (si32_i64_t)65536 / denom));
    result_q16->y = (si32_t)(((si32_i64_t)a0.y * (si32_i64_t)65536)
                             + ((si32_i64_t)(a1.y - a0.y) * t_num * (si32_i64_t)65536 / denom));
    return SI32_SUCCESS;
}

si32_error_t si32_geo_point_in_polygon_f(const si32_vec2_t* const vertices, const si32_t count, const si32_vec2_t point,
                                         si32_bool_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_t cross = (si32_t)0;
    if((vertices == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)3)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    cross = (si32_t)0;
    j = count - (si32_t)1;
    for(i = (si32_t)0; i < count; i++)
    {
        if(((vertices[i].y > point.y) != (vertices[j].y > point.y))
           && (point.x < ((vertices[j].x - vertices[i].x) * (point.y - vertices[i].y) / (vertices[j].y - vertices[i].y))
                             + vertices[i].x))
        {
            cross++;
        }

        j = i;
    }

    *result = ((cross & (si32_t)1) != (si32_t)0) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_geo_polygon_area2_f(const si32_vec2_t* const vertices, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_i64_t area = (si32_i64_t)0;
    const si32_i64_t min_i32 = (si32_i64_t)-2147483647 - (si32_i64_t)1;
    if((vertices == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)3)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    area = (si32_i64_t)0;
    j = count - (si32_t)1;
    for(i = (si32_t)0; i < count; i++)
    {
        area += (si32_i64_t)vertices[j].x * (si32_i64_t)vertices[i].y;
        area -= (si32_i64_t)vertices[i].x * (si32_i64_t)vertices[j].y;
        j = i;
    }

    if((area > (si32_i64_t)2147483647) || (area < min_i32))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)area; /* signed 2*area */
    return SI32_SUCCESS;
}

si32_error_t si32_geo_rect_intersect_f(const si32_t ax, const si32_t ay, const si32_t aw, const si32_t ah,
                                       const si32_t bx, const si32_t by, const si32_t bw, const si32_t bh,
                                       si32_t* const rx, si32_t* const ry, si32_t* const rw, si32_t* const rh)
{
    si32_t x0 = (si32_t)0;
    si32_t y0 = (si32_t)0;
    si32_t x1 = (si32_t)0;
    si32_t y1 = (si32_t)0;
    if((rx == SI32_NULL_PTR) || (ry == SI32_NULL_PTR) || (rw == SI32_NULL_PTR) || (rh == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    x0 = (ax > bx) ? ax : bx;
    y0 = (ay > by) ? ay : by;
    x1 = (((ax + aw) < (bx + bw)) ? (ax + aw) : (bx + bw));
    y1 = (((ay + ah) < (by + bh)) ? (ay + ah) : (by + bh));
    *rx = x0;
    *ry = y0;
    *rw = (x1 > x0) ? (x1 - x0) : (si32_t)0;
    *rh = (y1 > y0) ? (y1 - y0) : (si32_t)0;
    return SI32_SUCCESS;
}

si32_error_t si32_geo_aabb_union_f(const si32_t ax, const si32_t ay, const si32_t aw, const si32_t ah, const si32_t bx,
                                   const si32_t by, const si32_t bw, const si32_t bh, si32_t* const rx,
                                   si32_t* const ry, si32_t* const rw, si32_t* const rh)
{
    si32_t x0 = (si32_t)0;
    si32_t y0 = (si32_t)0;
    si32_t x1 = (si32_t)0;
    si32_t y1 = (si32_t)0;
    if((rx == SI32_NULL_PTR) || (ry == SI32_NULL_PTR) || (rw == SI32_NULL_PTR) || (rh == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    x0 = (ax < bx) ? ax : bx;
    y0 = (ay < by) ? ay : by;
    x1 = (((ax + aw) > (bx + bw)) ? (ax + aw) : (bx + bw));
    y1 = (((ay + ah) > (by + bh)) ? (ay + ah) : (by + bh));
    *rx = x0;
    *ry = y0;
    *rw = x1 - x0;
    *rh = y1 - y0;
    return SI32_SUCCESS;
}

si32_error_t si32_geo_project_point_segment_q16_f(const si32_vec2_t point, const si32_vec2_t seg0,
                                                  const si32_vec2_t seg1, si32_vec2_t* const result_q16)
{
    si32_i64_t dx = (si32_i64_t)0;
    si32_i64_t dy = (si32_i64_t)0;
    si32_i64_t len2 = (si32_i64_t)0;
    si32_i64_t dot = (si32_i64_t)0;
    si32_i64_t t = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    dx = (si32_i64_t)(seg1.x - seg0.x);
    dy = (si32_i64_t)(seg1.y - seg0.y);
    len2 = ((dx * dx) + (dy * dy));
    if(len2 == (si32_i64_t)0)
    {
        result_q16->x = (si32_t)((si32_i64_t)seg0.x * (si32_i64_t)65536);
        result_q16->y = (si32_t)((si32_i64_t)seg0.y * (si32_i64_t)65536);
        return SI32_SUCCESS;
    }

    dot = (((si32_i64_t)(point.x - seg0.x) * dx) + ((si32_i64_t)(point.y - seg0.y) * dy));
    t = dot * (si32_i64_t)65536 / len2;
    if(t < (si32_i64_t)0)
    {
        t = (si32_i64_t)0;
    }

    if(t > (si32_i64_t)65536)
    {
        t = (si32_i64_t)65536;
    }

    result_q16->x = (si32_t)(((si32_i64_t)seg0.x * (si32_i64_t)65536) + (dx * t));
    result_q16->y = (si32_t)(((si32_i64_t)seg0.y * (si32_i64_t)65536) + (dy * t));
    return SI32_SUCCESS;
}

si32_error_t si32_geo_distance_point_segment_sq_f(const si32_vec2_t point, const si32_vec2_t seg0,
                                                  const si32_vec2_t seg1, si32_t* const result)
{
    si32_i64_t dx = (si32_i64_t)0;
    si32_i64_t dy = (si32_i64_t)0;
    si32_i64_t len2 = (si32_i64_t)0;
    si32_i64_t dot = (si32_i64_t)0;
    si32_t t_q16 = (si32_t)0;
    si32_i64_t px = (si32_i64_t)0;
    si32_i64_t py = (si32_i64_t)0;
    si32_i64_t ex = (si32_i64_t)0;
    si32_i64_t ey = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    dx = (si32_i64_t)(seg1.x - seg0.x);
    dy = (si32_i64_t)(seg1.y - seg0.y);
    len2 = ((dx * dx) + (dy * dy));
    if(len2 == (si32_i64_t)0)
    {
        ex = (si32_i64_t)(point.x - seg0.x);
        ey = (si32_i64_t)(point.y - seg0.y);
        *result = (si32_t)((ex * ex) + (ey * ey));
        return SI32_SUCCESS;
    }

    dot = (((si32_i64_t)(point.x - seg0.x) * dx) + ((si32_i64_t)(point.y - seg0.y) * dy));
    t_q16 = (si32_t)(dot * (si32_i64_t)65536 / len2);
    if(t_q16 < (si32_t)0)
    {
        t_q16 = (si32_t)0;
    }

    if(t_q16 > (si32_t)65536)
    {
        t_q16 = (si32_t)65536;
    }

    px = ((si32_i64_t)seg0.x + ((dx * (si32_i64_t)t_q16) / (si32_i64_t)65536));
    py = ((si32_i64_t)seg0.y + ((dy * (si32_i64_t)t_q16) / (si32_i64_t)65536));
    ex = (si32_i64_t)point.x - px;
    ey = (si32_i64_t)point.y - py;
    *result = (si32_t)((ex * ex) + (ey * ey));
    return SI32_SUCCESS;
}

si32_error_t si32_geo_is_convex_polygon_f(const si32_vec2_t* const vertices, const si32_t count,
                                          si32_bool_t* const result)
{
    si32_u32_t i_u = (si32_u32_t)0U;
    const si32_u32_t count_u = (si32_u32_t)count;
    si32_i64_t c = (si32_i64_t)0;
    si32_i64_t sign_ref = (si32_i64_t)0;
    if((vertices == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)3)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    sign_ref = (si32_i64_t)0;
    for(i_u = 0U; i_u < count_u; i_u++)
    {
        si32_u32_t next_idx_u = (si32_u32_t)0U;
        si32_u32_t next2_idx_u = (si32_u32_t)0U;
        si32_vec2_t a = vertices[i_u];
        si32_vec2_t b = {0};
        si32_vec2_t cc = {0};

        next_idx_u = i_u + 1U;
        if(next_idx_u >= count_u)
        {
            next_idx_u = 0U;
        }

        next2_idx_u = next_idx_u + 1U;
        if(next2_idx_u >= count_u)
        {
            next2_idx_u -= count_u;
        }

        b = vertices[next_idx_u];
        cc = vertices[next2_idx_u];
        c = cross2d(a, b, cc);
        if(c == (si32_i64_t)0)
        {
            continue;
        }

        if(sign_ref == (si32_i64_t)0)
        {
            sign_ref = c;
        }

        else if((c > 0) != (sign_ref > 0))
        {
            *result = SI32_FALSE;
            return SI32_SUCCESS;
        }
        else
        { /* no action required */
        }
    }

    *result = SI32_TRUE;
    return SI32_SUCCESS;
}

si32_error_t si32_geo_polygon_winding_f(const si32_vec2_t* const vertices, const si32_t count,
                                        si32_sign_t* const result)
{
    si32_t area2 = (si32_t)0;
    if((vertices == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)3)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(si32_geo_polygon_area2_f(vertices, count, &area2) != SI32_SUCCESS)
    {
        return SI32_ERROR_DOMAIN;
    }

    if(area2 > (si32_t)0)
    {
        *result = SI32_SIGN_POSITIVE;
    }

    else if(area2 < (si32_t)0)
    {
        *result = SI32_SIGN_NEGATIVE;
    }

    else
    {
        *result = SI32_SIGN_ZERO;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_geo_polygon_centroid_q16_f(const si32_vec2_t* const vertices, const si32_t count,
                                             si32_vec2_t* const result_q16)
{
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_i64_t area2 = (si32_i64_t)0;
    si32_i64_t cx = (si32_i64_t)0;
    si32_i64_t cy = (si32_i64_t)0;
    si32_i64_t f = (si32_i64_t)0;
    if((vertices == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)3)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    area2 = (si32_i64_t)0;
    cx = (si32_i64_t)0;
    cy = (si32_i64_t)0;
    j = count - (si32_t)1;
    for(i = (si32_t)0; i < count; i++)
    {
        f = (((si32_i64_t)vertices[j].x * (si32_i64_t)vertices[i].y)
             - ((si32_i64_t)vertices[i].x * (si32_i64_t)vertices[j].y));
        area2 += f;
        cx += ((si32_i64_t)vertices[j].x + (si32_i64_t)vertices[i].x) * f;
        cy += ((si32_i64_t)vertices[j].y + (si32_i64_t)vertices[i].y) * f;
        j = i;
    }

    if(area2 == (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    result_q16->x = (si32_t)(cx * (si32_i64_t)65536 / ((si32_i64_t)3 * area2));
    result_q16->y = (si32_t)(cy * (si32_i64_t)65536 / ((si32_i64_t)3 * area2));
    return SI32_SUCCESS;
}

si32_error_t si32_geo_polygon_bbox_f(const si32_vec2_t* const vertices, const si32_t count, si32_t* const min_x,
                                     si32_t* const min_y, si32_t* const max_x, si32_t* const max_y)
{
    si32_t i = (si32_t)0;
    if((vertices == SI32_NULL_PTR) || (min_x == SI32_NULL_PTR) || (min_y == SI32_NULL_PTR) || (max_x == SI32_NULL_PTR)
       || (max_y == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *min_x = vertices[0].x;
    *min_y = vertices[0].y;
    *max_x = vertices[0].x;
    *max_y = vertices[0].y;
    for(i = (si32_t)1; i < count; i++)
    {
        if(vertices[i].x < *min_x)
        {
            *min_x = vertices[i].x;
        }

        if(vertices[i].y < *min_y)
        {
            *min_y = vertices[i].y;
        }

        if(vertices[i].x > *max_x)
        {
            *max_x = vertices[i].x;
        }

        if(vertices[i].y > *max_y)
        {
            *max_y = vertices[i].y;
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_geo_line_intersection_q16_f(const si32_vec2_t a0, const si32_vec2_t a1, const si32_vec2_t b0,
                                              const si32_vec2_t b1, si32_vec2_t* const result_q16)
{
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    return si32_geo_segment_intersection_point_q16_f(a0, a1, b0, b1, result_q16);
}

si32_error_t si32_geo_convex_polygon_contains_f(const si32_vec2_t* const vertices, const si32_t count,
                                                const si32_vec2_t point, si32_bool_t* const result)
{
    si32_t i = (si32_t)0;
    si32_i64_t c = (si32_i64_t)0;
    si32_i64_t sign_ref = (si32_i64_t)0;
    if((vertices == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)3)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    sign_ref = (si32_i64_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        si32_t next_idx = (si32_t)0;
        si32_vec2_t a = vertices[i];
        si32_vec2_t b = {0};

        next_idx = i + (si32_t)1;
        if(next_idx >= count)
        {
            next_idx = (si32_t)0;
        }

        b = vertices[next_idx];
        c = cross2d(a, b, point);
        if((sign_ref == (si32_i64_t)0) && (c != (si32_i64_t)0))
        {
            sign_ref = c;
        }

        else if(c != (si32_i64_t)0 && (c > 0) != (sign_ref > 0))
        {
            *result = SI32_FALSE;
            return SI32_SUCCESS;
        }
        else
        { /* no action required */
        }
    }

    *result = SI32_TRUE;
    return SI32_SUCCESS;
}

si32_error_t si32_geo_project_point_line_q16_f(const si32_vec2_t point, const si32_vec2_t line0,
                                               const si32_vec2_t line1, si32_vec2_t* const result_q16)
{
    si32_i64_t dx = (si32_i64_t)0;
    si32_i64_t dy = (si32_i64_t)0;
    si32_i64_t len2 = (si32_i64_t)0;
    si32_i64_t dot = (si32_i64_t)0;
    si32_i64_t t = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    dx = (si32_i64_t)(line1.x - line0.x);
    dy = (si32_i64_t)(line1.y - line0.y);
    len2 = ((dx * dx) + (dy * dy));
    if(len2 == (si32_i64_t)0)
    {
        result_q16->x = line0.x * (si32_t)65536;
        result_q16->y = line0.y * (si32_t)65536;
        return SI32_SUCCESS;
    }

    dot = (((si32_i64_t)(point.x - line0.x) * dx) + ((si32_i64_t)(point.y - line0.y) * dy));
    t = dot * (si32_i64_t)65536 / len2;
    result_q16->x = (si32_t)((line0.x * (si32_i64_t)65536) + (dx * t));
    result_q16->y = (si32_t)((line0.y * (si32_i64_t)65536) + (dy * t));
    return SI32_SUCCESS;
}

si32_error_t si32_geo_polyline_length_q16_f(const si32_vec2_t* const vertices, const si32_t count,
                                            si32_t* const result_q16)
{
    si32_t i = (si32_t)0;
    si32_i64_t total = (si32_i64_t)0;
    if((vertices == SI32_NULL_PTR) || (result_q16 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)2)
    {
        *result_q16 = (si32_t)0;
        return SI32_SUCCESS;
    }

    total = (si32_i64_t)0;
    for(i = (si32_t)1; i < count; i++)
    {
        si32_i64_t dx = (si32_i64_t)(vertices[i].x - vertices[i - (si32_t)1].x);
        si32_i64_t dy = (si32_i64_t)(vertices[i].y - vertices[i - (si32_t)1].y);
        /* integer sqrt approximation via Babylonian method */
        si32_i64_t r2 = (dx * dx) + (dy * dy);
        si32_i64_t r = r2;
        si32_i64_t s = (si32_i64_t)0;
        si32_t k = (si32_t)0;
        if(r2 > (si32_i64_t)0)
        {
            r = r2 / (si32_i64_t)2;
            r = (r == (si32_i64_t)0) ? (si32_i64_t)1 : r;
            for(k = 0; k < 30; k++)
            {
                s = (r + (r2 / r)) / (si32_i64_t)2;
                if(s >= r)
                {
                    break;
                }

                r = s;
            }
        }

        total += r;
    }

    *result_q16 = (si32_t)(total * (si32_i64_t)65536);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_geo_rect_contains_f(const si32_t x, const si32_t y, const si32_t w, const si32_t h,
                                                     const si32_t px, const si32_t py)
{
    return (((px >= x) && (px < (x + w)) && (py >= y) && (py < (y + h))) ? SI32_TRUE : SI32_FALSE);
}

/* Internal: compute Cohen-Sutherland outcode for point (x,y) against rectangle */
SI32_ATTR_CONST static si32_t si32_geo_clip_code_f(const si32_t x, const si32_t y, const si32_t xmin, const si32_t xmax,
                                                   const si32_t ymin, const si32_t ymax)
{
    return (((y > ymax) ? (si32_t)8 : (si32_t)0) | ((y < ymin) ? (si32_t)4 : (si32_t)0)
            | ((x > xmax) ? (si32_t)2 : (si32_t)0) | ((x < xmin) ? (si32_t)1 : (si32_t)0));
}

static void si32_geo_clip_intersection(const si32_t code, const si32_t x0, const si32_t y0, const si32_t x1,
                                       const si32_t y1, const si32_t xmin, const si32_t ymin, const si32_t xmax,
                                       const si32_t ymax, si32_t* const xi, si32_t* const yi)
{
    const si32_t dx = x1 - x0;
    const si32_t dy = y1 - y0;

    if((code & 8) != 0)
    {
        const si32_t safe_dy = si32_geo_nonzero_guard_i32(dy);
        *xi = x0 + ((dx * (ymax - y0)) / safe_dy);
        *yi = ymax;
    }
    else if((code & 4) != 0)
    {
        const si32_t safe_dy = si32_geo_nonzero_guard_i32(dy);
        *xi = x0 + ((dx * (ymin - y0)) / safe_dy);
        *yi = ymin;
    }
    else if((code & 2) != 0)
    {
        const si32_t safe_dx = si32_geo_nonzero_guard_i32(dx);
        *yi = y0 + ((dy * (xmax - x0)) / safe_dx);
        *xi = xmax;
    }
    else
    {
        const si32_t safe_dx = si32_geo_nonzero_guard_i32(dx);
        *yi = y0 + ((dy * (xmin - x0)) / safe_dx);
        *xi = xmin;
    }
}

/* NOLINTNEXTLINE(readability-function-cognitive-complexity) */
si32_error_t si32_geo_clip_segment_cohen_sutherland_f(const si32_vec2_t p0, const si32_vec2_t p1, const si32_t xmin,
                                                      const si32_t ymin, const si32_t xmax, const si32_t ymax,
                                                      si32_vec2_t* const out0, si32_vec2_t* const out1)
{
    /* Cohen-Sutherland line clipping */
    si32_t x0 = (si32_t)0;
    si32_t y0 = (si32_t)0;
    si32_t x1 = (si32_t)0;
    si32_t y1 = (si32_t)0;
    si32_t c0 = (si32_t)0;
    si32_t c1 = (si32_t)0;
    si32_t c = (si32_t)0;
    si32_t xi = (si32_t)0;
    si32_t yi = (si32_t)0;
    si32_t k = (si32_t)0;
    if((out0 == SI32_NULL_PTR) || (out1 == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    x0 = p0.x;
    y0 = p0.y;
    x1 = p1.x;
    y1 = p1.y;
    /* compute outcode */
    for(k = 0; k < 8; k++)
    {
        c0 = si32_geo_clip_code_f(x0, y0, xmin, xmax, ymin, ymax);
        c1 = si32_geo_clip_code_f(x1, y1, xmin, xmax, ymin, ymax);
        if((c0 | c1) == 0)
        {
            out0->x = x0;
            out0->y = y0;
            out1->x = x1;
            out1->y = y1;
            return SI32_SUCCESS;
        }

        if((c0 & c1) != 0)
        {
            return SI32_ERROR_DOMAIN;
        }

        c = (c0 != 0) ? c0 : c1;
        si32_geo_clip_intersection(c, x0, y0, x1, y1, xmin, ymin, xmax, ymax, &xi, &yi);

        if(c == c0)
        {
            x0 = xi;
            y0 = yi;
        }

        else
        {
            x1 = xi;
            y1 = yi;
        }
    }

    return SI32_ERROR_DOMAIN;
}

si32_error_t si32_geo_triangle_area2_f(const si32_vec2_t a, const si32_vec2_t b, const si32_vec2_t c,
                                       si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)cross2d(a, b, c);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_geo_point_on_segment_f(const si32_vec2_t a, const si32_vec2_t b, const si32_vec2_t p)
{
    si32_i64_t cross = (si32_i64_t)0;
    si32_t mn_x = (si32_t)0;
    si32_t mx_x = (si32_t)0;
    si32_t mn_y = (si32_t)0;
    si32_t mx_y = (si32_t)0;
    cross = cross2d(a, b, p);
    if(cross != (si32_i64_t)0)
    {
        return SI32_FALSE;
    }

    mn_x = (a.x < b.x) ? a.x : b.x;
    mx_x = (a.x > b.x) ? a.x : b.x;
    mn_y = (a.y < b.y) ? a.y : b.y;
    mx_y = (a.y > b.y) ? a.y : b.y;
    return ((p.x >= mn_x) && (p.x <= mx_x) && (p.y >= mn_y) && (p.y <= mx_y)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_geo_ellipse_contains_q16_f(const si32_t px, const si32_t py, const si32_t cx,
                                                            const si32_t cy, const si32_t rx_q16, const si32_t ry_q16)
{
    si32_i64_t delta_x = (si32_i64_t)0;
    si32_i64_t delta_y = (si32_i64_t)0;
    si32_i64_t abs_dx = (si32_i64_t)0;
    si32_i64_t abs_dy = (si32_i64_t)0;
    si32_i64_t ndx = (si32_i64_t)0;
    si32_i64_t ndy = (si32_i64_t)0;
    si32_i64_t dist2_q32 = (si32_i64_t)0;
    if((rx_q16 <= (si32_t)0) || (ry_q16 <= (si32_t)0))
    {
        return SI32_FALSE;
    }

    delta_x = (si32_i64_t)px - (si32_i64_t)cx;
    delta_y = (si32_i64_t)py - (si32_i64_t)cy;
    abs_dx = (delta_x < (si32_i64_t)0) ? -delta_x : delta_x;
    abs_dy = (delta_y < (si32_i64_t)0) ? -delta_y : delta_y;
    if((abs_dx * (si32_i64_t)65536 > (si32_i64_t)rx_q16) || (abs_dy * (si32_i64_t)65536 > (si32_i64_t)ry_q16))
    {
        return SI32_FALSE;
    }
    /* Q16 normalised coordinates: ndx = (delta_x / rx) * 65536.
     * The guard above ensures |delta_x| <= rx_q16/65536 <= 32767, so
     * delta_x * 65536 * 65536 fits in int64 without overflow. */
    ndx = (delta_x * (si32_i64_t)65536 * (si32_i64_t)65536) / (si32_i64_t)rx_q16;
    ndy = (delta_y * (si32_i64_t)65536 * (si32_i64_t)65536) / (si32_i64_t)ry_q16;
    dist2_q32 = (ndx * ndx) + (ndy * ndy);
    return (dist2_q32 <= ((si32_i64_t)65536 * (si32_i64_t)65536)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_geo_rect_area_f(const si32_t xmin, const si32_t ymin, const si32_t xmax, const si32_t ymax,
                                  si32_t* const result)
{
    si32_i64_t width = (si32_i64_t)0;
    si32_i64_t height = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((xmax < xmin) || (ymax < ymin))
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    width = (si32_i64_t)xmax - (si32_i64_t)xmin;
    height = (si32_i64_t)ymax - (si32_i64_t)ymin;
    *result = (si32_t)(width * height);
    return SI32_SUCCESS;
}

si32_error_t si32_geo_circumradius_sq_f(const si32_vec2_t a, const si32_vec2_t b, const si32_vec2_t c,
                                        si32_t* const result)
{
    si32_i64_t ab2 = (si32_i64_t)0;
    si32_i64_t bc2 = (si32_i64_t)0;
    si32_i64_t ca2 = (si32_i64_t)0;
    si32_i64_t dbl_area = (si32_i64_t)0;
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t dax = (si32_i64_t)0;
    si32_i64_t day = (si32_i64_t)0;
    si32_i64_t dbx = (si32_i64_t)0;
    si32_i64_t dby = (si32_i64_t)0;
    si32_i64_t dcx = (si32_i64_t)0;
    si32_i64_t dcy = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    dax = (si32_i64_t)(b.x - a.x);
    day = (si32_i64_t)(b.y - a.y);
    dbx = (si32_i64_t)(c.x - b.x);
    dby = (si32_i64_t)(c.y - b.y);
    dcx = (si32_i64_t)(a.x - c.x);
    dcy = (si32_i64_t)(a.y - c.y);
    ab2 = ((dax * dax) + (day * day));
    bc2 = ((dbx * dbx) + (dby * dby));
    ca2 = ((dcx * dcx) + (dcy * dcy));
    dbl_area = cross2d(a, b, c);
    if(dbl_area == (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    num = ab2 * bc2 * ca2;
    *result = (si32_t)(num / ((si32_i64_t)4 * dbl_area * dbl_area));
    return SI32_SUCCESS;
}
