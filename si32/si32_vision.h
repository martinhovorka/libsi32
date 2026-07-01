// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_vision.h
 * @brief Integer computer-vision primitives: convolution, thresholding, SSD, and histogram.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Integer image-processing primitives for machine-vision pipelines
 * running on fixed-point hardware.  This header provides operations to:
 *
 *  - step 3x3 spatial convolution kernels;
 *  - apply binary and adaptive thresholding;
 *  - compute Sobel gradient magnitude and direction;
 *  - accumulate and equalize image histograms;
 *  - step box-blur (mean) filters;
 *  - compute sum-of-squared-differences (SSD) and sum-of-absolute-
 *    differences (SAD) for template matching;
 *  - step morphological erosion and dilation (3x3);
 *  - step connected-component labeling via union-find.
 *
 * Each function processes one pixel or one kernel position at a time;
 * the caller manages the raster scan and output buffer.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_VISION_H
#define SI32_VISION_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup vision Computer Vision
 *  @brief Color space conversion, spatial filtering, gradient-based feature
 *         detection, block matching, histogram analysis, segmentation helpers,
 *         and structural similarity metrics.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_graphics.h
 *  @see si32_linalg.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                        | Effect                           | Detection                            | Mitigation                            |
 *  |-------------------------------------|----------------------------------|--------------------------------------|---------------------------------------|
 *  | Bounded-access violation (index, histogram bin, or union-find element out of range) | Incorrect output or missed update | Range check at entry              | Return SI32_ERROR_OUT_OF_RANGE        |
 *  | Convolution accumulator overflow                                                     | Clipped or wrapped pixel value    | 64-bit accumulator with saturation | Normalize after accumulation         |
 *  | NULL pointer passed                                                                  | No vision operation performed     | NULL check at entry                | Return SI32_ERROR_NULL_POINTER        |
 *  | Threshold produces all-zero output                                                   | Feature detection fails silently  | Histogram-based threshold validation | Caller verifies non-degenerate output |
 *  | Zero pixel count passed to Otsu normalization                                        | Division by zero                  | Denominator check at entry         | Return SI32_ERROR_DIVIDE_BY_ZERO      |
 *  | Zero denominator in SSIM luminance or contrast computation                           | Invalid similarity metric         | Denominator check at entry         | Return SI32_ERROR_DOMAIN              |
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
 *  - Integer width: CHAR_BIT == 8.
 *
 *  @{
 */
/* clang-format on */

/* --- Color Space ---------------------------------------------------------- */

/**
 * @brief Convert YCbCr BT.601 (0-255 range) to packed ARGB8888.
 *
 * Applies BT.601 YCbCr-to-RGB matrix in Q16 fixed-point arithmetic,
 * clamps each channel to [0, 255], and packs with alpha = 255.
 *
 * @param[in] y   Luma component (0-255).
 * @param[in] cb  Cb (blue-difference) chroma component (0-255, 128 = neutral).
 * @param[in] cr  Cr (red-difference) chroma component (0-255, 128 = neutral).
 * @return Packed ARGB8888 with alpha = 255, RGB clamped to [0, 255].
 * @req{VIS_001}
 */
SI32_ATTR_CONST si32_t si32_vis_ycbcr_to_argb_f(const si32_t y, const si32_t cb, const si32_t cr);

/**
 * @brief Extract the BT.601 luma (Y) channel from a packed ARGB8888 value.
 *
 * Extracts R, G, B channels and computes Y = (77*R + 150*G + 29*B) >> 8.
 *
 * @param[in] argb ARGB8888 color.
 * @return Y value in [0, 255].
 * @req{VIS_002}
 */
SI32_ATTR_CONST si32_t si32_vis_argb_to_y_f(const si32_t argb);

/**
 * @brief Extract approximate HSV saturation and value from ARGB8888.
 *        S = (max - min) * 255 / max;  V = max(R, G, B).
 *
 * Extracts R, G, B channels and computes saturation and value.
 * If max is zero (black), saturation is set to 0.
 *
 * @param[in]  argb       ARGB8888 color.
 * @param[out] saturation Pointer to store saturation (0-255).
 * @param[out] value      Pointer to store value/brightness (0-255).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_003}
 */
si32_error_t si32_vis_argb_to_sv_f(const si32_t argb, si32_t* const saturation, si32_t* const value);

/* --- Spatial Filtering ---------------------------------------------------- */

/**
 * @brief Sobel horizontal gradient kernel response (Gx) for a 3*2 pixel patch.
 *        Gx = (tr + 2*mr + br) - (tl + 2*ml + bl).
 *
 * Applies the Sobel horizontal convolution kernel to six neighboring
 * pixels to detect vertical edges.
 *
 * @param[in] tl Top-left pixel value.
 * @param[in] ml Middle-left pixel value.
 * @param[in] bl Bottom-left pixel value.
 * @param[in] tr Top-right pixel value.
 * @param[in] mr Middle-right pixel value.
 * @param[in] br Bottom-right pixel value.
 * @return Gx response.
 * @req{VIS_004}
 */
SI32_ATTR_CONST si32_t si32_vis_sobel_x_f(const si32_t tl, const si32_t ml, const si32_t bl, const si32_t tr,
                                          const si32_t mr, const si32_t br);

/**
 * @brief Sobel vertical gradient kernel response (Gy) for a 2*3 pixel patch.
 *        Gy = (bl + 2*bc + br) - (tl + 2*tc + tr).
 *
 * Applies the Sobel vertical convolution kernel to six neighboring
 * pixels to detect horizontal edges.
 *
 * @param[in] tl Top-left pixel value.
 * @param[in] tc Top-center pixel value.
 * @param[in] tr Top-right pixel value.
 * @param[in] bl Bottom-left pixel value.
 * @param[in] bc Bottom-center pixel value.
 * @param[in] br Bottom-right pixel value.
 * @return Gy response.
 * @req{VIS_005}
 */
SI32_ATTR_CONST si32_t si32_vis_sobel_y_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t bl,
                                          const si32_t bc, const si32_t br);

