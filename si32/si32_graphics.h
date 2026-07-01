// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_graphics.h
 * @brief Integer graphics primitives: line drawing, clipping, colour blending, and Z-buffer.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Integer rasterization and colour manipulation primitives for
 * framebuffer-based rendering without floating-point.  This header
 * provides operations to:
 *
 *  - pack and unpack ARGB8888 and RGB565 colour formats;
 *  - alpha-blend, pre-multiply, interpolate, invert, and additively
 *    blend colours;
 *  - compute BT.601 luma and squared colour distance;
 *  - approximate sRGB gamma encode/decode;
 *  - step Bresenham line, midpoint circle, and midpoint ellipse
 *    rasterizers;
 *  - evaluate edge functions and barycentric weights for triangle
 *    rasterization;
 *  - perform point-in-triangle tests;
 *  - rotate 2-D points by (sin, cos) in Q16;
 *  - compute perspective divide, linear fog, viewport transform;
 *  - look up Bayer 4x4 ordered dithering thresholds;
 *  - quantize values with rounding-error output;
 *  - compute per-pixel attribute interpolation steps;
 *  - perform Z-buffer depth test-and-update;
 *  - compute Cohen-Sutherland outcodes for line clipping.
 *
 * All operations use integer or Q16 arithmetic suitable for software
 * renderers on MCUs without GPU hardware.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_GRAPHICS_H
#define SI32_GRAPHICS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup graphics 2D/3D Graphics Primitives
 *  @brief Color packing and manipulation, rasterization primitives, fixed-point
 *         transforms, dithering, scanline interpolation, and depth buffering.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_geometry.h
 *  @see si32_bitmap.h
 *  @see si32_vision.h  Integer computer-vision primitives: convolution, thresholding, SSD, and histogram.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                         | Detection                             | Mitigation                     |
 *  |--------------------------------------|--------------------------------|---------------------------------------|--------------------------------|
 *  | Pixel coordinate outside framebuffer | Write to invalid memory region | Bounds check against width/height     | Return SI32_ERROR_OUT_OF_RANGE |
 *  | Colour channel overflow on blend     | Wrapped colour value           | Saturating add for channel arithmetic | Clamp to [0, 255]              |
 *  | NULL pointer passed                  | No pixel written               | NULL check at entry                   | Return SI32_ERROR_NULL_POINTER |
 *  | Z-buffer depth overflow              | Incorrect occlusion ordering   | Depth range validation                | Return SI32_ERROR_OVERFLOW     |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *  - CHAR_BIT == 8; type widths match si32_types.h definitions.
 *  - Compiler provides si32_i64_t (64-bit signed integer) for widening operations. Required by edge_function_f, color_dist_sq_f, and barycentric_f.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/* --- Color Packing -------------------------------------------------------- */

/**
 * @brief Pack ARGB8888 from four 0-255 component values.
 *
 * Shifts each 8-bit component to its position and combines:
 * (a << 24) | (r << 16) | (g << 8) | b.
 *
 * @param[in] a Alpha component (0-255).
 * @param[in] r Red component (0-255).
 * @param[in] g Green component (0-255).
 * @param[in] b Blue component (0-255).
 * @return Packed 32-bit ARGB8888 value.
 * @req{GFX_014}
 */
SI32_ATTR_CONST si32_t si32_gfx_argb_pack_f(const si32_u8_t a, const si32_u8_t r, const si32_u8_t g, const si32_u8_t b);

/**
 * @brief Extract one channel from a packed ARGB8888 value.
 *
 * Shifts the 32-bit value right by (3 - channel) * 8 and masks to 8 bits.
 *
 * @param[in]  argb    Packed ARGB8888 value.
 * @param[in]  channel Channel index (0=Alpha, 1=Red, 2=Green, 3=Blue; if < 0 or > 3, SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[out] result  Pointer to store the channel value (0-255; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (channel < 0 or channel > 3).
 * @post On success, *result contains the extracted channel byte (0-255).
 * @post On any error return, *result is unchanged.
 * @req{GFX_001}
 */
si32_error_t si32_gfx_argb_channel_f(const si32_t argb, const si32_t channel, si32_u8_t* const result);

