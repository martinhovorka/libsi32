// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_graphics.c
 * @brief 2D/3D graphics primitives (color, blending, rasterization, projection).
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_graphics.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_t si32_gfx_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Floor division by power-of-two using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t si32_gfx_floor_div_pow2_i64(const si32_i64_t value, const si32_u32_t shift)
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
SI32_ATTR_CONST static si32_i64_t si32_gfx_floor_div_q16_i64(const si32_i64_t value)
{
    return si32_gfx_floor_div_pow2_i64(value, (si32_u32_t)16U);
}

/** @brief Floor division in Q17 format using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t si32_gfx_floor_div_q17_i64(const si32_i64_t value)
{
    return si32_gfx_floor_div_pow2_i64(value, (si32_u32_t)17U);
}

/** @brief Multiply two Q16 values with 64-bit intermediate precision. */
SI32_ATTR_CONST static si32_i64_t si32_gfx_mul_q16_i64(const si32_i64_t lhs, const si32_i64_t rhs)
{
    return si32_gfx_floor_div_q16_i64(lhs * rhs);
}

/** @brief Scale a Q16 value by an integer with 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t si32_gfx_scale_q16_i64(const si32_i64_t value)
{
    return value * (si32_i64_t)65536;
}

/* --- Color packing / unpacking ------------------------------------------- */

/** @endcond */


SI32_ATTR_CONST si32_t si32_gfx_argb_pack_f(const si32_u8_t a, const si32_u8_t r, const si32_u8_t g, const si32_u8_t b)
{
    return si32_gfx_from_u32_f(((si32_u32_t)a << 24U) | ((si32_u32_t)r << 16U) | ((si32_u32_t)g << 8U) | (si32_u32_t)b);
}