/**
 * @brief Gradient magnitude squared: Gx*Gx + Gy*Gy (avoids square root).
 *
 * Widens both gradients to 64-bit, computes sum of squares, and
 * clamps the result to INT32_MAX if it overflows.
 *
 * @param[in] gx Horizontal gradient.
 * @param[in] gy Vertical gradient.
 * @return Magnitude squared.
 * @req{VIS_006}
 */
SI32_ATTR_CONST si32_t si32_vis_gradient_mag_sq_f(const si32_t gx, const si32_t gy);

/**
 * @brief Laplacian response for a 3*3 cross-shaped kernel:
 *        L = top + left + right + bottom - 4*center.
 *
 * Evaluates the discrete Laplacian at a pixel using its four direct
 * neighbors. A strong positive or negative response indicates an edge or
 * blob feature in the image.
 *
 * @param[in] top    Top neighbor pixel.
 * @param[in] left   Left neighbor pixel.
 * @param[in] center Center pixel.
 * @param[in] right  Right neighbor pixel.
 * @param[in] bottom Bottom neighbor pixel.
 * @return Laplacian response.
 * @req{VIS_007}
 */
SI32_ATTR_CONST si32_t si32_vis_laplacian_f(const si32_t top, const si32_t left, const si32_t center,
                                            const si32_t right, const si32_t bottom);

/**
 * @brief Box filter sliding-window step: add one new column sum, remove one old.
 *
 * Computes sum + add_col - remove_col for incremental sliding-window
 * box filtering.
 *
 * @param[in]  sum        Current window sum.
 * @param[in]  add_col    Sum of pixels in the entering column.
 * @param[in]  remove_col Sum of pixels in the leaving column.
 * @param[out] result     Pointer to store the updated sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_008}
 */
si32_error_t si32_vis_box_filter_step_f(const si32_t sum, const si32_t add_col, const si32_t remove_col,
                                        si32_t* const result);

/**
 * @brief Bilinear interpolation of four neighboring pixel values.
 *
 * Interpolates horizontally along the top edge (tl-tr) and bottom
 * edge (bl-br) using tx_q16, then vertically between the two
 * results using ty_q16. All arithmetic uses 64-bit intermediates.
 *
 * @param[in]  tl      Top-left pixel value.
 * @param[in]  tr      Top-right pixel value.
 * @param[in]  bl      Bottom-left pixel value.
 * @param[in]  br      Bottom-right pixel value.
 * @param[in]  tx_q16  Horizontal fractional position in Q16 [0, 65536].
 * @param[in]  ty_q16  Vertical fractional position in Q16 [0, 65536].
 * @param[out] result  Pointer to store the interpolated value.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_009}
 */