/**
 * @brief Pack RGB565 from R (0-31), G (0-63), B (0-31) components.
 *
 * Masks and shifts components to 5-6-5 bit layout:
 * ((r & 0x1F) << 11) | ((g & 0x3F) << 5) | (b & 0x1F).
 *
 * @param[in] r5 Red component (0-31).
 * @param[in] g6 Green component (0-63).
 * @param[in] b5 Blue component (0-31).
 * @return Packed RGB565 value in low 16 bits.
 * @req{GFX_016}
 */
SI32_ATTR_CONST si32_t si32_gfx_rgb565_pack_f(const si32_t r5, const si32_t g6, const si32_t b5);

/**
 * @brief Unpack RGB565 to raw R, G, B channel values.
 *
 * Extracts r = bits[15:11], g = bits[10:5], b = bits[4:0].
 *
 * @param[in]  rgb565 Packed RGB565 value (low 16 bits used).
 * @param[out] r      Pointer to store red (0-31; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] g      Pointer to store green (0-63; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] b      Pointer to store blue (0-31; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *r, *g, *b contain the extracted RGB565 channel values.
 * @post On any error return, *r, *g, *b are unchanged.
 * @req{GFX_002}
 */
si32_error_t si32_gfx_rgb565_unpack_f(const si32_t rgb565, si32_t* const r, si32_t* const g, si32_t* const b);

/* --- Color Operations ----------------------------------------------------- */

/**
 * @brief Alpha-blend two ARGB8888 colors: out = src * alpha + dst * (255 - alpha) / 255.
 *        The alpha is taken from the src alpha channel.
 *
 * Extracts source alpha, blends each channel:
 * (src_ch * alpha + dst_ch * (255 - alpha)) / 255, sets result alpha to 0xFF.
 *
 * @param[in] src Source ARGB8888 color.
 * @param[in] dst Destination ARGB8888 color.
 * @return Blended ARGB8888 color.
 * @req{GFX_018}
 */
SI32_ATTR_CONST si32_t si32_gfx_alpha_blend_f(const si32_t src, const si32_t dst);

/**
 * @brief Pre-multiply the RGB channels of an ARGB8888 value by its alpha.
 *
 * Multiplies each RGB channel by alpha and divides by 255, preserving
 * the alpha channel.
 *
 * @param[in] argb ARGB8888 color.
 * @return Pre-multiplied ARGB8888 value.
 * @req{GFX_030}
 */
SI32_ATTR_CONST si32_t si32_gfx_premultiply_alpha_f(const si32_t argb);

/**
 * @brief Linearly interpolate between two ARGB8888 colors.
 *
 * Blends each channel independently: ch = (ch_a*(256-t) + ch_b*t) >> 8.
 * Operates on all four channels (A, R, G, B) using unsigned arithmetic.
 *
 * @param[in] a First color.
 * @param[in] b Second color.
 * @param[in] t Interpolation factor in [0, 256]: 0 = full a, 256 = full b.
 * @return Interpolated ARGB8888 color.
 * @req{GFX_031}
 */
SI32_ATTR_CONST si32_t si32_gfx_color_lerp_f(const si32_t a, const si32_t b, const si32_t t);

/**
 * @brief Compute BT.601 luma (Y) from an ARGB8888 color.
 *        Y = (77*R + 150*G + 29*B) >> 8  (integer approximation of 0.299R + 0.587G + 0.114B).
 *
 * Extracts RGB channels and computes weighted sum:
 * (77 * R + 150 * G + 29 * B) >> 8.
 *
 * @param[in] argb ARGB8888 color.
 * @return Luma value in [0, 255].
 * @req{GFX_019}
 */
SI32_ATTR_CONST si32_t si32_gfx_argb_to_luma_f(const si32_t argb);

/**
 * @brief Squared Euclidean color distance in RGB space (ignores alpha).
 *
 * Extracts RGB from both colors and computes dR^2 + dG^2 + dB^2 using
 * 64-bit intermediate arithmetic.
 *
 * @param[in] a First ARGB8888 color.
 * @param[in] b Second ARGB8888 color.
 * @return (dR^2 + dG^2 + dB^2), maximum value is 3 * 255^2 = 195075.
 * @req{GFX_020}
 */
SI32_ATTR_CONST si32_t si32_gfx_color_dist_sq_f(const si32_t a, const si32_t b);

