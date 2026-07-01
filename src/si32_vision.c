// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_vision.c
 * @brief Computer vision primitives (edge detection, feature extraction, segmentation).
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_vision.h"
#include "si32_types.h"

/** @cond INTERNAL */


SI32_ATTR_CONST static si32_t si32_vis_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Floor division by power-of-two using 64-bit intermediate. */
SI32_ATTR_CONST static si32_i64_t si32_vis_floor_div_pow2_i64(const si32_i64_t value, const si32_u32_t shift)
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

/* YCbCr to ARGB (BT.601): R = Y + 1.402*(Cr-128), G = Y - 0.344*(Cb-128) - 0.714*(Cr-128), B = Y + 1.772*(Cb-128) */

/** @endcond */

SI32_ATTR_CONST si32_t si32_vis_ycbcr_to_argb_f(const si32_t y, const si32_t cb, const si32_t cr)
{
    si32_t r = (si32_t)0;
    si32_t g = (si32_t)0;
    si32_t b = (si32_t)0;
    si32_i64_t cy = (si32_i64_t)y;
    si32_i64_t ccb = (si32_i64_t)cb - 128;
    si32_i64_t ccr = (si32_i64_t)cr - 128;
    r = (si32_t)(cy + ((si32_i64_t)91881 * ccr / 65536));
    g = (si32_t)(cy - ((si32_i64_t)22554 * ccb / 65536) - ((si32_i64_t)46802 * ccr / 65536));
    b = (si32_t)(cy + ((si32_i64_t)116130 * ccb / 65536));
    if(r < 0)
    {
        r = 0;
    }

    if(r > 255)
    {
        r = 255;
    }

    if(g < 0)
    {
        g = 0;
    }

    if(g > 255)
    {
        g = 255;
    }

    if(b < 0)
    {
        b = 0;
    }

    if(b > 255)
    {
        b = 255;
    }

    return si32_vis_from_u32_f(0xFF000000U | ((si32_u32_t)r << 16U) | ((si32_u32_t)g << 8U) | (si32_u32_t)b);
}

/* ARGB to luma Y = 0.299R + 0.587G + 0.114B */
SI32_ATTR_CONST si32_t si32_vis_argb_to_y_f(const si32_t argb)
{
    si32_u32_t r = ((si32_u32_t)argb >> 16U) & 0xFFU;
    si32_u32_t g = ((si32_u32_t)argb >> 8U) & 0xFFU;
    si32_u32_t bv = (si32_u32_t)argb & 0xFFU;
    return si32_vis_from_u32_f((((77U * r) + (150U * g) + (29U * bv)) >> 8U));
}

si32_error_t si32_vis_argb_to_sv_f(const si32_t argb, si32_t* const saturation, si32_t* const value)
{
    si32_u32_t r = (si32_u32_t)0U;
    si32_u32_t g = (si32_u32_t)0U;
    si32_u32_t bv = (si32_u32_t)0U;
    si32_u32_t mx = (si32_u32_t)0U;
    si32_u32_t mn = (si32_u32_t)0U;
    si32_u32_t delta = (si32_u32_t)0U;
    if((saturation == SI32_NULL_PTR) || (value == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_u32_t)argb >> 16U) & 0xFFU;
    g = ((si32_u32_t)argb >> 8U) & 0xFFU;
    bv = (si32_u32_t)argb & 0xFFU;
    if(r > g)
    {
        mx = (r > bv) ? r : bv;
    }
    else
    {
        mx = (g > bv) ? g : bv;
    }
    if(r < g)
    {
        mn = (r < bv) ? r : bv;
    }
    else
    {
        mn = (g < bv) ? g : bv;
    }
    *value = (si32_t)mx;
    delta = mx - mn;
    *saturation = (mx == 0U) ? (si32_t)0 : si32_vis_from_u32_f((delta * 255U) / mx);
    return SI32_SUCCESS;
}

/* Sobel Gx: (tr + 2*mr + br) - (tl + 2*ml + bl) */
SI32_ATTR_CONST si32_t si32_vis_sobel_x_f(const si32_t tl, const si32_t ml, const si32_t bl, const si32_t tr,
                                          const si32_t mr, const si32_t br)
{
    return ((tr + (2 * mr) + br) - (tl + (2 * ml) + bl));
}