si32_error_t si32_vis_bilinear_interp_f(const si32_t tl, const si32_t tr, const si32_t bl, const si32_t br,
                                        const si32_t tx_q16, const si32_t ty_q16, si32_t* const result);

/* --- Feature Detection ---------------------------------------------------- */

/**
 * @brief Census transform comparison: return 1 if neighbor < center, else 0.
 *
 * Returns SI32_TRUE when neighbor < center.
 *
 * @param[in] center Center pixel value.
 * @param[in] neighbor Neighboring pixel value.
 * @return SI32_TRUE if neighbor < center, SI32_FALSE otherwise.
 * @req{VIS_010}
 */
SI32_ATTR_CONST si32_bool_t si32_vis_census_bit_f(const si32_t center, const si32_t neighbor);

/**
 * @brief LBP (Local Binary Pattern) bit: return 1 if neighbor >= center, else 0.
 *
 * Returns SI32_TRUE when neighbor >= center.
 *
 * @param[in] center   Center pixel value.
 * @param[in] neighbor Neighboring pixel value.
 * @return SI32_TRUE if neighbor >= center, SI32_FALSE otherwise.
 * @req{VIS_011}
 */
SI32_ATTR_CONST si32_bool_t si32_vis_lbp_bit_f(const si32_t center, const si32_t neighbor);

/**
 * @brief Harris corner measure: R = det(M) - k * trace(M)^2.
 *        M = [[Ixx, Ixy], [Ixy, Iyy]] is the structure tensor.
 *
 * Computes det = Ixx*Iyy - Ixy*Ixy and trace = Ixx + Iyy using
 * 64-bit intermediates, then R = det - k * trace^2.
 *
 * @param[in]  ixx    Sum of Ix^2 in the window.
 * @param[in]  ixy    Sum of Ix*Iy in the window.
 * @param[in]  iyy    Sum of Iy^2 in the window.
 * @param[in]  k_q16  Harris sensitivity parameter k in Q16 (typically ~0.04-0.06).
 * @param[out] result Pointer to store the Harris response R.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_012}
 */
si32_error_t si32_vis_harris_measure_f(const si32_t ixx, const si32_t ixy, const si32_t iyy, const si32_t k_q16,
                                       si32_t* const result);

/**
 * @brief FAST corner detector pixel classification.
 *
 * Returns +1 if pixel > center + threshold, -1 if pixel < center - threshold,
 * 0 otherwise (inside the FAST non-corner band).
 *
 * @param[in] center    Center pixel intensity.
 * @param[in] pixel     Circle pixel intensity.
 * @param[in] threshold Brightness threshold.
 * @return  1 if pixel is brighter than center + threshold,
 *         -1 if pixel is darker than center - threshold,
 *          0 otherwise.
 * @req{VIS_013}
 */
SI32_ATTR_CONST si32_t si32_vis_fast_pixel_class_f(const si32_t center, const si32_t pixel, const si32_t threshold);

/* --- Block Matching ------------------------------------------------------- */

/**
 * @brief Sum of Absolute Differences accumulation step: result = acc + |a - b|.
 *
 * Adds the absolute difference of two pixel values to the running
 * SAD accumulator.
 *
 * @param[in]  acc    Current SAD accumulator.
 * @param[in]  a      First pixel value.
 * @param[in]  b      Second pixel value.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_014}
 */
si32_error_t si32_vis_sad_step_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Sum of Squared Differences accumulation step: result = acc + (a - b)^2.
 *
 * Computes acc + (a - b)^2 using a 64-bit intermediate to avoid overflow
 * during squaring.  The result is truncated to 32 bits without an overflow
 * check.
 *
 * @param[in]  acc    Current SSD accumulator.
 * @param[in]  a      First pixel value.
 * @param[in]  b      Second pixel value.
 * @param[out] result Pointer to store the updated accumulator.
 * @warning Large accumulations can silently wrap.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_015}
 */
si32_error_t si32_vis_ssd_step_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Normalized Cross-Correlation numerator step: result = acc + a * b.
 *
 * Accumulates the product of corresponding pixel values for the numerator of
 * the normalized cross-correlation metric. Process all overlapping pixels to
 * obtain the full NCC score.
 *
 * @param[in]  acc    Current NCC numerator accumulator.
 * @param[in]  a      First pixel value.
 * @param[in]  b      Second pixel value.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_016}
 */
si32_error_t si32_vis_ncc_step_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result);

/* --- Segmentation / Histogram -------------------------------------------- */