si32_error_t si32_gfx_argb_channel_f(const si32_t argb, const si32_t channel, si32_u8_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    switch(channel)
    {
        case 0:
            *result = (si32_u8_t)(((si32_u32_t)argb >> 24U) & 0xFFU);
            break; /* A */
        case 1:
            *result = (si32_u8_t)(((si32_u32_t)argb >> 16U) & 0xFFU);
            break; /* R */
        case 2:
            *result = (si32_u8_t)(((si32_u32_t)argb >> 8U) & 0xFFU);
            break; /* G */
        case 3:
            *result = (si32_u8_t)((si32_u32_t)argb & 0xFFU);
            break; /* B */
        default:
            return SI32_ERROR_OUT_OF_RANGE;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_gfx_rgb565_pack_f(const si32_t r5, const si32_t g6, const si32_t b5)
{
    return si32_gfx_from_u32_f((((si32_u32_t)r5 & 0x1FU) << 11U) | (((si32_u32_t)g6 & 0x3FU) << 5U)
                               | ((si32_u32_t)b5 & 0x1FU));
}

si32_error_t si32_gfx_rgb565_unpack_f(const si32_t rgb565, si32_t* const r, si32_t* const g, si32_t* const b)
{
    if((r == SI32_NULL_PTR) || (g == SI32_NULL_PTR) || (b == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *r = si32_gfx_from_u32_f(((si32_u32_t)rgb565 >> 11U) & 0x1FU);
    *g = si32_gfx_from_u32_f(((si32_u32_t)rgb565 >> 5U) & 0x3FU);
    *b = si32_gfx_from_u32_f((si32_u32_t)rgb565 & 0x1FU);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_gfx_argb_to_rgb565_f(const si32_t argb)
{
    si32_u32_t r = ((si32_u32_t)argb >> 16U) & 0xFFU;
    si32_u32_t g = ((si32_u32_t)argb >> 8U) & 0xFFU;
    si32_u32_t b = (si32_u32_t)argb & 0xFFU;
    return si32_gfx_from_u32_f((((r >> 3U) << 11U) | ((g >> 2U) << 5U)) | (b >> 3U));
}

SI32_ATTR_CONST si32_t si32_gfx_rgb565_to_argb_f(const si32_t color)
{
    si32_u32_t r = (((si32_u32_t)color >> 11U) & 0x1FU) << 3U;
    si32_u32_t g = (((si32_u32_t)color >> 5U) & 0x3FU) << 2U;
    si32_u32_t bv = ((si32_u32_t)color & 0x1FU) << 3U;
    return si32_gfx_from_u32_f(0xFF000000U | (r << 16U) | (g << 8U) | bv);
}

/* --- Color operations ----------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_gfx_argb_to_luma_f(const si32_t argb)
{
    si32_u32_t r = ((si32_u32_t)argb >> 16U) & 0xFFU;
    si32_u32_t g = ((si32_u32_t)argb >> 8U) & 0xFFU;
    si32_u32_t b = (si32_u32_t)argb & 0xFFU;
    return si32_gfx_from_u32_f((((r * 77U) + (g * 150U) + (b * 29U)) >> 8U));
}

SI32_ATTR_CONST si32_t si32_gfx_color_grayscale_f(const si32_t argb)
{
    si32_t luma = si32_gfx_argb_to_luma_f(argb);
    si32_u32_t a = ((si32_u32_t)argb >> 24U) & 0xFFU;
    return si32_gfx_from_u32_f((a << 24U) | ((si32_u32_t)luma << 16U) | ((si32_u32_t)luma << 8U) | (si32_u32_t)luma);
}

SI32_ATTR_CONST si32_t si32_gfx_color_invert_f(const si32_t argb)
{
    return si32_gfx_from_u32_f((si32_u32_t)argb ^ 0x00FFFFFFU);
}

SI32_ATTR_CONST si32_t si32_gfx_color_lerp_f(const si32_t a, const si32_t b, const si32_t t)
{
    si32_u32_t a0 = ((si32_u32_t)a >> 24U) & 0xFFU;
    si32_u32_t r0 = ((si32_u32_t)a >> 16U) & 0xFFU;
    si32_u32_t g0 = ((si32_u32_t)a >> 8U) & 0xFFU;
    si32_u32_t b0 = (si32_u32_t)a & 0xFFU;
    si32_u32_t a1 = ((si32_u32_t)b >> 24U) & 0xFFU;
    si32_u32_t r1 = ((si32_u32_t)b >> 16U) & 0xFFU;
    si32_u32_t g1 = ((si32_u32_t)b >> 8U) & 0xFFU;
    si32_u32_t b1 = (si32_u32_t)b & 0xFFU;
    si32_u32_t t_u32 = (si32_u32_t)t;
    si32_u32_t ra = (((a0 * (256U - t_u32)) + (a1 * t_u32)) >> 8U);
    si32_u32_t rr = (((r0 * (256U - t_u32)) + (r1 * t_u32)) >> 8U);
    si32_u32_t rg = (((g0 * (256U - t_u32)) + (g1 * t_u32)) >> 8U);
    si32_u32_t rb = (((b0 * (256U - t_u32)) + (b1 * t_u32)) >> 8U);
    return si32_gfx_from_u32_f((ra << 24U) | (rr << 16U) | (rg << 8U) | rb);
}

SI32_ATTR_CONST si32_t si32_gfx_color_multiply_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = (((si32_u32_t)a >> 16U) & 0xFFU) * (((si32_u32_t)b >> 16U) & 0xFFU) / 255U;
    si32_u32_t g = (((si32_u32_t)a >> 8U) & 0xFFU) * (((si32_u32_t)b >> 8U) & 0xFFU) / 255U;
    si32_u32_t bv = ((si32_u32_t)a & 0xFFU) * ((si32_u32_t)b & 0xFFU) / 255U;
    return si32_gfx_from_u32_f(0xFF000000U | (r << 16U) | (g << 8U) | bv);
}

SI32_ATTR_CONST si32_t si32_gfx_alpha_blend_f(const si32_t src, const si32_t dst)
{
    si32_u32_t sa = ((si32_u32_t)src >> 24U) & 0xFFU;
    si32_u32_t sr = ((si32_u32_t)src >> 16U) & 0xFFU;
    si32_u32_t sg = ((si32_u32_t)src >> 8U) & 0xFFU;
    si32_u32_t sb = (si32_u32_t)src & 0xFFU;
    si32_u32_t dr = ((si32_u32_t)dst >> 16U) & 0xFFU;
    si32_u32_t dg = ((si32_u32_t)dst >> 8U) & 0xFFU;
    si32_u32_t db = (si32_u32_t)dst & 0xFFU;
    si32_u32_t inv_a = 255U - sa;
    si32_u32_t r = (((sr * sa) + (dr * inv_a)) / 255U);
    si32_u32_t g = (((sg * sa) + (dg * inv_a)) / 255U);
    si32_u32_t bv = (((sb * sa) + (db * inv_a)) / 255U);
    return si32_gfx_from_u32_f(0xFF000000U | (r << 16U) | (g << 8U) | bv);
}

SI32_ATTR_CONST si32_t si32_gfx_additive_blend_f(const si32_t a, const si32_t b)
{
    si32_u32_t r = (((si32_u32_t)a >> 16U) & 0xFFU) + (((si32_u32_t)b >> 16U) & 0xFFU);
    si32_u32_t g = (((si32_u32_t)a >> 8U) & 0xFFU) + (((si32_u32_t)b >> 8U) & 0xFFU);
    si32_u32_t bv = ((si32_u32_t)a & 0xFFU) + ((si32_u32_t)b & 0xFFU);
    if(r > 255U)
    {
        r = 255U;
    }

    if(g > 255U)
    {
        g = 255U;
    }

    if(bv > 255U)
    {
        bv = 255U;
    }

    return si32_gfx_from_u32_f(0xFF000000U | (r << 16U) | (g << 8U) | bv);
}

SI32_ATTR_CONST si32_t si32_gfx_premultiply_alpha_f(const si32_t argb)
{
    si32_u32_t a = ((si32_u32_t)argb >> 24U) & 0xFFU;
    si32_u32_t r = (((si32_u32_t)argb >> 16U) & 0xFFU) * a / 255U;
    si32_u32_t g = (((si32_u32_t)argb >> 8U) & 0xFFU) * a / 255U;
    si32_u32_t b = ((si32_u32_t)argb & 0xFFU) * a / 255U;
    return si32_gfx_from_u32_f((a << 24U) | (r << 16U) | (g << 8U) | b);
}

/* --- Gamma --------------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_gfx_gamma_encode_f(const si32_t linear)
{
    /* sqrt approximation for gamma 2.2: encoded = sqrt(linear/255)*255 in [0..255] */
    si32_u32_t v = (si32_u32_t)linear & 0xFFU;
    si32_u32_t r = 0U;
    si32_u32_t bit = (si32_u32_t)0U;
    for(bit = (1U << 7U); bit > 0U; bit >>= 1U)
    {
        if((((r + bit) * (r + bit)) <= (v * 255U)))
        {
            r += bit;
        }
    }

    return (si32_t)r;
}

SI32_ATTR_CONST si32_t si32_gfx_gamma_decode_f(const si32_t encoded)
{
    si32_u32_t v = (si32_u32_t)encoded & 0xFFU;
    return si32_gfx_from_u32_f((v * v) / 255U);
}

/* --- Color metrics ------------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_gfx_color_dist_sq_f(const si32_t a, const si32_t b)
{
    si32_t r0 = si32_gfx_from_u32_f(((si32_u32_t)a >> 16U) & 0xFFU);
    si32_t r1 = si32_gfx_from_u32_f(((si32_u32_t)b >> 16U) & 0xFFU);
    si32_t g0 = si32_gfx_from_u32_f(((si32_u32_t)a >> 8U) & 0xFFU);
    si32_t g1 = si32_gfx_from_u32_f(((si32_u32_t)b >> 8U) & 0xFFU);
    si32_t b0 = si32_gfx_from_u32_f((si32_u32_t)a & 0xFFU);
    si32_t b1 = si32_gfx_from_u32_f((si32_u32_t)b & 0xFFU);
    si32_i64_t dr = (si32_i64_t)r0 - (si32_i64_t)r1;
    si32_i64_t dg = (si32_i64_t)g0 - (si32_i64_t)g1;
    si32_i64_t db = (si32_i64_t)b0 - (si32_i64_t)b1;
    si32_i64_t dist_sq = (dr * dr) + (dg * dg) + (db * db);

    return (si32_t)dist_sq;
}

/* --- Rasterization ------------------------------------------------------- */

si32_error_t si32_gfx_bresenham_step_f(const si32_t err, const si32_t dx, const si32_t dy, si32_t* const new_err,
                                       si32_bool_t* const step_y)
{
    if((new_err == SI32_NULL_PTR) || (step_y == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((err * 2) > -dy)
    {
        *step_y = SI32_TRUE;
        *new_err = err + dy;
    }

    else
    {
        *step_y = SI32_FALSE;
        *new_err = err;
    }

    *new_err += dx;
    return SI32_SUCCESS;
}

si32_error_t si32_gfx_midpoint_circle_step_f(const si32_t x, const si32_t y, const si32_t d, si32_t* const xo,
                                             si32_t* const yo, si32_t* const d_next)
{
    if((xo == SI32_NULL_PTR) || (yo == SI32_NULL_PTR) || (d_next == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *xo = x + 1;
    if(d < (si32_t)0)
    {
        *yo = y;
        *d_next = (d + (2 * (*xo)) + 1);
    }

    else
    {
        *yo = y - 1;
        *d_next = (d + (2 * (*xo)) - (2 * (*yo)) + 1);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_gfx_midpoint_ellipse_step_f(const si32_t x, const si32_t y, const si32_t rx, const si32_t ry,
                                              const si32_t region, const si32_t err, si32_t* const result_x,
                                              si32_t* const result_y, si32_t* const result_err)
{
    if((result_x == SI32_NULL_PTR) || (result_y == SI32_NULL_PTR) || (result_err == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(region == (si32_t)1)
    {
        *result_x = x + 1;
        *result_y = y;
        *result_err = (err + ((2 * ry * ry * (*result_x)) + (ry * ry)));
    }

    else
    {
        *result_x = x;
        *result_y = y - 1;
        *result_err = (err + ((2 * rx * rx * (1 - *result_y)) + (rx * rx)));
    }

    (void)rx;
    (void)ry;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_gfx_edge_function_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                                const si32_t px, const si32_t py)
{
    const si32_i64_t dx_ab = (si32_i64_t)bx - (si32_i64_t)ax;
    const si32_i64_t dy_ab = (si32_i64_t)by - (si32_i64_t)ay;
    const si32_i64_t dx_ap = (si32_i64_t)px - (si32_i64_t)ax;
    const si32_i64_t dy_ap = (si32_i64_t)py - (si32_i64_t)ay;

    return (si32_t)((dx_ab * dy_ap) - (dy_ab * dx_ap));
}

si32_error_t si32_gfx_barycentric_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by, const si32_t cx,
                                    const si32_t cy, const si32_t px, const si32_t py, si32_t* const u, si32_t* const v,
                                    si32_t* const w)
{
    si32_t area = (si32_t)0;
    if((u == SI32_NULL_PTR) || (v == SI32_NULL_PTR) || (w == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    area = si32_gfx_edge_function_f(ax, ay, bx, by, cx, cy);
    if(area == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *u = si32_gfx_edge_function_f(bx, by, cx, cy, px, py);
    *v = si32_gfx_edge_function_f(cx, cy, ax, ay, px, py);
    *w = area - *u - *v;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_gfx_point_in_triangle_f(const si32_t ax, const si32_t ay, const si32_t bx,
                                                         const si32_t by, const si32_t cx, const si32_t cy,
                                                         const si32_t px, const si32_t py)
{
    si32_t e0 = si32_gfx_edge_function_f(ax, ay, bx, by, px, py);
    si32_t e1 = si32_gfx_edge_function_f(bx, by, cx, cy, px, py);
    si32_t e2 = si32_gfx_edge_function_f(cx, cy, ax, ay, px, py);
    return ((e0 >= 0) && (e1 >= 0) && (e2 >= 0)) ? SI32_TRUE : SI32_FALSE;
}

/* --- Projection / Viewport ----------------------------------------------- */

si32_error_t si32_gfx_persp_divide_q16_f(const si32_t x, const si32_t w, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(w == (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = (si32_t)(si32_gfx_scale_q16_i64((si32_i64_t)x) / (si32_i64_t)w);
    return SI32_SUCCESS;
}

si32_error_t si32_gfx_viewport_transform_f(const si32_t ndc_q16, const si32_t size, si32_t* const pixel)
{
    if(pixel == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* ndc_q16 in [-65536, 65536] maps to [0, size] */
    *pixel = (si32_t)si32_gfx_floor_div_q17_i64(((si32_i64_t)ndc_q16 + (si32_i64_t)65536) * (si32_i64_t)size);
    return SI32_SUCCESS;
}

si32_error_t si32_gfx_rotate2d_q16_f(const si32_t x, const si32_t y, const si32_t sin_q16, const si32_t cos_q16,
                                     si32_t* const xo, si32_t* const yo)
{
    if((xo == SI32_NULL_PTR) || (yo == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *xo = (si32_t)(si32_gfx_mul_q16_i64((si32_i64_t)x, (si32_i64_t)cos_q16)
                   - si32_gfx_mul_q16_i64((si32_i64_t)y, (si32_i64_t)sin_q16));
    *yo = (si32_t)(si32_gfx_mul_q16_i64((si32_i64_t)x, (si32_i64_t)sin_q16)
                   + si32_gfx_mul_q16_i64((si32_i64_t)y, (si32_i64_t)cos_q16));
    return SI32_SUCCESS;
}

/* --- Fog ----------------------------------------------------------------- */

si32_error_t si32_gfx_fog_linear_q16_f(const si32_t z, const si32_t near, const si32_t far_, si32_t* const result)
{
    si32_i64_t range = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    range = (si32_i64_t)far_ - (si32_i64_t)near;
    if(range == 0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }
    {
        si32_i64_t r = si32_gfx_scale_q16_i64((si32_i64_t)far_ - (si32_i64_t)z) / range;
        if(r < 0)
        {
            r = 0;
        }

        if(r > 65536)
        {
            r = 65536;
        }

        *result = (si32_t)r;
    }

    return SI32_SUCCESS;
}

/* --- Dithering / Bayer --------------------------------------------------- */

SI32_ATTR_CONST si32_t si32_gfx_bayer4_threshold_f(const si32_t x, const si32_t y)
{
    static const si32_u8_t bayer4[4][4] = {
        {0U, 8U, 2U, 10U}, {12U, 4U, 14U, 6U}, {3U, 11U, 1U, 9U}, {15U, 7U, 13U, 5U}};
    return (si32_t)bayer4[(si32_u32_t)y & 3U][(si32_u32_t)x & 3U];
}

si32_error_t si32_gfx_dither_quantize_f(const si32_t value, const si32_t levels, si32_t* const quantized,
                                        si32_t* const error)
{
    si32_t step = (si32_t)0;
    si32_t q = (si32_t)0;
    if((quantized == SI32_NULL_PTR) || (error == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(levels <= (si32_t)1)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    step = 255 / (levels - 1);
    q = (((value + (step / 2)) / step) * step);
    if(q > 255)
    {
        q = 255;
    }

    if(q < 0)
    {
        q = 0;
    }

    *quantized = q;
    *error = value - q;
    return SI32_SUCCESS;
}

/* --- Scanline interpolation ---------------------------------------------- */

si32_error_t si32_gfx_scanline_interp_step_f(const si32_t start, const si32_t end, const si32_t width,
                                             si32_t* const step_q16)
{
    si32_i64_t span = (si32_i64_t)0;
    si32_i64_t step_i64 = (si32_i64_t)0;
    si32_i64_t width_span = (si32_i64_t)0;

    if(step_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(width <= (si32_t)1)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    span = (si32_i64_t)end - (si32_i64_t)start;
    width_span = (si32_i64_t)width - (si32_i64_t)1;
    step_i64 = si32_gfx_scale_q16_i64(span) / width_span;
    *step_q16 = (si32_t)step_i64;
    return SI32_SUCCESS;
}

/* --- Z-buffer ------------------------------------------------------------ */

si32_t si32_gfx_zbuffer_test_update_f(si32_t* const zbuf, const si32_t new_depth)
{
    if(zbuf == SI32_NULL_PTR)
    {
        return (si32_t)0;
    }

    if(new_depth < *zbuf)
    {
        *zbuf = new_depth;
        return (si32_t)1;
    }

    return (si32_t)0;
}

/* --- Clipping (Cohen-Sutherland) ------------------------------------------ */

SI32_ATTR_CONST si32_t si32_gfx_cohen_sutherland_code_f(const si32_t x, const si32_t y, const si32_t xmin,
                                                        const si32_t ymin, const si32_t xmax, const si32_t ymax)
{
    si32_t code = (si32_t)0;
    if(x < xmin)
    {
        code |= (si32_t)1;
    }

    if(x > xmax)
    {
        code |= (si32_t)2;
    }

    if(y < ymin)
    {
        code |= (si32_t)4;
    }

    if(y > ymax)
    {
        code |= (si32_t)8;
    }

    return code;
}