/* Sobel Gy: (bl + 2*bc + br) - (tl + 2*tc + tr) */
SI32_ATTR_CONST si32_t si32_vis_sobel_y_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t bl,
                                          const si32_t bc, const si32_t br)
{
    return ((bl + (2 * bc) + br) - (tl + (2 * tc) + tr));
}

SI32_ATTR_CONST si32_t si32_vis_gradient_mag_sq_f(const si32_t gx, const si32_t gy)
{
    si32_i64_t sum64 = ((si32_i64_t)gx * (si32_i64_t)gx) + ((si32_i64_t)gy * (si32_i64_t)gy);
    if(sum64 > (si32_i64_t)2147483647)
    {
        return (si32_t)2147483647;
    }
    return (si32_t)sum64;
}

/* Laplacian 4-connected: top + left - 4*center + right + bottom */
SI32_ATTR_CONST si32_t si32_vis_laplacian_f(const si32_t top, const si32_t left, const si32_t center,
                                            const si32_t right, const si32_t bottom)
{
    return top + left + right + bottom - (4 * center);
}

si32_error_t si32_vis_box_filter_step_f(const si32_t sum, const si32_t add_col, const si32_t remove_col,
                                        si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = sum + add_col - remove_col;
    return SI32_SUCCESS;
}

si32_error_t si32_vis_bilinear_interp_f(const si32_t tl, const si32_t tr, const si32_t bl, const si32_t br,
                                        const si32_t tx_q16, const si32_t ty_q16, si32_t* const result)
{
    si32_i64_t top = (si32_i64_t)0;
    si32_i64_t bot = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    top = (si32_i64_t)tl + (((si32_i64_t)tx_q16 * ((si32_i64_t)tr - (si32_i64_t)tl)) / (si32_i64_t)65536);
    bot = (si32_i64_t)bl + (((si32_i64_t)tx_q16 * ((si32_i64_t)br - (si32_i64_t)bl)) / (si32_i64_t)65536);
    *result = (si32_t)(top + si32_vis_floor_div_pow2_i64(((si32_i64_t)ty_q16 * (bot - top)), 16U));
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_vis_census_bit_f(const si32_t center, const si32_t neighbor)
{
    return (neighbor < center) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_vis_lbp_bit_f(const si32_t center, const si32_t neighbor)
{
    return (neighbor >= center) ? SI32_TRUE : SI32_FALSE;
}

/* Harris R = det(M) - k*trace(M)^2 where M = [[ixx, ixy],[ixy, iyy]] */
si32_error_t si32_vis_harris_measure_f(const si32_t ixx, const si32_t ixy, const si32_t iyy, const si32_t k_q16,
                                       si32_t* const result)
{
    si32_i64_t det = (si32_i64_t)0;
    si32_i64_t trace = (si32_i64_t)0;
    si32_i64_t r = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    det = (((si32_i64_t)ixx * (si32_i64_t)iyy) - ((si32_i64_t)ixy * (si32_i64_t)ixy));
    trace = (si32_i64_t)ixx + (si32_i64_t)iyy;
    r = det - (((si32_i64_t)k_q16 * trace * trace) / (si32_i64_t)65536);
    *result = (si32_t)r;
    return SI32_SUCCESS;
}

/* FAST: 1 if pixel > center+threshold, -1 if < center-threshold, 0 otherwise */
SI32_ATTR_CONST si32_t si32_vis_fast_pixel_class_f(const si32_t center, const si32_t pixel, const si32_t threshold)
{
    if(pixel > (center + threshold))
    {
        return (si32_t)1;
    }

    if(pixel < (center - threshold))
    {
        return (si32_t)-1;
    }

    return (si32_t)0;
}

si32_error_t si32_vis_sad_step_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result)
{
    si32_t d = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = a - b;
    if(d < (si32_t)0)
    {
        d = -d;
    }

    *result = (si32_t)((si32_i64_t)acc + (si32_i64_t)d);
    return SI32_SUCCESS;
}

si32_error_t si32_vis_ssd_step_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result)
{
    si32_i64_t d = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_i64_t)a - (si32_i64_t)b;
    *result = (si32_t)((si32_i64_t)acc + (d * d));
    return SI32_SUCCESS;
}

si32_error_t si32_vis_ncc_step_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)((si32_i64_t)acc + ((si32_i64_t)a * (si32_i64_t)b));
    return SI32_SUCCESS;
}