/**
 * @brief Increment a histogram bin in a flat 256-element array.
 *
 * Increments hist[index] by 1.
 *
 * @param[in,out] hist  Pointer to the first element of the histogram array (256 si32_t).
 * @param[in]     index Bin index (0-255).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (index > 255).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_017}
 */
si32_error_t si32_vis_histogram_increment_f(si32_t* const hist, const si32_t index);

/**
 * @brief Otsu inter-class variance step for threshold t.
 *
 * Computes the inter-class variance for threshold t from histogram
 * counts, class weights, and total intensity using Q16 fixed-point.
 *
 * @param[in]  t              Current threshold being evaluated.
 * @param[in]  hist_val       Histogram count at bin t.
 * @param[in]  total_pixels   Total number of pixels.
 * @param[in]  total_intensity Sum of all pixel intensities.
 * @param[in]  w0             Weight of class 0 (pixels < t).
 * @param[in]  w1             Weight of class 1 (pixels >= t).
 * @param[out] variance_q16   Pointer to store the inter-class variance in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_018}
 */
si32_error_t si32_vis_otsu_step_f(const si32_t t, const si32_t hist_val, const si32_t total_pixels,
                                  const si32_t total_intensity, const si32_t w0, const si32_t w1,
                                  si32_t* const variance_q16);

/**
 * @brief Union-Find find operation with path compression (connected components).
 *
 * Traverses the parent chain from x to the root. The root's parent
 * equals itself.
 *
 * @param[in,out] parent Pointer to the parent array (len elements).
 * @param[in]     len    Number of elements in the parent array.
 * @param[in]     x      Element to find the root of (0 .. len-1).
 * @param[out]    root   Pointer to store the root element index.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_DOMAIN.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_019}
 */
si32_error_t si32_vis_uf_find_f(const si32_t* const parent, const si32_t len, const si32_t x, si32_t* const root);

/**
 * @brief Union-Find union operation by rank (connected components).
 *
 * Finds the roots of x and y, then merges the trees by attaching
 * the smaller-rank root under the larger-rank root.
 *
 * @param[in,out] parent Pointer to the parent array (len elements).
 * @param[in,out] rank   Pointer to the rank array (len elements).
 * @param[in]     len    Number of elements.
 * @param[in]     x      First element (0 .. len-1).
 * @param[in]     y      Second element (0 .. len-1).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_020}
 */
si32_error_t si32_vis_uf_union_f(si32_t* const parent, si32_t* const rank, const si32_t len, const si32_t x,
                                 const si32_t y);

/* --- Structural Similarity (SSIM) ---------------------------------------- */

/**
 * @brief SSIM luminance component: (2*mu_x*mu_y + C1) / (mu_x^2 + mu_y^2 + C1) in Q16.
 *
 * Computes the luminance term of the SSIM index using 64-bit
 * intermediates for the products and division.
 *
 * @param[in]  mu_x     Mean of window X (Q16).
 * @param[in]  mu_y     Mean of window Y (Q16).
 * @param[in]  c1_q16   Stability constant C1 in Q16.
 * @param[out] result   Pointer to store the luminance SSIM component in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_021}
 */
si32_error_t si32_vis_ssim_luminance_q16_f(const si32_t mu_x, const si32_t mu_y, const si32_t c1_q16,
                                           si32_t* const result);

/**
 * @brief SSIM contrast component in Q16.
 *        cs = (2*sig_x*sig_y + C2) / (sig_x^2 + sig_y^2 + C2).
 *
 * Computes the contrast term of the SSIM index from the individual
 * standard deviations sig_x and sig_y using Q16 fixed-point arithmetic.
 * The @p sig_xy parameter is accepted for API symmetry but is not used
 * in this computation; the product sig_x * sig_y is computed internally
 * from @p sig_x and @p sig_y.
 *
 * @param[in]  sig_x    Standard deviation of X window (Q16).
 * @param[in]  sig_y    Standard deviation of Y window (Q16).
 * @param[in]  sig_xy   Cross-covariance of X and Y windows (Q16); accepted
 *                      for API symmetry but not used in this computation.
 * @param[in]  c2_q16   Stability constant C2 in Q16.
 * @param[in]  c3_q16   Stability constant C3 in Q16 (often C2/2).
 * @param[out] result   Pointer to store the contrast-structure component in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_022}
 */