/**
 * @brief Approximate sRGB gamma encode: linear (0-255) to sRGB (0-255).
 *
 * Uses binary search to approximate the square root: finds r such that
 * r * r is closest to v * 255.
 *
 * @param[in] linear Linear light value (0-255).
 * @return Gamma-encoded value (0-255).
 * @req{GFX_032}
 */
SI32_ATTR_CONST si32_t si32_gfx_gamma_encode_f(const si32_t linear);

/**
 * @brief Approximate sRGB gamma decode: sRGB (0-255) to linear (0-255).
 *
 * Computes (v * v) / 255 where v is the sRGB-encoded value.
 *
 * @param[in] encoded Gamma-encoded value (0-255).
 * @return Linear light value (0-255).
 * @req{GFX_033}
 */
SI32_ATTR_CONST si32_t si32_gfx_gamma_decode_f(const si32_t encoded);

/* --- Rasterization -------------------------------------------------------- */

/**
 * @brief Bresenham line algorithm error update step.
 *
 * If 2 * err >= -dy, advances along the major axis and adjusts the error
 * term; if 2 * err <= dx, advances along the minor axis.
 *
 * @param[in]  err      Current error accumulator.
 * @param[in]  dx       Absolute X delta.
 * @param[in]  dy       Absolute Y delta.
 * @param[out] new_err  Pointer to store the updated error (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] step_y   Pointer to store SI32_TRUE if the minor axis (Y) should increment (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *new_err and *step_y contain the updated Bresenham state.
 * @post On any error return, *new_err and *step_y are unchanged.
 * @req{GFX_003}
 */
si32_error_t si32_gfx_bresenham_step_f(const si32_t err, const si32_t dx, const si32_t dy, si32_t* const new_err,
                                       si32_bool_t* const step_y);

/**
 * @brief Midpoint circle algorithm step: compute next pixel on the circle boundary.
 *
 * Increments y; if the midpoint decision parameter d > 0, also decrements x.
 * Updates d by 2*dy + 1 or 2*(dy - dx) + 1.
 *
 * @param[in]  x      Current X (starts at radius, decrements toward 0).
 * @param[in]  y      Current Y (starts at 0, increments).
 * @param[in]  d      Decision parameter.
 * @param[out] xo     Pointer to store updated X (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] yo     Pointer to store updated Y (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] d_next Pointer to store updated decision parameter (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *xo, *yo, *d_next contain the updated midpoint-circle state.
 * @post On any error return, *xo, *yo, *d_next are unchanged.
 * @req{GFX_004}
 */
si32_error_t si32_gfx_midpoint_circle_step_f(const si32_t x, const si32_t y, const si32_t d, si32_t* const xo,
                                             si32_t* const yo, si32_t* const d_next);

/**
 * @brief Edge function for triangle rasterization: (b-a) * (p-a).
 *        Positive when p is to the left of directed edge a->b.
 *
 * Computes 2D cross product using 64-bit arithmetic:
 * (bx - ax) * (py - ay) - (by - ay) * (px - ax).
 *
 * @param[in] ax Edge start X.
 * @param[in] ay Edge start Y.
 * @param[in] bx Edge end X.
 * @param[in] by Edge end Y.
 * @param[in] px Point X.
 * @param[in] py Point Y.
 * @return Signed edge function value.
 * @req{GFX_034}
 */
SI32_ATTR_CONST si32_t si32_gfx_edge_function_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by,
                                                const si32_t px, const si32_t py);

/**
 * @brief Compute barycentric weights (u, v, w) of point P relative to triangle ABC.
 *        u + v + w == twice the signed triangle area.
 *
 * Evaluates edge functions edge(B,C,P), edge(C,A,P), edge(A,B,P)
 * using 2D cross products.
 *
 * @param[in]  ax  Triangle vertex A X.
 * @param[in]  ay  Triangle vertex A Y.
 * @param[in]  bx  Triangle vertex B X.
 * @param[in]  by  Triangle vertex B Y.
 * @param[in]  cx  Triangle vertex C X.
 * @param[in]  cy  Triangle vertex C Y.
 * @param[in]  px  Point X.
 * @param[in]  py  Point Y.
 * @param[out] u   Pointer to store weight for vertex A (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] v   Pointer to store weight for vertex B (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] w   Pointer to store weight for vertex C (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO (degenerate triangle with zero area).
 * @post On success, *u, *v, *w contain the barycentric weights.
 * @post On any error return, *u, *v, *w are unchanged.
 * @req{GFX_005}
 */
