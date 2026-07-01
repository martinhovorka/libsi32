// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_linalg.c
 * @brief Implementation of si32_linalg.h -- fixed-size integer linear algebra (si32_lin_
 * @version 1.0.0
 * @date 2026-05-20
 * API).
 *
 * Part of libsi32 -- see si32.h.
 */

#include "../si32/si32_linalg.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define SI32_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define SI32_I64_BOUND_MIN (((si32_i64_t)0 - (si32_i64_t)2147483647) - (si32_i64_t)1)

/* ------------------------------------------------------------------------- * Internal overflow guards *
 * ---------------------------------------------------------------------- */

static si32_error_t internal_add_check(const si32_t a, const si32_t b, si32_t* const out)
{
    si32_i64_t r = (si32_i64_t)a + (si32_i64_t)b;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *out = (si32_t)r;
    return SI32_SUCCESS;
}

/** @brief Check subtraction result for overflow. */
static si32_error_t internal_sub_check(const si32_t a, const si32_t b, si32_t* const out)
{
    si32_i64_t r = (si32_i64_t)a - (si32_i64_t)b;

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *out = (si32_t)r;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * 2D vector operations *
 * ---------------------------------------------------------------------- */

/** @endcond */


si32_error_t si32_lin_vec2_add_f(const si32_vec2_t left, const si32_vec2_t right, si32_vec2_t* const result)
{
    si32_error_t e = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e = internal_add_check(left.x, right.x, &result->x);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    return internal_add_check(left.y, right.y, &result->y);
}

si32_error_t si32_lin_vec2_sub_f(const si32_vec2_t left, const si32_vec2_t right, si32_vec2_t* const result)
{
    si32_error_t e = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e = internal_sub_check(left.x, right.x, &result->x);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    return internal_sub_check(left.y, right.y, &result->y);
}

si32_error_t si32_lin_vec2_dot_f(const si32_vec2_t left, const si32_vec2_t right, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)left.x * (si32_i64_t)right.x) + ((si32_i64_t)left.y * (si32_i64_t)right.y);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_vec2_norm_sq_f(const si32_vec2_t value, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)value.x * (si32_i64_t)value.x) + ((si32_i64_t)value.y * (si32_i64_t)value.y);

    if(r > SI32_I64_BOUND_MAX)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_vec2_scale_q16_f(const si32_vec2_t value, const si32_t scale_q16, si32_vec2_t* const result)
{
    si32_i64_t rx = (si32_i64_t)0;
    si32_i64_t ry = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    rx = (si32_i64_t)value.x * (si32_i64_t)scale_q16 / (si32_i64_t)65536;
    ry = (si32_i64_t)value.y * (si32_i64_t)scale_q16 / (si32_i64_t)65536;

    if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX) || (ry < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->x = (si32_t)rx;
    result->y = (si32_t)ry;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_vec2_lerp_q16_f(const si32_vec2_t a, const si32_vec2_t b, const si32_t t_q16,
                                      si32_vec2_t* const result)
{
    si32_i64_t t = (si32_i64_t)0;
    si32_i64_t one_t = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    t = (si32_i64_t)t_q16;
    one_t = (si32_i64_t)65536 - t;

    {
        si32_i64_t rx = ((one_t * (si32_i64_t)a.x) + (t * (si32_i64_t)b.x)) / (si32_i64_t)65536;
        si32_i64_t ry = ((one_t * (si32_i64_t)a.y) + (t * (si32_i64_t)b.y)) / (si32_i64_t)65536;

        if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX)
           || (ry < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }

        result->x = (si32_t)rx;
        result->y = (si32_t)ry;
    }

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * 3D vector operations *
 * ---------------------------------------------------------------------- */

si32_error_t si32_lin_vec3_add_f(const si32_vec3_t left, const si32_vec3_t right, si32_vec3_t* const result)
{
    si32_error_t e = SI32_SUCCESS;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    e = internal_add_check(left.x, right.x, &result->x);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    e = internal_add_check(left.y, right.y, &result->y);
    if(e != SI32_SUCCESS)
    {
        return e;
    }

    return internal_add_check(left.z, right.z, &result->z);
}

si32_error_t si32_lin_vec3_dot_f(const si32_vec3_t left, const si32_vec3_t right, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)left.x * (si32_i64_t)right.x) + ((si32_i64_t)left.y * (si32_i64_t)right.y)
        + ((si32_i64_t)left.z * (si32_i64_t)right.z);

    if((r > SI32_I64_BOUND_MAX) || (r < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_vec3_cross_f(const si32_vec3_t left, const si32_vec3_t right, si32_vec3_t* const result)
{
    si32_i64_t rx = (si32_i64_t)0;
    si32_i64_t ry = (si32_i64_t)0;
    si32_i64_t rz = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    rx = ((si32_i64_t)left.y * (si32_i64_t)right.z) - ((si32_i64_t)left.z * (si32_i64_t)right.y);
    ry = ((si32_i64_t)left.z * (si32_i64_t)right.x) - ((si32_i64_t)left.x * (si32_i64_t)right.z);
    rz = ((si32_i64_t)left.x * (si32_i64_t)right.y) - ((si32_i64_t)left.y * (si32_i64_t)right.x);

    if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX) || (ry < SI32_I64_BOUND_MIN)
       || (rz > SI32_I64_BOUND_MAX) || (rz < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->x = (si32_t)rx;
    result->y = (si32_t)ry;
    result->z = (si32_t)rz;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_vec3_norm_sq_f(const si32_vec3_t value, si32_t* const result)
{
    si32_i64_t r = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_i64_t)value.x * (si32_i64_t)value.x) + ((si32_i64_t)value.y * (si32_i64_t)value.y)
        + ((si32_i64_t)value.z * (si32_i64_t)value.z);

    if((r > SI32_I64_BOUND_MAX) || (r < (si32_i64_t)0))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)r;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_vec3_scale_q16_f(const si32_vec3_t value, const si32_t scale_q16, si32_vec3_t* const result)
{
    si32_i64_t rx = (si32_i64_t)0;
    si32_i64_t ry = (si32_i64_t)0;
    si32_i64_t rz = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    rx = (si32_i64_t)value.x * (si32_i64_t)scale_q16 / (si32_i64_t)65536;
    ry = (si32_i64_t)value.y * (si32_i64_t)scale_q16 / (si32_i64_t)65536;
    rz = (si32_i64_t)value.z * (si32_i64_t)scale_q16 / (si32_i64_t)65536;

    if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX) || (ry < SI32_I64_BOUND_MIN)
       || (rz > SI32_I64_BOUND_MAX) || (rz < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->x = (si32_t)rx;
    result->y = (si32_t)ry;
    result->z = (si32_t)rz;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_vec3_normalize_q16_f(const si32_vec3_t v, si32_vec3_t* const result)
{
    si32_i64_t ns = (si32_i64_t)0;
    si32_i64_t root = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ns =
        ((si32_i64_t)v.x * (si32_i64_t)v.x) + ((si32_i64_t)v.y * (si32_i64_t)v.y) + ((si32_i64_t)v.z * (si32_i64_t)v.z);

    if(ns == (si32_i64_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    /* Integer sqrt of norm-squared */
    {
        si32_i64_t x0 = ns;
        si32_i64_t x1 = (x0 + (si32_i64_t)1) / (si32_i64_t)2;

        while(x1 < x0)
        {
            x0 = x1;
            x1 = (x0 + (ns / x0)) / (si32_i64_t)2;
        }

        root = x0;
    }

    /* Scale by Q16 (multiply by 65536, then divide by root) */
    result->x = (si32_t)((si32_i64_t)v.x * (si32_i64_t)65536 / root);
    result->y = (si32_t)((si32_i64_t)v.y * (si32_i64_t)65536 / root);
    result->z = (si32_t)((si32_i64_t)v.z * (si32_i64_t)65536 / root);
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * 2*2 matrix operations *
 * ---------------------------------------------------------------------- */

si32_error_t si32_lin_mat2_mul_f(const si32_mat2_t left, const si32_mat2_t right, si32_mat2_t* const result)
{
    si32_i64_t r00 = (si32_i64_t)0;
    si32_i64_t r01 = (si32_i64_t)0;
    si32_i64_t r10 = (si32_i64_t)0;
    si32_i64_t r11 = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r00 = ((si32_i64_t)left.m00 * (si32_i64_t)right.m00) + ((si32_i64_t)left.m01 * (si32_i64_t)right.m10);
    r01 = ((si32_i64_t)left.m00 * (si32_i64_t)right.m01) + ((si32_i64_t)left.m01 * (si32_i64_t)right.m11);
    r10 = ((si32_i64_t)left.m10 * (si32_i64_t)right.m00) + ((si32_i64_t)left.m11 * (si32_i64_t)right.m10);
    r11 = ((si32_i64_t)left.m10 * (si32_i64_t)right.m01) + ((si32_i64_t)left.m11 * (si32_i64_t)right.m11);

    if((r00 > SI32_I64_BOUND_MAX) || (r00 < SI32_I64_BOUND_MIN) || (r01 > SI32_I64_BOUND_MAX)
       || (r01 < SI32_I64_BOUND_MIN) || (r10 > SI32_I64_BOUND_MAX) || (r10 < SI32_I64_BOUND_MIN)
       || (r11 > SI32_I64_BOUND_MAX) || (r11 < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->m00 = (si32_t)r00;
    result->m01 = (si32_t)r01;
    result->m10 = (si32_t)r10;
    result->m11 = (si32_t)r11;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_mat2_det_f(const si32_mat2_t value, si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = ((si32_i64_t)value.m00 * (si32_i64_t)value.m11) - ((si32_i64_t)value.m01 * (si32_i64_t)value.m10);

    if((d > SI32_I64_BOUND_MAX) || (d < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)d;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_mat2_mul_vec_f(const si32_mat2_t matrix, const si32_vec2_t value, si32_vec2_t* const result)
{
    si32_i64_t rx = (si32_i64_t)0;
    si32_i64_t ry = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    rx = ((si32_i64_t)matrix.m00 * (si32_i64_t)value.x) + ((si32_i64_t)matrix.m01 * (si32_i64_t)value.y);
    ry = ((si32_i64_t)matrix.m10 * (si32_i64_t)value.x) + ((si32_i64_t)matrix.m11 * (si32_i64_t)value.y);

    if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX) || (ry < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->x = (si32_t)rx;
    result->y = (si32_t)ry;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_mat2_transpose_f(const si32_mat2_t value, si32_mat2_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    result->m00 = value.m00;
    result->m01 = value.m10;
    result->m10 = value.m01;
    result->m11 = value.m11;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_mat2_inv_q16_f(const si32_mat2_t m, si32_mat2_t* const result)
{
    si32_i64_t det = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    det = (si32_i64_t)m.m00 * (si32_i64_t)m.m11 - (si32_i64_t)m.m01 * (si32_i64_t)m.m10;

    if(det == (si32_i64_t)0)
    {
        return SI32_ERROR_NOT_INVERTIBLE;
    }

    /* Q16 inverse: each entry = (65536 * cofactor) / det */
    {
        si32_i64_t r00 = (si32_i64_t)65536 * (si32_i64_t)m.m11 / det;
        si32_i64_t r01 = (si32_i64_t)65536 * (-(si32_i64_t)m.m01) / det;
        si32_i64_t r10 = (si32_i64_t)65536 * (-(si32_i64_t)m.m10) / det;
        si32_i64_t r11 = (si32_i64_t)65536 * (si32_i64_t)m.m00 / det;

        if((r00 > SI32_I64_BOUND_MAX) || (r00 < SI32_I64_BOUND_MIN) || (r01 > SI32_I64_BOUND_MAX)
           || (r01 < SI32_I64_BOUND_MIN) || (r10 > SI32_I64_BOUND_MAX) || (r10 < SI32_I64_BOUND_MIN)
           || (r11 > SI32_I64_BOUND_MAX) || (r11 < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }

        result->m00 = (si32_t)r00;
        result->m01 = (si32_t)r01;
        result->m10 = (si32_t)r10;
        result->m11 = (si32_t)r11;
    }

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * 2D linear system solver (Cramer's rule) *
 * ---------------------------------------------------------------------- */

si32_error_t si32_lin_solve2x2_f(const si32_mat2_t matrix, const si32_vec2_t rhs, si32_vec2_t* const result)
{
    si32_i64_t det = (si32_i64_t)0;
    si32_i64_t det_x = (si32_i64_t)0;
    si32_i64_t det_y = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    det = (si32_i64_t)matrix.m00 * (si32_i64_t)matrix.m11 - (si32_i64_t)matrix.m01 * (si32_i64_t)matrix.m10;

    if(det == (si32_i64_t)0)
    {
        return SI32_ERROR_NOT_INVERTIBLE;
    }

    det_x = (si32_i64_t)rhs.x * (si32_i64_t)matrix.m11 - (si32_i64_t)matrix.m01 * (si32_i64_t)rhs.y;
    det_y = (si32_i64_t)matrix.m00 * (si32_i64_t)rhs.y - (si32_i64_t)rhs.x * (si32_i64_t)matrix.m10;

    {
        si32_i64_t rx = det_x / det;
        si32_i64_t ry = det_y / det;

        if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX)
           || (ry < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }

        result->x = (si32_t)rx;
        result->y = (si32_t)ry;
    }

    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * Affine 2D transform *
 * ---------------------------------------------------------------------- */

si32_error_t si32_lin_affine2d_apply_q16_f(const si32_mat2_t linear_q16, const si32_vec2_t translation_q16,
                                           const si32_vec2_t point_q16, si32_vec2_t* const result_q16)
{
    si32_i64_t rx = (si32_i64_t)0;
    si32_i64_t ry = (si32_i64_t)0;

    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    rx = ((si32_i64_t)linear_q16.m00 * (si32_i64_t)point_q16.x + (si32_i64_t)linear_q16.m01 * (si32_i64_t)point_q16.y)
             / (si32_i64_t)65536
         + (si32_i64_t)translation_q16.x;

    ry = ((si32_i64_t)linear_q16.m10 * (si32_i64_t)point_q16.x + (si32_i64_t)linear_q16.m11 * (si32_i64_t)point_q16.y)
             / (si32_i64_t)65536
         + (si32_i64_t)translation_q16.y;

    if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX) || (ry < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result_q16->x = (si32_t)rx;
    result_q16->y = (si32_t)ry;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_affine2d_compose_q16_f(const si32_mat2_t left_linear, const si32_vec2_t left_translation,
                                             const si32_mat2_t right_linear, const si32_vec2_t right_translation,
                                             si32_mat2_t* const out_linear, si32_vec2_t* const out_translation)
{
    si32_i64_t r00 = (si32_i64_t)0;
    si32_i64_t r01 = (si32_i64_t)0;
    si32_i64_t r10 = (si32_i64_t)0;
    si32_i64_t r11 = (si32_i64_t)0;
    si32_i64_t tx = (si32_i64_t)0;
    si32_i64_t ty = (si32_i64_t)0;

    if((out_linear == SI32_NULL_PTR) || (out_translation == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Composed linear part: left_linear * right_linear (Q16 * Q16 / Q16) */
    r00 = ((si32_i64_t)left_linear.m00 * (si32_i64_t)right_linear.m00
           + (si32_i64_t)left_linear.m01 * (si32_i64_t)right_linear.m10)
          / (si32_i64_t)65536;
    r01 = ((si32_i64_t)left_linear.m00 * (si32_i64_t)right_linear.m01
           + (si32_i64_t)left_linear.m01 * (si32_i64_t)right_linear.m11)
          / (si32_i64_t)65536;
    r10 = ((si32_i64_t)left_linear.m10 * (si32_i64_t)right_linear.m00
           + (si32_i64_t)left_linear.m11 * (si32_i64_t)right_linear.m10)
          / (si32_i64_t)65536;
    r11 = ((si32_i64_t)left_linear.m10 * (si32_i64_t)right_linear.m01
           + (si32_i64_t)left_linear.m11 * (si32_i64_t)right_linear.m11)
          / (si32_i64_t)65536;

    /* Composed translation: left_linear * right_translation + left_translation */
    tx = ((si32_i64_t)left_linear.m00 * (si32_i64_t)right_translation.x
          + (si32_i64_t)left_linear.m01 * (si32_i64_t)right_translation.y)
             / (si32_i64_t)65536
         + (si32_i64_t)left_translation.x;

    ty = ((si32_i64_t)left_linear.m10 * (si32_i64_t)right_translation.x
          + (si32_i64_t)left_linear.m11 * (si32_i64_t)right_translation.y)
             / (si32_i64_t)65536
         + (si32_i64_t)left_translation.y;

    if((r00 > SI32_I64_BOUND_MAX) || (r00 < SI32_I64_BOUND_MIN) || (r01 > SI32_I64_BOUND_MAX)
       || (r01 < SI32_I64_BOUND_MIN) || (r10 > SI32_I64_BOUND_MAX) || (r10 < SI32_I64_BOUND_MIN)
       || (r11 > SI32_I64_BOUND_MAX) || (r11 < SI32_I64_BOUND_MIN) || (tx > SI32_I64_BOUND_MAX)
       || (tx < SI32_I64_BOUND_MIN) || (ty > SI32_I64_BOUND_MAX) || (ty < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    out_linear->m00 = (si32_t)r00;
    out_linear->m01 = (si32_t)r01;
    out_linear->m10 = (si32_t)r10;
    out_linear->m11 = (si32_t)r11;
    out_translation->x = (si32_t)tx;
    out_translation->y = (si32_t)ty;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * 3*3 matrix operations *
 * ---------------------------------------------------------------------- */

si32_error_t si32_lin_mat3_mul_f(const si32_mat3_t left, const si32_mat3_t right, si32_mat3_t* const result)
{
    si32_i64_t r[9] = {0};
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r[0] = (si32_i64_t)left.m00 * (si32_i64_t)right.m00 + (si32_i64_t)left.m01 * (si32_i64_t)right.m10
           + (si32_i64_t)left.m02 * (si32_i64_t)right.m20;
    r[1] = (si32_i64_t)left.m00 * (si32_i64_t)right.m01 + (si32_i64_t)left.m01 * (si32_i64_t)right.m11
           + (si32_i64_t)left.m02 * (si32_i64_t)right.m21;
    r[2] = (si32_i64_t)left.m00 * (si32_i64_t)right.m02 + (si32_i64_t)left.m01 * (si32_i64_t)right.m12
           + (si32_i64_t)left.m02 * (si32_i64_t)right.m22;

    r[3] = (si32_i64_t)left.m10 * (si32_i64_t)right.m00 + (si32_i64_t)left.m11 * (si32_i64_t)right.m10
           + (si32_i64_t)left.m12 * (si32_i64_t)right.m20;
    r[4] = (si32_i64_t)left.m10 * (si32_i64_t)right.m01 + (si32_i64_t)left.m11 * (si32_i64_t)right.m11
           + (si32_i64_t)left.m12 * (si32_i64_t)right.m21;
    r[5] = (si32_i64_t)left.m10 * (si32_i64_t)right.m02 + (si32_i64_t)left.m11 * (si32_i64_t)right.m12
           + (si32_i64_t)left.m12 * (si32_i64_t)right.m22;

    r[6] = (si32_i64_t)left.m20 * (si32_i64_t)right.m00 + (si32_i64_t)left.m21 * (si32_i64_t)right.m10
           + (si32_i64_t)left.m22 * (si32_i64_t)right.m20;
    r[7] = (si32_i64_t)left.m20 * (si32_i64_t)right.m01 + (si32_i64_t)left.m21 * (si32_i64_t)right.m11
           + (si32_i64_t)left.m22 * (si32_i64_t)right.m21;
    r[8] = (si32_i64_t)left.m20 * (si32_i64_t)right.m02 + (si32_i64_t)left.m21 * (si32_i64_t)right.m12
           + (si32_i64_t)left.m22 * (si32_i64_t)right.m22;

    for(i = (si32_t)0; i < (si32_t)9; i++)
    {
        if((r[i] > SI32_I64_BOUND_MAX) || (r[i] < SI32_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    result->m00 = (si32_t)r[0];
    result->m01 = (si32_t)r[1];
    result->m02 = (si32_t)r[2];
    result->m10 = (si32_t)r[3];
    result->m11 = (si32_t)r[4];
    result->m12 = (si32_t)r[5];
    result->m20 = (si32_t)r[6];
    result->m21 = (si32_t)r[7];
    result->m22 = (si32_t)r[8];
    return SI32_SUCCESS;
}

si32_error_t si32_lin_mat3_mul_vec_f(const si32_mat3_t matrix, const si32_vec3_t value, si32_vec3_t* const result)
{
    si32_i64_t rx = (si32_i64_t)0;
    si32_i64_t ry = (si32_i64_t)0;
    si32_i64_t rz = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    rx = (si32_i64_t)matrix.m00 * (si32_i64_t)value.x + (si32_i64_t)matrix.m01 * (si32_i64_t)value.y
         + (si32_i64_t)matrix.m02 * (si32_i64_t)value.z;

    ry = (si32_i64_t)matrix.m10 * (si32_i64_t)value.x + (si32_i64_t)matrix.m11 * (si32_i64_t)value.y
         + (si32_i64_t)matrix.m12 * (si32_i64_t)value.z;

    rz = (si32_i64_t)matrix.m20 * (si32_i64_t)value.x + (si32_i64_t)matrix.m21 * (si32_i64_t)value.y
         + (si32_i64_t)matrix.m22 * (si32_i64_t)value.z;

    if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX) || (ry < SI32_I64_BOUND_MIN)
       || (rz > SI32_I64_BOUND_MAX) || (rz < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result->x = (si32_t)rx;
    result->y = (si32_t)ry;
    result->z = (si32_t)rz;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_mat3_det_f(const si32_mat3_t value, si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_i64_t)value.m00
            * ((si32_i64_t)value.m11 * (si32_i64_t)value.m22 - (si32_i64_t)value.m12 * (si32_i64_t)value.m21)
        - (si32_i64_t)value.m01
              * ((si32_i64_t)value.m10 * (si32_i64_t)value.m22 - (si32_i64_t)value.m12 * (si32_i64_t)value.m20)
        + (si32_i64_t)value.m02
              * ((si32_i64_t)value.m10 * (si32_i64_t)value.m21 - (si32_i64_t)value.m11 * (si32_i64_t)value.m20);

    if((d > SI32_I64_BOUND_MAX) || (d < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)d;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_mat3_transpose_f(const si32_mat3_t value, si32_mat3_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    result->m00 = value.m00;
    result->m01 = value.m10;
    result->m02 = value.m20;
    result->m10 = value.m01;
    result->m11 = value.m11;
    result->m12 = value.m21;
    result->m20 = value.m02;
    result->m21 = value.m12;
    result->m22 = value.m22;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_mat3_trace_f(const si32_mat3_t value, si32_t* const result)
{
    si32_i64_t t = (si32_i64_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    t = (si32_i64_t)value.m00 + (si32_i64_t)value.m11 + (si32_i64_t)value.m22;

    if((t > SI32_I64_BOUND_MAX) || (t < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = (si32_t)t;
    return SI32_SUCCESS;
}

/* ------------------------------------------------------------------------- * 3x3 linear system solver via Q16 cofactor
 * expansion (Cramer's rule) * ---------------------------------------------------------------------- */

si32_error_t si32_lin_solve3x3_q16_f(const si32_mat3_t matrix, const si32_vec3_t rhs, si32_vec3_t* const result_q16)
{
    si32_i64_t det = (si32_i64_t)0;
    si32_i64_t m00 = (si32_i64_t)0;
    si32_i64_t m01 = (si32_i64_t)0;
    si32_i64_t m02 = (si32_i64_t)0;
    si32_i64_t m10 = (si32_i64_t)0;
    si32_i64_t m11 = (si32_i64_t)0;
    si32_i64_t m12 = (si32_i64_t)0;
    si32_i64_t m20 = (si32_i64_t)0;
    si32_i64_t m21 = (si32_i64_t)0;
    si32_i64_t m22 = (si32_i64_t)0;
    si32_i64_t rx = (si32_i64_t)0;
    si32_i64_t ry = (si32_i64_t)0;
    si32_i64_t rz = (si32_i64_t)0;

    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    m00 = (si32_i64_t)matrix.m00;
    m01 = (si32_i64_t)matrix.m01;
    m02 = (si32_i64_t)matrix.m02;
    m10 = (si32_i64_t)matrix.m10;
    m11 = (si32_i64_t)matrix.m11;
    m12 = (si32_i64_t)matrix.m12;
    m20 = (si32_i64_t)matrix.m20;
    m21 = (si32_i64_t)matrix.m21;
    m22 = (si32_i64_t)matrix.m22;

    det =
        (m00 * ((m11 * m22) - (m12 * m21))) - (m01 * ((m10 * m22) - (m12 * m20))) + (m02 * ((m10 * m21) - (m11 * m20)));

    if(det == (si32_i64_t)0)
    {
        return SI32_ERROR_NOT_INVERTIBLE;
    }

    {
        si32_i64_t bx = (si32_i64_t)rhs.x;
        si32_i64_t by = (si32_i64_t)rhs.y;
        si32_i64_t bz = (si32_i64_t)rhs.z;

        si32_i64_t det_x =
            (bx * ((m11 * m22) - (m12 * m21))) - (m01 * ((by * m22) - (m12 * bz))) + (m02 * ((by * m21) - (m11 * bz)));

        si32_i64_t det_y =
            (m00 * ((by * m22) - (m12 * bz))) - (bx * ((m10 * m22) - (m12 * m20))) + (m02 * ((m10 * bz) - (by * m20)));

        si32_i64_t det_z =
            (m00 * ((m11 * bz) - (by * m21))) - (m01 * ((m10 * bz) - (by * m20))) + (bx * ((m10 * m21) - (m11 * m20)));

        /* Q16 scale: multiply numerator by 65536 before dividing */
        rx = det_x * (si32_i64_t)65536 / det;
        ry = det_y * (si32_i64_t)65536 / det;
        rz = det_z * (si32_i64_t)65536 / det;
    }

    if((rx > SI32_I64_BOUND_MAX) || (rx < SI32_I64_BOUND_MIN) || (ry > SI32_I64_BOUND_MAX) || (ry < SI32_I64_BOUND_MIN)
       || (rz > SI32_I64_BOUND_MAX) || (rz < SI32_I64_BOUND_MIN))
    {
        return SI32_ERROR_OVERFLOW;
    }

    result_q16->x = (si32_t)rx;
    result_q16->y = (si32_t)ry;
    result_q16->z = (si32_t)rz;
    return SI32_SUCCESS;
}

si32_error_t si32_lin_vec2_perp_f(const si32_vec2_t v, si32_vec2_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    result->x = -v.y;
    result->y = v.x;

    return SI32_SUCCESS;
}