si32_error_t si32_vis_ssim_contrast_q16_f(const si32_t sig_x, const si32_t sig_y, const si32_t sig_xy,
                                          const si32_t c2_q16, const si32_t c3_q16, si32_t* const result);

/**
 * @brief Scharr horizontal gradient (3x3 kernel, better rotation invariance than Sobel).
 *
 * Computes (3*tr + 10*mr + 3*br) - (3*tl + 10*ml + 3*bl) for
 * improved rotational isotropy over the Sobel operator.
 *
 * @param[in] tl Top-left pixel.
 * @param[in] tc Top-center pixel.
 * @param[in] tr Top-right pixel.
 * @param[in] ml Middle-left pixel.
 * @param[in] mr Middle-right pixel.
 * @param[in] bl Bottom-left pixel.
 * @param[in] bc Bottom-center pixel.
 * @param[in] br Bottom-right pixel.
 * @return Horizontal gradient value.
 * @req{VIS_023}
 */
SI32_ATTR_CONST si32_t si32_vis_scharr_x_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t ml,
                                           const si32_t mr, const si32_t bl, const si32_t bc, const si32_t br);

/**
 * @brief Scharr vertical gradient (3x3 kernel).
 *
 * Computes (3*bl + 10*bc + 3*br) - (3*tl + 10*tc + 3*tr) using
 * the Scharr coefficient weights.
 *
 * @param[in] tl Top-left pixel.
 * @param[in] tc Top-center pixel.
 * @param[in] tr Top-right pixel.
 * @param[in] bl Bottom-left pixel.
 * @param[in] bc Bottom-center pixel.
 * @param[in] br Bottom-right pixel.
 * @return Vertical gradient value.
 * @req{VIS_024}
 */
SI32_ATTR_CONST si32_t si32_vis_scharr_y_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t bl,
                                           const si32_t bc, const si32_t br);

/**
 * @brief Prewitt horizontal gradient (3x3 kernel).
 *
 * Computes (tr + mr + br) - (tl + ml + bl) using unit-weight
 * coefficients.
 *
 * @param[in] tl Top-left pixel.
 * @param[in] tc Top-center pixel.
 * @param[in] tr Top-right pixel.
 * @param[in] ml Middle-left pixel.
 * @param[in] mr Middle-right pixel.
 * @param[in] bl Bottom-left pixel.
 * @param[in] bc Bottom-center pixel.
 * @param[in] br Bottom-right pixel.
 * @return Horizontal gradient value.
 * @req{VIS_025}
 */
SI32_ATTR_CONST si32_t si32_vis_prewitt_x_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t ml,
                                            const si32_t mr, const si32_t bl, const si32_t bc, const si32_t br);

/**
 * @brief Prewitt vertical gradient (3x3 kernel).
 *
 * Computes (bl + bc + br) - (tl + tc + tr) using unit-weight
 * coefficients.
 *
 * @param[in] tl Top-left pixel.
 * @param[in] tc Top-center pixel.
 * @param[in] tr Top-right pixel.
 * @param[in] bl Bottom-left pixel.
 * @param[in] bc Bottom-center pixel.
 * @param[in] br Bottom-right pixel.
 * @return Vertical gradient value.
 * @req{VIS_026}
 */
SI32_ATTR_CONST si32_t si32_vis_prewitt_y_f(const si32_t tl, const si32_t tc, const si32_t tr, const si32_t bl,
                                            const si32_t bc, const si32_t br);

/**
 * @brief 4-connected morphological erosion: min(center, n0, n1, n2, n3).
 *
 * Returns the minimum of the center pixel and its four cardinal
 * neighbors, shrinking bright regions.
 *
 * @param[in] center Center pixel.
 * @param[in] n0     First neighbor.
 * @param[in] n1     Second neighbor.
 * @param[in] n2     Third neighbor.
 * @param[in] n3     Fourth neighbor.
 * @return Eroded pixel value.
 * @req{VIS_027}
 */
SI32_ATTR_CONST si32_t si32_vis_erosion_step_f(const si32_t center, const si32_t n0, const si32_t n1, const si32_t n2,
                                               const si32_t n3);

/**
 * @brief 4-connected morphological dilation: max(center, n0, n1, n2, n3).
 *
 * Returns the maximum of the center pixel and its four cardinal
 * neighbors, expanding bright regions.
 *
 * @param[in] center Center pixel.
 * @param[in] n0     First neighbor.
 * @param[in] n1     Second neighbor.
 * @param[in] n2     Third neighbor.
 * @param[in] n3     Fourth neighbor.
 * @return Dilated pixel value.
 * @req{VIS_028}
 */