si32_error_t si32_gfx_barycentric_f(const si32_t ax, const si32_t ay, const si32_t bx, const si32_t by, const si32_t cx,
                                    const si32_t cy, const si32_t px, const si32_t py, si32_t* const u, si32_t* const v,
                                    si32_t* const w);

/**
 * @brief Point-in-triangle test using edge functions (integer coordinates).
 *
 * Returns SI32_TRUE when all three edge functions have the same sign
 * (or are zero), indicating P lies inside or on the boundary of ABC.
 *
 * @param[in] ax Vertex A X.
 * @param[in] ay Vertex A Y.
 * @param[in] bx Vertex B X.
 * @param[in] by Vertex B Y.
 * @param[in] cx Vertex C X.
 * @param[in] cy Vertex C Y.
 * @param[in] px Point X.
 * @param[in] py Point Y.
 * @return SI32_TRUE if P is inside (or on the edge of) triangle ABC, SI32_FALSE otherwise.
 * @req{GFX_006}
 */
SI32_ATTR_CONST si32_bool_t si32_gfx_point_in_triangle_f(const si32_t ax, const si32_t ay, const si32_t bx,
                                                         const si32_t by, const si32_t cx, const si32_t cy,
                                                         const si32_t px, const si32_t py);

/* --- Transforms (Fixed-Point Q16) ---------------------------------------- */

/**
 * @brief Rotate 2D point (x, y) by an angle given as (sin, cos) in Q16.
 *
 * Computes xo = (x * cos_q16 - y * sin_q16) >> 16,
 *          yo = (x * sin_q16 + y * cos_q16) >> 16.
 *
 * @param[in]  x       X coordinate.
 * @param[in]  y       Y coordinate.
 * @param[in]  sin_q16 sin(angle) in Q16.
 * @param[in]  cos_q16 cos(angle) in Q16.
 * @param[out] xo      Pointer to store the rotated X (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] yo      Pointer to store the rotated Y (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *xo and *yo contain the rotated coordinates.
 * @post On any error return, *xo and *yo are unchanged.
 * @req{GFX_007}
 */
si32_error_t si32_gfx_rotate2d_q16_f(const si32_t x, const si32_t y, const si32_t sin_q16, const si32_t cos_q16,
                                     si32_t* const xo, si32_t* const yo);

/**
 * @brief Fixed-point perspective divide: result = (x << 16) / w.
 *
 * Divides x by the homogeneous coordinate w, returning a Q16 result.
 * @param[in]  x      Numerator (e.g. clip-space X or Z).
 * @param[in]  w      Homogeneous W component (if 0, SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the result in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains (x << 16) / w in Q16.
 * @post On any error return, *result is unchanged.
 * @req{GFX_008}
 */
si32_error_t si32_gfx_persp_divide_q16_f(const si32_t x, const si32_t w, si32_t* const result);

/**
 * @brief Linear fog factor in Q16: saturate((z - near) / (far - near)) in [0, 65536].
 *
 * Computes a linear fog blending factor based on depth:
 * factor = (far - depth) / (far - near), clamped to [0, 65536].
 *
 * @param[in]  z       Depth value.
 * @param[in]  near    Near fog distance.
 * @param[in]  far_    Far fog distance (must be > near).
 * @param[out] result  Pointer to store the fog factor in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO (far_ == near).
 * @post On success, *result contains the fog blending factor in Q16, clamped to [0, 65536].
 * @post On any error return, *result is unchanged.
 * @req{GFX_009}
 */
si32_error_t si32_gfx_fog_linear_q16_f(const si32_t z, const si32_t near, const si32_t far_, si32_t* const result);

/**
 * @brief Viewport transform: map NDC Q16 in [-65536, 65536] to pixel [0, size-1].
 *
 * Transforms a normalized device coordinate (Q16 in [-65536, 65536])
 * to pixel coordinates: pixel = (ndc + 65536) * size / 131072.
 *
 * @param[in]  ndc_q16  Normalized device coordinate in Q16.
 * @param[in]  size     Viewport size in pixels (> 0).
 * @param[out] pixel    Pointer to store the pixel coordinate (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *pixel contains the viewport pixel coordinate.
 * @post On any error return, *pixel is unchanged.
 * @req{GFX_010}
 */