si32_error_t si32_vis_histogram_increment_f(si32_t* const hist, const si32_t index)
{
    if(hist == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((index < (si32_t)0) || (index > (si32_t)255))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    hist[index]++;
    return SI32_SUCCESS;
}

si32_error_t si32_vis_otsu_step_f(const si32_t t, const si32_t hist_val, const si32_t total_pixels,
                                  const si32_t total_intensity, const si32_t w0, const si32_t w1,
                                  si32_t* const variance_q16)
{
    si32_i64_t mu0 = (si32_i64_t)0;
    si32_i64_t mu1 = (si32_i64_t)0;
    si32_i64_t delta_mu = (si32_i64_t)0;
    if(variance_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(total_pixels <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    (void)hist_val;
    if((w0 <= (si32_t)0) || (w1 <= (si32_t)0))
    {
        *variance_q16 = (si32_t)0;
        return SI32_SUCCESS;
    }

    mu0 = (si32_i64_t)t * (si32_i64_t)32768;
    mu1 = (((si32_i64_t)total_intensity - ((si32_i64_t)t * (si32_i64_t)w0)) * (si32_i64_t)65536)
          / ((si32_i64_t)w1 + (si32_i64_t)1);
    delta_mu = mu0 - mu1;
    *variance_q16 =
        (si32_t)((((si32_i64_t)w0 * (si32_i64_t)w1 * delta_mu * delta_mu) / 4294967296LL) / (si32_i64_t)total_pixels);
    return SI32_SUCCESS;
}

/* Union-Find find (path compression iterative) */
si32_error_t si32_vis_uf_find_f(const si32_t* const parent, const si32_t len, const si32_t x, si32_t* const root)
{
    si32_t cur = (si32_t)0;
    if((parent == SI32_NULL_PTR) || (root == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((x < (si32_t)0) || (x >= len))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    cur = x;
    {
        si32_t iterations = (si32_t)0;
        while(parent[cur] != cur)
        {
            if((parent[cur] < (si32_t)0) || (parent[cur] >= len))
            {
                return SI32_ERROR_DOMAIN;
            }

            iterations++;
            if(iterations >= len)
            {
                return SI32_ERROR_DOMAIN;
            }

            cur = parent[cur];
        }
    }

    *root = cur;
    return SI32_SUCCESS;
}

si32_error_t si32_vis_uf_union_f(si32_t* const parent, si32_t* const rank, const si32_t len, const si32_t x,
                                 const si32_t y)
{
    si32_t rx = (si32_t)0;
    si32_t ry = (si32_t)0;
    if((parent == SI32_NULL_PTR) || (rank == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(si32_vis_uf_find_f(parent, len, x, &rx) != SI32_SUCCESS)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(si32_vis_uf_find_f(parent, len, y, &ry) != SI32_SUCCESS)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(rx == ry)
    {
        return SI32_SUCCESS;
    }

    if(rank[rx] < rank[ry])
    {
        parent[rx] = ry;
    }

    else if(rank[rx] > rank[ry])
    {
        parent[ry] = rx;
    }

    else
    {
        parent[ry] = rx;
        rank[rx]++;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_vis_ssim_luminance_q16_f(const si32_t mu_x, const si32_t mu_y, const si32_t c1_q16,
                                           si32_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t den = (si32_i64_t)0;
    si32_u64_t mu_x_sq_q16 = (si32_u64_t)0U;
    si32_u64_t mu_y_sq_q16 = (si32_u64_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    mu_x_sq_q16 = (si32_u64_t)(((si32_i64_t)mu_x < 0) ? -((si32_i64_t)mu_x) : (si32_i64_t)mu_x);
    mu_y_sq_q16 = (si32_u64_t)(((si32_i64_t)mu_y < 0) ? -((si32_i64_t)mu_y) : (si32_i64_t)mu_y);
    mu_x_sq_q16 = (mu_x_sq_q16 * mu_x_sq_q16) >> 16U;
    mu_y_sq_q16 = (mu_y_sq_q16 * mu_y_sq_q16) >> 16U;
    num = (((si32_i64_t)mu_x * (si32_i64_t)mu_y) / (si32_i64_t)32768) + (si32_i64_t)c1_q16;
    den = (si32_i64_t)mu_x_sq_q16 + (si32_i64_t)mu_y_sq_q16 + (si32_i64_t)c1_q16;
    if(den == 0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)((num * (si32_i64_t)65536) / den);
    return SI32_SUCCESS;
}

si32_error_t si32_vis_ssim_contrast_q16_f(const si32_t sig_x, const si32_t sig_y, const si32_t sig_xy,
                                          const si32_t c2_q16, const si32_t c3_q16, si32_t* const result)
{
    si32_i64_t num = (si32_i64_t)0;
    si32_i64_t den = (si32_i64_t)0;
    si32_u64_t sig_x_sq_q16 = (si32_u64_t)0U;
    si32_u64_t sig_y_sq_q16 = (si32_u64_t)0U;
    si32_u64_t sig_xy_prod = (si32_u64_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    (void)c3_q16;
    (void)sig_xy;
    sig_x_sq_q16 = (si32_u64_t)(((si32_i64_t)sig_x < 0) ? -((si32_i64_t)sig_x) : (si32_i64_t)sig_x);
    sig_y_sq_q16 = (si32_u64_t)(((si32_i64_t)sig_y < 0) ? -((si32_i64_t)sig_y) : (si32_i64_t)sig_y);
    sig_xy_prod = sig_x_sq_q16 * sig_y_sq_q16;
    sig_x_sq_q16 = (sig_x_sq_q16 * sig_x_sq_q16) >> 16U;
    sig_y_sq_q16 = (sig_y_sq_q16 * sig_y_sq_q16) >> 16U;
    {
        /* Avoid cast of composite expression (MISRA 10.8). */
        const si32_u64_t half_prod = sig_xy_prod / (si32_u64_t)32768U;
        num = (si32_i64_t)half_prod + (si32_i64_t)c2_q16;
    }
    den = (si32_i64_t)sig_x_sq_q16 + (si32_i64_t)sig_y_sq_q16 + (si32_i64_t)c2_q16;
    if(den == 0)
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = (si32_t)((num * (si32_i64_t)65536) / den);
    return SI32_SUCCESS;
}

/* Scharr Gx: 3*(tl+bl) + 10*(ml+mr) ... */
SI32_ATTR_CONST si32_t si32_vis_scharr_x_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t ml,
                                           const si32_t mr, const si32_t bl, const si32_t bc, const si32_t br)
{
    (void)tc;
    (void)bc;
    return (((3 * tr) + (10 * mr) + (3 * br)) - ((3 * tl) + (10 * ml) + (3 * bl)));
}

SI32_ATTR_CONST si32_t si32_vis_scharr_y_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t bl,
                                           const si32_t bc, const si32_t br)
{
    return (((3 * bl) + (10 * bc) + (3 * br)) - ((3 * tl) + (10 * tc) + (3 * tr)));
}

/* Prewitt Gx: (tr + mr + br) - (tl + ml + bl) */
SI32_ATTR_CONST si32_t si32_vis_prewitt_x_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t ml,
                                            const si32_t mr, const si32_t bl, const si32_t bc, const si32_t br)
{
    (void)tc;
    (void)bc;
    return (tr + mr + br) - (tl + ml + bl);
}

SI32_ATTR_CONST si32_t si32_vis_prewitt_y_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t bl,
                                            const si32_t bc, const si32_t br)
{
    return (bl + bc + br) - (tl + tc + tr);
}

/* Morphology: erosion = min of neighbors */
SI32_ATTR_CONST si32_t si32_vis_erosion_step_f(const si32_t center, const si32_t n0, const si32_t n1, const si32_t n2,
                                               const si32_t n3)
{
    si32_t mn = center;
    if(n0 < mn)
    {
        mn = n0;
    }

    if(n1 < mn)
    {
        mn = n1;
    }

    if(n2 < mn)
    {
        mn = n2;
    }

    if(n3 < mn)
    {
        mn = n3;
    }

    return mn;
}

SI32_ATTR_CONST si32_t si32_vis_dilation_step_f(const si32_t center, const si32_t n0, const si32_t n1, const si32_t n2,
                                                const si32_t n3)
{
    si32_t mx = center;
    if(n0 > mx)
    {
        mx = n0;
    }

    if(n1 > mx)
    {
        mx = n1;
    }

    if(n2 > mx)
    {
        mx = n2;
    }

    if(n3 > mx)
    {
        mx = n3;
    }

    return mx;
}

si32_error_t si32_vis_integral_image_step_f(const si32_t above, const si32_t left, const si32_t above_left,
                                            const si32_t current, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = above + left - above_left + current;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_vis_nms_1d_f(const si32_t prev, const si32_t curr, const si32_t next)
{
    return ((curr > prev) && (curr > next)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_vis_argb_to_hsv_h_f(const si32_t argb, si32_t* const result)
{
    si32_u32_t r = (si32_u32_t)0U;
    si32_u32_t g = (si32_u32_t)0U;
    si32_u32_t bv = (si32_u32_t)0U;
    si32_u32_t mx = (si32_u32_t)0U;
    si32_u32_t mn = (si32_u32_t)0U;
    si32_u32_t delta = (si32_u32_t)0U;
    si32_t h = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    r = ((si32_u32_t)argb >> 16U) & 0xFFU;
    g = ((si32_u32_t)argb >> 8U) & 0xFFU;
    bv = (si32_u32_t)argb & 0xFFU;
    if(r > g)
    {
        mx = (r > bv) ? r : bv;
    }
    else
    {
        mx = (g > bv) ? g : bv;
    }
    if(r < g)
    {
        mn = (r < bv) ? r : bv;
    }
    else
    {
        mn = (g < bv) ? g : bv;
    }
    delta = mx - mn;
    if(delta == 0U)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    if(mx == r)
    {
        h = (si32_t)(((si32_i64_t)60 * ((si32_i64_t)g - (si32_i64_t)bv)) / (si32_i64_t)delta);
    }

    else if(mx == g)
    {
        h = (si32_t)(120 + ((si32_i64_t)60 * ((si32_i64_t)bv - (si32_i64_t)r) / (si32_i64_t)delta));
    }

    else
    {
        h = (si32_t)(240 + ((si32_i64_t)60 * ((si32_i64_t)r - (si32_i64_t)g) / (si32_i64_t)delta));
    }

    if(h < (si32_t)0)
    {
        h += (si32_t)360;
    }

    *result = h;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_vis_adaptive_threshold_step_f(const si32_t pixel, const si32_t local_mean, const si32_t c)
{
    return ((pixel > (local_mean - c)) ? (si32_t)255 : (si32_t)0);
}

si32_error_t si32_vis_nms_3x3_f(const si32_t* const window9, si32_bool_t* const result)
{
    si32_t center = (si32_t)0;
    si32_t i = (si32_t)0;
    if((window9 == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    center = window9[4];
    for(i = (si32_t)0; i < (si32_t)9; i++)
    {
        if(i == (si32_t)4)
        {
            continue;
        }

        if(window9[i] >= center)
        {
            *result = SI32_FALSE;
            return SI32_SUCCESS;
        }
    }

    *result = SI32_TRUE;
    return SI32_SUCCESS;
}

/* Edge direction bin: 0=H, 1=D1, 2=V, 3=D2 */
si32_error_t si32_vis_edge_direction_bin_f(const si32_t gx, const si32_t gy, si32_t* const result)
{
    si32_u64_t ax = (si32_u64_t)0U;
    si32_u64_t ay = (si32_u64_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    ax = ((si32_i64_t)gx < (si32_i64_t)0) ? (si32_u64_t)(-((si32_i64_t)gx)) : (si32_u64_t)gx;
    ay = ((si32_i64_t)gy < (si32_i64_t)0) ? (si32_u64_t)(-((si32_i64_t)gy)) : (si32_u64_t)gy;
    if((ay * 2U) < ax)
    {
        *result = (si32_t)0;
    } /* Horizontal */
    else if((ax * 2U) < ay)
    {
        *result = (si32_t)2;
    } /* Vertical */
    else if((gx >= 0) == (gy >= 0))
    {
        *result = (si32_t)1;
    } /* Diagonal +45 */
    else
    {
        *result = (si32_t)3;
    } /* Diagonal -45 */
    return SI32_SUCCESS;
}

/* Canny: 0=suppressed, 1=weak, 2=strong */
si32_error_t si32_vis_canny_threshold_pair_f(const si32_t magnitude, const si32_t low, const si32_t high,
                                             si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(magnitude >= high)
    {
        *result = (si32_t)2;
    }

    else if(magnitude >= low)
    {
        *result = (si32_t)1;
    }

    else
    {
        *result = (si32_t)0;
    }

    return SI32_SUCCESS;
}

/* Hough rho = x*cos(theta) + y*sin(theta), simplified with Q16 cos as approximation */
si32_error_t si32_vis_hough_rho_q16_f(const si32_t x, const si32_t y, const si32_t theta_q16, si32_t* const result_q16)
{
    si32_u64_t theta_mag = (si32_u64_t)0U;
    si32_u64_t theta_sq_shifted = (si32_u64_t)0U;
    si32_i64_t cos_q16 = (si32_i64_t)0;
    if(result_q16 == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* theta_q16 in Q16 radians; cos ~= 1 - theta^2/2, sin ~= theta for small theta */
    theta_mag =
        ((si32_i64_t)theta_q16 < (si32_i64_t)0) ? (si32_u64_t)(-((si32_i64_t)theta_q16)) : (si32_u64_t)theta_q16;
    theta_sq_shifted = (theta_mag * theta_mag) >> 17U;
    cos_q16 = (si32_i64_t)65536 - (si32_i64_t)theta_sq_shifted;
    *result_q16 = (si32_t)(si32_vis_floor_div_pow2_i64(((si32_i64_t)x * cos_q16), 16U)
                           + si32_vis_floor_div_pow2_i64((((si32_i64_t)y * (si32_i64_t)theta_q16)), 16U));
    return SI32_SUCCESS;
}

/* Pyramid 2x downsampling: average of 2x2 block */
si32_error_t si32_vis_pyramid_down2_step_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d,
                                           si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)(((si32_i64_t)a + b + c + d) / 4);
    return SI32_SUCCESS;
}

/* Integral image box sum: br - bl - tr + tl */
si32_error_t si32_vis_integral_box_sum_f(const si32_t tl, const si32_t tr, const si32_t bl, const si32_t br,
                                         si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = br - tr - bl + tl;
    return SI32_SUCCESS;
}

si32_error_t si32_vis_connected_component_bbox_step_f(const si32_t x, const si32_t y, si32_t* const min_x,
                                                      si32_t* const min_y, si32_t* const max_x, si32_t* const max_y)
{
    if((min_x == SI32_NULL_PTR) || (min_y == SI32_NULL_PTR) || (max_x == SI32_NULL_PTR) || (max_y == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(x < *min_x)
    {
        *min_x = x;
    }

    if(y < *min_y)
    {
        *min_y = y;
    }

    if(x > *max_x)
    {
        *max_x = x;
    }

    if(y > *max_y)
    {
        *max_y = y;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_vis_connected_component_area_step_f(const si32_t area, const si32_bool_t pixel_on,
                                                      si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (pixel_on == SI32_TRUE) ? (area + (si32_t)1) : area;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_vis_color_threshold_hsv_f(const si32_t argb, const si32_t h_min, const si32_t h_max,
                                                           const si32_t s_min, const si32_t v_min)
{
    si32_t h = (si32_t)0;
    si32_t s = (si32_t)0;
    si32_t v = (si32_t)0;
    (void)si32_vis_argb_to_hsv_h_f(argb, &h);

    (void)si32_vis_argb_to_sv_f(argb, &s, &v);

    if((h < h_min) || (h > h_max))
    {
        return SI32_FALSE;
    }

    if(s < s_min)
    {
        return SI32_FALSE;
    }

    if(v < v_min)
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

SI32_ATTR_CONST si32_t si32_vis_lbp_code8_f(const si32_t center, const si32_t n0, const si32_t n1, const si32_t n2,
                                            const si32_t n3, const si32_t n4, const si32_t n5, const si32_t n6,
                                            const si32_t n7)
{
    si32_t code = (si32_t)0;
    if(n0 >= center)
    {
        code |= (si32_t)1;
    }

    if(n1 >= center)
    {
        code |= (si32_t)2;
    }

    if(n2 >= center)
    {
        code |= (si32_t)4;
    }

    if(n3 >= center)
    {
        code |= (si32_t)8;
    }

    if(n4 >= center)
    {
        code |= (si32_t)16;
    }

    if(n5 >= center)
    {
        code |= (si32_t)32;
    }

    if(n6 >= center)
    {
        code |= (si32_t)64;
    }

    if(n7 >= center)
    {
        code |= (si32_t)128;
    }

    return code;
}