SI32_ATTR_CONST si32_t si32_vis_dilation_step_f(const si32_t center, const si32_t n0, const si32_t n1, const si32_t n2,
                                                const si32_t n3);

/**
 * @brief Integral image (summed area table) update step.
 *
 * Computes above + left - above_left + current (inclusion-exclusion).
 *
 * @param[in]  above      Value from row above.
 * @param[in]  left       Value from column to the left.
 * @param[in]  above_left Value from diagonal (above and left).
 * @param[in]  current    Current pixel value.
 * @param[out] result     Pointer to store the integral image value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_029}
 */
si32_error_t si32_vis_integral_image_step_f(const si32_t above, const si32_t left, const si32_t above_left,
                                            const si32_t current, si32_t* const result);

/**
 * @brief 1D non-maximum suppression: true if curr > prev and curr > next.
 *
 * Returns SI32_TRUE when curr is strictly greater than both neighbors.
 *
 * @param[in] prev Previous value.
 * @param[in] curr Current value.
 * @param[in] next Next value.
 * @return SI32_TRUE if curr is a local maximum, SI32_FALSE otherwise.
 * @req{VIS_030}
 */
SI32_ATTR_CONST si32_bool_t si32_vis_nms_1d_f(const si32_t prev, const si32_t curr, const si32_t next);

/**
 * @brief Extract HSV hue from ARGB color (0-360 scaled).
 *
 * Extracts R, G, B channels and computes the hue angle using
 * piecewise-linear mapping over the dominant channel.
 *
 * @param[in]  argb   ARGB8888 color value.
 * @param[out] result Pointer to store the hue (0-360).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_031}
 */
si32_error_t si32_vis_argb_to_hsv_h_f(const si32_t argb, si32_t* const result);

/**
 * @brief Adaptive thresholding: 255 if pixel > local_mean - c, else 0.
 *
 * Binarizes a pixel against its local neighborhood mean minus a
 * user-supplied constant, producing 255 (foreground) or 0 (background).
 *
 * @param[in] pixel      Pixel intensity.
 * @param[in] local_mean Local neighborhood mean.
 * @param[in] c          Constant subtracted from mean.
 * @return 255 or 0.
 * @req{VIS_032}
 */
SI32_ATTR_CONST si32_t si32_vis_adaptive_threshold_step_f(const si32_t pixel, const si32_t local_mean, const si32_t c);

/**
 * @brief 3*3 non-maximum suppression decision.
 *
 * Tests whether the center element of a 9-sample row-major window
 * is strictly greater than all 8 neighbors.
 *
 * @param[in]  window9  Pointer to 9 samples in row-major order.
 * @param[out] result   Pointer to store whether center is the local maximum.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_033}
 */
si32_error_t si32_vis_nms_3x3_f(const si32_t* const window9, si32_bool_t* const result);

/**
 * @brief Quantize an edge direction into a small orientation bin.
 *
 * Maps the gradient vector (gx, gy) to a discrete orientation bin
 * using octant classification.
 *
 * @param[in]  gx      Horizontal gradient.
 * @param[in]  gy      Vertical gradient.
 * @param[out] result  Pointer to store direction bin.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_034}
 */
si32_error_t si32_vis_edge_direction_bin_f(const si32_t gx, const si32_t gy, si32_t* const result);

/**
 * @brief Classify a Canny threshold state from magnitude and dual thresholds.
 *
 * Returns 0 if magnitude < low, 2 if magnitude >= high, 1 otherwise.
 *
 * @param[in]  magnitude  Gradient magnitude.
 * @param[in]  low        Low threshold.
 * @param[in]  high       High threshold.
 * @param[out] result     Pointer to store classification (0/1/2).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_035}
 */
si32_error_t si32_vis_canny_threshold_pair_f(const si32_t magnitude, const si32_t low, const si32_t high,
                                             si32_t* const result);

/**
 * @brief Compute Hough-transform rho coordinate in Q16.
 *
 * Computes rho = x * cos(theta) + y * sin(theta) in Q16 fixed-point.
 *
 * @param[in]  x           Point x coordinate.
 * @param[in]  y           Point y coordinate.
 * @param[in]  theta_q16   Angle in Q16.
 * @param[out] result_q16  Pointer to store rho in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_036}
 */