si32_error_t si32_gfx_viewport_transform_f(const si32_t ndc_q16, const si32_t size, si32_t* const pixel);

/* --- Dithering ------------------------------------------------------------ */

/**
 * @brief Look up the Bayer 4*4 ordered dithering threshold at position (x, y).
 *
 * Indexes a static 4x4 lookup table using modulo-4 wrapped x and y
 * coordinates.
 *
 * @param[in] x Column index in the Bayer matrix (0-3, wraps modulo 4).
 * @param[in] y Row index in the Bayer matrix (0-3, wraps modulo 4).
 * @return Bayer threshold value in [0, 15].
 * @req{GFX_024}
 */
SI32_ATTR_CONST si32_t si32_gfx_bayer4_threshold_f(const si32_t x, const si32_t y);

/**
 * @brief Quantize a value to the nearest level and return the rounding error.
 *
 * Divides the [0, 255] range into (levels - 1) equal steps, snaps value
 * to the nearest step, and computes error = value - quantized.
 * @param[in]  value      Input value in [0, 255].
 * @param[in]  levels     Number of quantization levels (if < 2, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] quantized  Pointer to store the quantized output in [0, 255] (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] error      Pointer to store the quantization error (value - quantized; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT (levels < 2).
 * @post On success, *quantized and *error contain the quantized value and rounding error.
 * @post On any error return, *quantized and *error are unchanged.
 * @req{GFX_011}
 */
si32_error_t si32_gfx_dither_quantize_f(const si32_t value, const si32_t levels, si32_t* const quantized,
                                        si32_t* const error);

/* --- Scanline / Interpolation -------------------------------------------- */

/**
 * @brief Compute the per-pixel Q16 step for linearly interpolating an attribute
 *        across a scanline of @p width pixels from @p start to @p end.
 *
 * Returns ((end - start) << 16) / (width - 1).
 * @param[in]  start      Attribute value at the left edge.
 * @param[in]  end        Attribute value at the right edge.
 * @param[in]  width      Scanline width in pixels (if <= 1, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] step_q16   Pointer to store the step per pixel in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT (width <= 1).
 * @post On success, *step_q16 contains the per-pixel interpolation step in Q16.
 * @post On any error return, *step_q16 is unchanged.
 * @req{GFX_012}
 */
si32_error_t si32_gfx_scanline_interp_step_f(const si32_t start, const si32_t end, const si32_t width,
                                             si32_t* const step_q16);

/**
 * @brief Z-buffer depth test-and-update: if new_depth < *zbuf, update and return 1 (pass).
 *
 * Compares new_depth with *zbuf; if closer, updates buffer and returns 1,
 * else returns 0.  Returns 0 for NULL zbuf.
 *
 * @param[in,out] zbuf      Pointer to the depth-buffer entry.
 * @param[in]     new_depth Incoming fragment depth (lower = closer).
 * @return 1 if the depth test passes (buffer updated), 0 otherwise.  Returns 0 if zbuf is NULL.
 * @req{GFX_026}
 */
si32_t si32_gfx_zbuffer_test_update_f(si32_t* const zbuf, const si32_t new_depth);

/**
 * @brief Expand RGB565 to full ARGB8888 (alpha set to 255).
 *
 * Extracts 5-6-5 channel fields, scales each up by left-shifting
 * (r by 3, g by 2, b by 3), and sets alpha to 0xFF.
 *
 * @param[in] color RGB565 color value.
 * @return ARGB8888 color value.
 * @req{GFX_035}
 */
SI32_ATTR_CONST si32_t si32_gfx_rgb565_to_argb_f(const si32_t color);

/**
 * @brief Compress ARGB8888 to RGB565 (alpha channel is dropped).
 *
 * Extracts 8-bit RGB channels, quantizes to 5-6-5 by right-shifting
 * (r by 3, g by 2, b by 3), then packs.
 *
 * @param[in] argb ARGB8888 color value.
 * @return RGB565 color value.
 * @req{GFX_036}
 */
SI32_ATTR_CONST si32_t si32_gfx_argb_to_rgb565_f(const si32_t argb);

/**
 * @brief Per-channel 8-bit color multiply: (a_ch * b_ch) / 255.
 *
 * Extracts each RGB channel, multiplies corresponding channels, divides
 * by 255, and sets alpha to 0xFF.
 *
 * @param[in] a First ARGB8888 color.
 * @param[in] b Second ARGB8888 color.
 * @return Multiplied ARGB8888 color.
 * @req{GFX_027}
 */
SI32_ATTR_CONST si32_t si32_gfx_color_multiply_f(const si32_t a, const si32_t b);

/**
 * @brief Single step of the midpoint ellipse algorithm.
 *
 * Advances the current (x, y) boundary point and error term based on
 * the active region (1 = dy-dominant, 2 = dx-dominant).
 *
 * @param[in]  x          Current X position.
 * @param[in]  y          Current Y position.
 * @param[in]  rx         X radius.
 * @param[in]  ry         Y radius.
 * @param[in]  region     Current region (1 or 2).
 * @param[in]  err        Current error term.
 * @param[out] result_x   Pointer to store next X.
 * @param[out] result_y   Pointer to store next Y.
 * @param[out] result_err Pointer to store next error term.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result_x, *result_y, *result_err contain the updated midpoint-ellipse state.
 * @post On any error return, *result_x, *result_y, *result_err are unchanged.
 * @req{GFX_013}
 */
si32_error_t si32_gfx_midpoint_ellipse_step_f(const si32_t x, const si32_t y, const si32_t rx, const si32_t ry,
                                              const si32_t region, const si32_t err, si32_t* const result_x,
                                              si32_t* const result_y, si32_t* const result_err);

/**
 * @brief Compute Cohen-Sutherland outcode for line clipping.
 *
 * Builds a 4-bit outcode by testing the point against clip rectangle
 * bounds: LEFT=1, RIGHT=2, BOTTOM=4, TOP=8.
 *
 * @param[in] x    Point X coordinate.
 * @param[in] y    Point Y coordinate.
 * @param[in] xmin Clip rectangle minimum X.
 * @param[in] ymin Clip rectangle minimum Y.
 * @param[in] xmax Clip rectangle maximum X.
 * @param[in] ymax Clip rectangle maximum Y.
 * @return 4-bit outcode (bits: LEFT=1, RIGHT=2, BOTTOM=4, TOP=8).
 * @req{GFX_037}
 */
SI32_ATTR_CONST si32_t si32_gfx_cohen_sutherland_code_f(const si32_t x, const si32_t y, const si32_t xmin,
                                                        const si32_t ymin, const si32_t xmax, const si32_t ymax);

/**
 * @brief Invert RGB channels: 255 - ch (alpha is preserved).
 *
 * XORs the color with 0x00FFFFFF to flip all RGB bits while preserving
 * the alpha channel.
 *
 * @param[in] argb ARGB8888 color value.
 * @return Inverted ARGB8888 color.
 * @req{GFX_028}
 */
SI32_ATTR_CONST si32_t si32_gfx_color_invert_f(const si32_t argb);

/**
 * @brief Convert ARGB to grayscale ARGB (all RGB channels set to luma).
 *
 * Computes BT.601 luma via si32_gfx_argb_to_luma_f, then sets all RGB
 * channels to that value while preserving alpha.
 *
 * @param[in] argb ARGB8888 color value.
 * @return Grayscale ARGB8888 color (alpha preserved).
 * @req{GFX_029}
 */
SI32_ATTR_CONST si32_t si32_gfx_color_grayscale_f(const si32_t argb);

/**
 * @brief Additive color blend: per-channel min(a_ch + b_ch, 255).
 *
 * Extracts RGB channels from both colors, adds corresponding channels,
 * clamps each to 255, and sets alpha to 0xFF.
 *
 * @param[in] a First ARGB8888 color.
 * @param[in] b Second ARGB8888 color.
 * @return Additively blended ARGB8888 color.
 * @req{GFX_038}
 */
SI32_ATTR_CONST si32_t si32_gfx_additive_blend_f(const si32_t a, const si32_t b);

/** @} */

#endif /* SI32_GRAPHICS_H */