si32_error_t si32_vis_hough_rho_q16_f(const si32_t x, const si32_t y, const si32_t theta_q16, si32_t* const result_q16);

/**
 * @brief 2* downsampling step over a 2*2 block.
 *
 * Averages four pixel values: (a + b + c + d + 2) / 4.
 *
 * @param[in]  a       Top-left sample.
 * @param[in]  b       Top-right sample.
 * @param[in]  c       Bottom-left sample.
 * @param[in]  d       Bottom-right sample.
 * @param[out] result  Pointer to store downsampled output.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_037}
 */
si32_error_t si32_vis_pyramid_down2_step_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d,
                                           si32_t* const result);

/**
 * @brief Compute integral-image box sum from corner samples.
 *
 * Computes br - tr - bl + tl (inclusion-exclusion on the integral image).
 *
 * @param[in]  tl      Integral value at top-left corner.
 * @param[in]  tr      Integral value at top-right corner.
 * @param[in]  bl      Integral value at bottom-left corner.
 * @param[in]  br      Integral value at bottom-right corner.
 * @param[out] result  Pointer to store box sum.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_038}
 */
si32_error_t si32_vis_integral_box_sum_f(const si32_t tl, const si32_t tr, const si32_t bl, const si32_t br,
                                         si32_t* const result);

/**
 * @brief Expand a connected-component bounding box with one pixel coordinate.
 *
 * Updates min_x, min_y, max_x, max_y to include the point (x, y).
 *
 * @param[in]     x       Pixel x coordinate.
 * @param[in]     y       Pixel y coordinate.
 * @param[in,out] min_x   Pointer to running minimum x.
 * @param[in,out] min_y   Pointer to running minimum y.
 * @param[in,out] max_x   Pointer to running maximum x.
 * @param[in,out] max_y   Pointer to running maximum y.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_039}
 */
si32_error_t si32_vis_connected_component_bbox_step_f(const si32_t x, const si32_t y, si32_t* const min_x,
                                                      si32_t* const min_y, si32_t* const max_x, si32_t* const max_y);

/**
 * @brief Increment connected-component area when a pixel is set.
 *
 * Adds 1 to area if pixel_on is SI32_TRUE, otherwise leaves it unchanged.
 *
 * @param[in]  area      Current area.
 * @param[in]  pixel_on  Whether current pixel belongs to component.
 * @param[out] result    Pointer to store updated area.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{VIS_040}
 */
si32_error_t si32_vis_connected_component_area_step_f(const si32_t area, const si32_bool_t pixel_on,
                                                      si32_t* const result);

/**
 * @brief Threshold an ARGB color directly in HSV space.
 *
 * Extracts H, S, V from the ARGB value and returns SI32_TRUE when
 * h_min <= H <= h_max, S >= s_min, and V >= v_min.
 *
 * @param[in] argb   Input ARGB color.
 * @param[in] h_min  Minimum hue.
 * @param[in] h_max  Maximum hue.
 * @param[in] s_min  Minimum saturation.
 * @param[in] v_min  Minimum value/brightness.
 * @return SI32_TRUE if the color passes the threshold, SI32_FALSE otherwise.
 * @req{VIS_041}
 */
SI32_ATTR_CONST si32_bool_t si32_vis_color_threshold_hsv_f(const si32_t argb, const si32_t h_min, const si32_t h_max,
                                                           const si32_t s_min, const si32_t v_min);

/**
 * @brief Compute 8-neighbor LBP code from a center pixel.
 *
 * Compares each of 8 neighbors against the center value and sets
 * the corresponding bit (0..7) if the neighbor is >= center.
 *
 * @param[in] center Center pixel value.
 * @param[in] n0     Neighbor 0.
 * @param[in] n1     Neighbor 1.
 * @param[in] n2     Neighbor 2.
 * @param[in] n3     Neighbor 3.
 * @param[in] n4     Neighbor 4.
 * @param[in] n5     Neighbor 5.
 * @param[in] n6     Neighbor 6.
 * @param[in] n7     Neighbor 7.
 * @return 8-bit LBP code in the low byte.
 * @req{VIS_042}
 */
SI32_ATTR_CONST si32_t si32_vis_lbp_code8_f(const si32_t center, const si32_t n0, const si32_t n1, const si32_t n2,
                                            const si32_t n3, const si32_t n4, const si32_t n5, const si32_t n6,
                                            const si32_t n7);

/** @} */

#endif /* SI32_VISION_H */
