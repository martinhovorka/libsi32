// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_ml.h
 * @brief Integer machine-learning primitives: activation functions, quantisation, and dot product.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Quantized integer primitives for deploying neural network inference
 * on fixed-point hardware.  This header provides operations to:
 *
 *  - evaluate activation functions: ReLU, leaky ReLU, clipped ReLU,
 *    hard sigmoid, hard tanh, ELU, Swish, GELU, Mish, SELU, PReLU,
 *    softplus, and piecewise-linear sigmoid/tanh approximations;
 *  - quantize, dequantize, and requantize between INT8/INT32 and Q16;
 *  - perform INT8 multiply-accumulate and 4-element dot products;
 *  - compute argmax (2/3/4-way), running max/average pooling steps;
 *  - accumulate L1, L2, cosine-similarity, Manhattan, and Hamming norms;
 *  - step batch normalization, layer normalization, and softmax;
 *  - accumulate attention scores and apply attention masks;
 *  - compute Huber, MSE, and MAE loss terms;
 *  - maintain sorted top-k buffers and clip gradients;
 *  - step convolution and depthwise MAC kernels.
 *
 * All operations use integer or Q16 arithmetic; no floating-point
 * is required.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ML_H
#define SI32_ML_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup ml Machine Learning / Neural Networks
 *  @brief Activation functions, quantization helpers, pooling and reduction
 *         primitives, normalization steps, and attention building blocks.
 *         All continuous-domain values are represented as Q16 fixed-point unless
 *         otherwise noted.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_linalg.h
 *  @see si32_stats.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                     | Effect                           | Detection                            | Mitigation                       |
 *  |----------------------------------|----------------------------------|--------------------------------------|----------------------------------|
 *  | Activation function overflow     | Neuron output wraps or saturates | Saturating arithmetic for activation | Clamp to representable range     |
 *  | Quantization scale factor zero   | Division by zero                 | Scale != 0 check at entry            | Return SI32_ERROR_DIVIDE_BY_ZERO |
 *  | NULL pointer passed              | No inference result written      | NULL check at entry                  | Return SI32_ERROR_NULL_POINTER   |
 *  | Dot-product accumulator overflow | Incorrect weighted sum           | 64-bit accumulator with check        | Return SI32_ERROR_OVERFLOW       |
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
 *  - Character width: CHAR_BIT == 8; the int8_dot4_f function packs four int8 lanes using 8-bit shifts.
 *
 *  @{
 */
/* clang-format on */

/* --- Activation Functions ------------------------------------------------ */

/**
 * @brief ReLU activation: max(0, x).
 *
 * Returns x if positive, otherwise returns 0.
 *
 * @param[in] x Input value.
 * @return max(0, x).
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_relu_f(const si32_t x);

/**
 * @brief Leaky ReLU activation: x >= 0 ? x : (alpha_q16 * x) >> 16.
 *
 * Returns x for non-negative input; for negative input, scales by alpha
 * via 64-bit multiply and floor division: (alpha_q16 * x) / 65536.
 *
 * @param[in] x         Input value.
 * @param[in] alpha_q16 Negative-slope coefficient in Q16 (e.g. 655 ~= 0.01).
 * @return Leaky ReLU output.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_leaky_relu_q16_f(const si32_t x, const si32_t alpha_q16);

/**
 * @brief Clipped ReLU activation: clamp(x, 0, cap).
 *
 * Clamps x to [0, cap] via two sequential comparisons.
 *
 * @param[in] x   Input value.
 * @param[in] cap Upper clamp limit (>= 0).
 * @return Clipped ReLU output in [0, cap].
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_clipped_relu_f(const si32_t x, const si32_t cap);

/**
 * @brief Hard sigmoid activation: clamp((x + 3) / 6, 0, 1) represented in Q16.
 *
 * Computes ((x + 196608) * 10923) / 65536, clamped to [0, 65536],
 * approximating (x + 3) / 6 in Q16 fixed-point.
 *
 * @param[in] x_q16 Input value in Q16.
 * @return Hard sigmoid output in Q16, range [0, 65536].
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_hard_sigmoid_q16_f(const si32_t x_q16);

/**
 * @brief Hard tanh activation: clamp(x, -1, 1) represented in Q16.
 *
 * Clamps the Q16 input to [-65536, 65536] via pair of comparisons.
 *
 * @param[in] x_q16 Input value in Q16.
 * @return Hard tanh output in Q16, range [-65536, 65536].
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_hard_tanh_q16_f(const si32_t x_q16);

/**
 * @brief Piecewise-linear sigmoid approximation in Q16.
 *
 * Computes (x >> 2) + 32768, clamped to [0, 65536], approximating
 * the sigmoid curve with a linear segment.
 *
 * @param[in] x_q16 Input value in Q16.
 * @return Approximate sigmoid(x) in Q16, range (0, 65536).
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_sigmoid_approx_q16_f(const si32_t x_q16);

/**
 * @brief Piecewise-linear tanh approximation in Q16.
 *
 * Computes x / 2, clamped to [-65536, 65536], approximating the
 * tanh curve with a linear segment.
 *
 * @param[in] x_q16 Input value in Q16.
 * @return Approximate tanh(x) in Q16, range (-65536, 65536).
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_tanh_approx_q16_f(const si32_t x_q16);

/**
 * @brief Softplus approximation: log(1 + exp(x)) in Q16.
 *
 * For |x| > 4 in Q16, saturates to x or 0; otherwise uses an
 * exponential approximation with correction term.
 *
 * @param[in] x_q16 Input value in Q16.
 * @return Approximate softplus(x) in Q16.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_softplus_approx_q16_f(const si32_t x_q16);

/**
 * @brief ELU activation approximation: x >= 0 ? x : alpha*(exp(x)-1) in Q16.
 *
 * For non-negative input, returns x directly; for negative input,
 * approximates exp(x) via second-order Taylor series (1 + x + x^2/2)
 * using 64-bit arithmetic.
 *
 * @param[in] x_q16     Input value in Q16.
 * @param[in] alpha_q16 ELU alpha parameter in Q16.
 * @return Approximate ELU(x) in Q16.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_elu_approx_q16_f(const si32_t x_q16, const si32_t alpha_q16);

/**
 * @brief Swish activation approximation: x * sigmoid(x) in Q16.
 *
 * Computes the piecewise-linear sigmoid approximation, then multiplies
 * by x in Q16 via 64-bit intermediate.
 *
 * @param[in] x_q16 Input value in Q16.
 * @return Approximate swish(x) in Q16.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_swish_approx_q16_f(const si32_t x_q16);

/* --- Quantization --------------------------------------------------------- */

/**
 * @brief Uniform quantize: result = round(value / scale_q16) + zero_point.
 *
 * Computes (value * 65536 / scale_q16) + zero_point via 64-bit arithmetic.
 *
 * @param[in]  value       Input value.
 * @param[in]  scale_q16   Scale factor in Q16.
 * @param[in]  zero_point  Zero point offset.
 * @param[out] result      Pointer to store the quantized value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_quantize_f(const si32_t value, const si32_t scale_q16, const si32_t zero_point,
                                si32_t* const result);

/**
 * @brief Dequantize: result = (q - zero_point) * scale_q16 >> 16.
 *
 * Subtracts zero_point, multiplies by scale_q16, and divides by 65536.
 *
 * @param[in]  q           Quantized value.
 * @param[in]  scale_q16   Scale factor in Q16.
 * @param[in]  zero_point  Zero point offset.
 * @param[out] result      Pointer to store the dequantized value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_002}
 */
si32_error_t si32_ml_dequantize_f(const si32_t q, const si32_t scale_q16, const si32_t zero_point,
                                  si32_t* const result);

/**
 * @brief Requantize from one (scale, zero_point) to another in a single step.
 *
 * Dequantizes with in_scale_q16/in_zp, then re-quantizes with
 * out_scale_q16/out_zp via 64-bit intermediate arithmetic.
 *
 * @param[in]  q            Input quantized value.
 * @param[in]  in_scale_q16 Input scale factor in Q16.
 * @param[in]  in_zp        Input zero point.
 * @param[in]  out_scale_q16 Output scale factor in Q16.
 * @param[in]  out_zp       Output zero point.
 * @param[out] result       Pointer to store the requantized value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_003}
 */
si32_error_t si32_ml_requantize_f(const si32_t q, const si32_t in_scale_q16, const si32_t in_zp,
                                  const si32_t out_scale_q16, const si32_t out_zp, si32_t* const result);

/**
 * @brief INT8 saturating multiply-accumulate: result = acc + a * b.
 *        Inputs a and b must be in the INT8 range [-128, 127].
 *
 * Multiplies two 8-bit quantized values and adds the product to the
 * accumulator with saturation to prevent overflow. This is the core
 * operation for quantized neural-network inference.
 *
 * @param[in]  acc    Accumulator value.
 * @param[in]  a      First factor (clamped to [-128, 127]).
 * @param[in]  b      Second factor (clamped to [-128, 127]).
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_004}
 */
si32_error_t si32_ml_int8_mac_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief INT8 4-element dot product: sum of four signed 8-bit products.
 *        a_packed and b_packed each hold four INT8 values in bytes 0-3.
 *
 * Extracts four signed bytes from each packed word, multiplies pairwise,
 * and sums the four products.
 *
 * @param[in] a_packed Four INT8 values packed in a 32-bit word.
 * @param[in] b_packed Four INT8 values packed in a 32-bit word.
 * @return Dot product (sum of four signed 8-bit multiplications).
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_int8_dot4_f(const si32_t a_packed, const si32_t b_packed);

/* --- Pooling / Reduction -------------------------------------------------- */

/**
 * @brief Argmax of two values: return 0 if a >= b, else 1.
 *
 * Returns 0 if a >= b, else 1 via single comparison.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return 0 if a is the maximum, 1 if b is the maximum.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_argmax2_f(const si32_t a, const si32_t b);

/**
 * @brief Running maximum update (global max pooling step).
 *
 * Returns max(current_max, value) via single comparison.
 *
 * @param[in] current_max Current maximum value.
 * @param[in] value       New candidate value.
 * @return Updated maximum.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_pool_max_step_f(const si32_t current_max, const si32_t value);

/**
 * @brief Running average update step for global average pooling.
 *
 * Computes (acc * (count - 1) + value) / count via 64-bit intermediate.
 *
 * @param[in]  acc    Current running average.
 * @param[in]  value  New value to add.
 * @param[in]  count  Total count of elements added so far (after this one).
 * @param[out] result Pointer to store the updated average.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_pool_avg_step_f(const si32_t acc, const si32_t value, const si32_t count, si32_t* const result);

/**
 * @brief L1 norm accumulation step: result = acc + |x|.
 *
 * Adds the absolute value of x to acc using 64-bit widening.
 * Returns SI32_ERROR_OVERFLOW if the result exceeds INT32_MAX.
 *
 * @param[in]  acc    Current L1 accumulator.
 * @param[in]  x      Input value.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_l1_step_f(const si32_t acc, const si32_t x, si32_t* const result);

/**
 * @brief L2 norm squared accumulation step: result = acc + x*x.
 *
 * Adds x*x to acc using 64-bit widening. Returns SI32_ERROR_OVERFLOW
 * if the result exceeds INT32_MAX.
 *
 * @param[in]  acc    Current sum-of-squares accumulator.
 * @param[in]  x      Input value.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_l2_sq_step_f(const si32_t acc, const si32_t x, si32_t* const result);

/**
 * @brief Cosine similarity dot-product accumulation step in Q16: result = acc + a*b (Q16).
 *
 * Accumulates a * b / 65536 into acc using 64-bit widening.
 * Returns SI32_ERROR_OVERFLOW if the result exceeds INT32_MAX.
 *
 * @param[in]  acc    Current dot-product accumulator (Q16).
 * @param[in]  a      First value (Q16).
 * @param[in]  b      Second value (Q16).
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_cosine_dot_step_q16_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result);

/* --- Normalization --------------------------------------------------------- */

/**
 * @brief Batch normalization step: out = (x - mean) * inv_std * gamma + beta (Q16).
 *
 * Computes ((x - mean) * inv_std_q16 / 65536) * gamma_q16 / 65536 + beta_q16.
 * Returns SI32_ERROR_OVERFLOW if the intermediate value exceeds 32-bit range.
 *
 * @param[in]  x           Input activation (Q16).
 * @param[in]  mean        Batch mean (Q16).
 * @param[in]  inv_std_q16 Inverse standard deviation in Q16.
 * @param[in]  gamma_q16   Scale parameter in Q16.
 * @param[in]  beta_q16    Shift parameter in Q16.
 * @param[out] result      Pointer to store the normalized output (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_batchnorm_q16_f(const si32_t x, const si32_t mean, const si32_t inv_std_q16,
                                     const si32_t gamma_q16, const si32_t beta_q16, si32_t* const result);

/**
 * @brief Layer norm running variance accumulation step: result = acc + (x - mean)^2.
 *
 * Squares (x - mean) in 64-bit unsigned arithmetic, scales down by 65536,
 * and adds to acc. Returns SI32_ERROR_OVERFLOW if the sum exceeds INT32_MAX.
 *
 * @param[in]  acc    Current variance accumulator.
 * @param[in]  x      Current element.
 * @param[in]  mean   Layer mean.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_layernorm_var_step_f(const si32_t acc, const si32_t x, const si32_t mean, si32_t* const result);

/* --- Softmax (Log Domain) ------------------------------------------------- */

/**
 * @brief Log-sum-exp max-tracking step for numerically stable integer softmax.
 *        Returns max(current_max, new_val).
 *
 * Returns max(current_max, new_val) via single comparison for
 * numerically stable softmax computation.
 *
 * @param[in] current_max Running maximum so far.
 * @param[in] new_val     New candidate value.
 * @return Updated maximum.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_logsumexp_step_f(const si32_t current_max, const si32_t new_val);

/* --- Distance ------------------------------------------------------------- */

/**
 * @brief Manhattan distance accumulation step: result = acc + |a - b|.
 *
 * Computes |a - b| via 64-bit widening and adds to acc. Returns
 * SI32_ERROR_OVERFLOW if the sum exceeds INT32_MAX.
 *
 * @param[in]  acc    Current accumulator.
 * @param[in]  a      First value.
 * @param[in]  b      Second value.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_manhattan_step_f(const si32_t acc, const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Hamming distance step for binary embeddings (bitwise): acc += popcount(a ^ b).
 *
 * Accumulates the Hamming distance between two binary-packed feature vectors
 * by XOR-ing corresponding words and counting the differing bits. Process
 * all word pairs to obtain the total Hamming distance.
 *
 * @param[in] acc Current Hamming distance accumulator.
 * @param[in] a   First packed binary word.
 * @param[in] b   Second packed binary word.
 * @return Updated accumulator.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_hamming_embed_step_f(const si32_t acc, const si32_t a, const si32_t b);

/* --- Attention / Transformer ---------------------------------------------- */

/**
 * @brief Scaled dot-product attention accumulation step:
 *        result = acc + q * k * inv_sqrt_d (Q16).
 *
 * Accumulates (q * k / 65536) * inv_sqrt_d_q16 / 65536 into acc.
 *
 * @param[in]  acc             Current score accumulator.
 * @param[in]  q               Query element (Q16).
 * @param[in]  k               Key element (Q16).
 * @param[in]  inv_sqrt_d_q16  1/sqrt(d_k) in Q16.
 * @param[out] result          Pointer to store the updated score.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_attention_dot_step_f(const si32_t acc, const si32_t q, const si32_t k, const si32_t inv_sqrt_d_q16,
                                          si32_t* const result);

/**
 * @brief Sinusoidal positional encoding value for position @p pos and dimension @p dim.
 *        Uses integer approximation; result is in Q16.
 *
 * Computes sin (even dim) or cos (odd dim) of an angle derived from
 * pos / 10000^(2i/d_model) using piecewise-linear integer sin/cos.
 *
 * @param[in]  pos     Token position (>= 0).
 * @param[in]  dim     Embedding dimension index (0 .. d_model-1).
 * @param[in]  d_model Total embedding dimensionality (> 0, even).
 * @param[out] result  Pointer to store the encoding value in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (pos < 0),
 *         or SI32_ERROR_INVALID_ARGUMENT (d_model <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_pos_encoding_q16_f(const si32_t pos, const si32_t dim, const si32_t d_model, si32_t* const result);

/**
 * @brief GELU activation approximation in Q16.
 *
 * Approximates x * 0.5 * (1 + tanh(sqrt(2/pi) * (x + 0.044715 * x^3)))
 * with cube computed via cascaded Q16 multiplications.
 *
 * @param[in] x_q16 Input in Q16.
 * @return GELU output in Q16.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_gelu_approx_q16_f(const si32_t x_q16);

/**
 * @brief Mish activation approximation in Q16: x * tanh(softplus(x)).
 *
 * Computes softplus(x) via the piecewise approximation, clamps the
 * tanh result to Q16 unity, then multiplies by x.
 *
 * @param[in] x_q16 Input in Q16.
 * @return Mish output in Q16.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_mish_approx_q16_f(const si32_t x_q16);

/**
 * @brief SELU activation in Q16 (self-normalizing networks).
 *
 * For non-negative input, returns scale * x / 65536; for negative input,
 * uses Taylor series exp(x) approximation scaled by alpha and lambda.
 *
 * @param[in] x_q16 Input in Q16.
 * @return SELU output in Q16.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_selu_approx_q16_f(const si32_t x_q16);

/**
 * @brief PReLU with per-channel learnable slope in Q16.
 *
 * Returns x for non-negative input; for negative input, scales by
 * slope_q16 via floor division: (slope_q16 * x) / 65536.
 *
 * @param[in] x_q16     Input in Q16.
 * @param[in] slope_q16 Negative slope in Q16.
 * @return PReLU output in Q16.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_prelu_q16_f(const si32_t x_q16, const si32_t slope_q16);

/**
 * @brief Huber loss accumulation step (robust regression).
 *
 * If |pred - target| <= delta: adds d^2/2 to acc (quadratic zone).
 * Otherwise: adds delta * |d| - delta^2/2 to acc (linear zone).
 *
 * @param[in]  acc    Current loss accumulator.
 * @param[in]  pred   Predicted value.
 * @param[in]  target Target value.
 * @param[in]  delta  Huber delta threshold.
 * @param[out] result Pointer to store updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_huber_loss_step_f(const si32_t acc, const si32_t pred, const si32_t target, const si32_t delta,
                                       si32_t* const result);

/**
 * @brief Mean squared error loss accumulation step.
 *
 * Squares (pred - target) in unsigned 64-bit, scales down by 65536, and
 * adds to acc. Returns SI32_ERROR_OVERFLOW if the sum exceeds INT32_MAX.
 *
 * @param[in]  acc    Current loss accumulator.
 * @param[in]  pred   Predicted value.
 * @param[in]  target Target value.
 * @param[out] result Pointer to store updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_mse_loss_step_f(const si32_t acc, const si32_t pred, const si32_t target, si32_t* const result);

/**
 * @brief Mean absolute error loss accumulation step.
 *
 * Adds |pred - target| to acc via 64-bit intermediate.
 *
 * @param[in]  acc    Current loss accumulator.
 * @param[in]  pred   Predicted value.
 * @param[in]  target Target value.
 * @param[out] result Pointer to store updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_mae_loss_step_f(const si32_t acc, const si32_t pred, const si32_t target, si32_t* const result);

/**
 * @brief Insert a value into a sorted top-k buffer.
 *
 * If value exceeds arr[k-1], replaces it and bubble-sorts upward
 * (insertion sort) to maintain descending order.
 *
 * @param[in,out] arr   Sorted buffer of k elements (descending).
 * @param[in]     k     Buffer capacity.
 * @param[in]     value Value to insert.
 * @note Complexity: O(k); insertion-sort loop runs up to k-1 iterations.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, arr[] is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_topk_insert_f(si32_t* const arr, const si32_t k, const si32_t value);

/**
 * @brief Min-max normalization to Q16 range [0, 65536].
 *
 * Performs min-max normalization: result = (value - min) * 65536 / (max - min),
 * mapping the input to the Q16 range [0, 65536].
 *
 * @param[in]  value  Input value.
 * @param[in]  min    Range minimum.
 * @param[in]  max    Range maximum.
 * @param[out] result Pointer to store the normalized value in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO (max == min),
 *         or SI32_ERROR_DOMAIN (max < min).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_minmax_normalize_q16_f(const si32_t value, const si32_t min, const si32_t max,
                                            si32_t* const result);

/**
 * @brief Argmax of three values: returns 0, 1, or 2.
 *
 * Compares three values via sequential comparisons and returns the
 * index of the largest.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @return Index (0, 1, or 2) of the largest value.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_argmax3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Argmax of four values: returns 0, 1, 2, or 3.
 *
 * Compares four values via sequential comparisons and returns the
 * index of the largest.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @param[in] d Fourth value.
 * @return Index (0, 1, 2, or 3) of the largest value.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_argmax4_f(const si32_t a, const si32_t b, const si32_t c, const si32_t d);

/**
 * @brief Clip gradient to [-max_norm, max_norm].
 *
 * Clamps grad to the range [-max_norm, +max_norm].
 *
 * @param[in]  grad     Gradient value.
 * @param[in]  max_norm Maximum gradient magnitude (must be >= 0).
 * @param[out] result   Pointer to store the clipped gradient.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_gradient_clip_f(const si32_t grad, const si32_t max_norm, si32_t* const result);

/**
 * @brief Requantize with integer multiply-shift and zero-point addition.
 *
 * Computes value * multiplier_q31 / 2^31, right-shifts by shift, and
 * adds zero_point.
 *
 * @param[in]  value            Input accumulator value.
 * @param[in]  multiplier_q31   Fixed-point multiplier in Q31.
 * @param[in]  shift            Right-shift amount.
 * @param[in]  zero_point       Output zero point.
 * @param[out] result           Pointer to store requantized output.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_requantize_mul_shift_f(const si32_t value, const si32_t multiplier_q31, const si32_t shift,
                                            const si32_t zero_point, si32_t* const result);

/**
 * @brief Compute popcount of XNOR(a, b) for binary neural-network kernels.
 *
 * Computes the number of bit positions where the two operands agree by
 * counting set bits in their XNOR. This is the core operation for binary
 * neural-network inference where weights and activations are single-bit.
 *
 * @param[in] a First packed binary word.
 * @param[in] b Second packed binary word.
 * @return Number of equal bits.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_binary_xnor_popcount_f(const si32_t a, const si32_t b);

/**
 * @brief Accumulate softmax denominator term in Q16.
 *
 * Adds the exponential approximation exp(value - max) to the running
 * denominator accumulator for numerically stable softmax computation.
 *
 * @param[in]  acc_q16     Current denominator accumulator.
 * @param[in]  value_q16   Current score.
 * @param[in]  max_q16     Running maximum score.
 * @param[out] result_q16  Pointer to store updated denominator accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_softmax_den_step_f(const si32_t acc_q16, const si32_t value_q16, const si32_t max_q16,
                                        si32_t* const result_q16);

/**
 * @brief Compute one softmax probability in Q16.
 *
 * Approximates exp(value - max) using a linear mapping, then multiplies
 * by 65536 / denom to yield the probability in Q16.
 *
 * @param[in]  value_q16   Current score.
 * @param[in]  max_q16     Maximum score used for normalization.
 * @param[in]  denom_q16   Softmax denominator in Q16.
 * @param[out] result_q16  Pointer to store probability in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_softmax_prob_q16_f(const si32_t value_q16, const si32_t max_q16, const si32_t denom_q16,
                                        si32_t* const result_q16);

/**
 * @brief Accumulate mean numerator for layer normalization.
 *
 * Adds x to acc using 64-bit intermediate arithmetic.
 *
 * @param[in]  acc     Current accumulator.
 * @param[in]  x       New sample.
 * @param[out] result  Pointer to store updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_layernorm_mean_step_f(const si32_t acc, const si32_t x, si32_t* const result);

/**
 * @brief Convolution MAC step with explicit bias add.
 *
 * Accumulates acc + input * weight / 65536 + bias via 64-bit intermediate.
 * Returns SI32_ERROR_OVERFLOW if any step exceeds INT32_MAX.
 *
 * @param[in]  acc     Current accumulator.
 * @param[in]  input   Input sample.
 * @param[in]  weight  Kernel weight.
 * @param[in]  bias    Bias term.
 * @param[out] result  Pointer to store updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_conv1d_mac_step_f(const si32_t acc, const si32_t input, const si32_t weight, const si32_t bias,
                                       si32_t* const result);

/**
 * @brief Depthwise dot-product accumulation step.
 *
 * Accumulates input * weight / 65536 into acc using 64-bit widening.
 *
 * @param[in]  acc     Current accumulator.
 * @param[in]  input   Input value.
 * @param[in]  weight  Channel-local weight.
 * @param[out] result  Pointer to store updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_depthwise_dot_step_f(const si32_t acc, const si32_t input, const si32_t weight,
                                          si32_t* const result);

/**
 * @brief Apply an attention mask to a score.
 *
 * Returns score_q16 if mask is SI32_TRUE, otherwise returns
 * negative_inf_q16 to suppress the attention entry.
 *
 * @param[in] score_q16         Raw attention score.
 * @param[in] mask              Whether the score remains valid.
 * @param[in] negative_inf_q16  Replacement score when masked off.
 * @return Either @p score_q16 or @p negative_inf_q16.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_t si32_ml_attention_mask_apply_f(const si32_t score_q16, const si32_bool_t mask,
                                                      const si32_t negative_inf_q16);

/**
 * @brief Derive quantization scale and zero-point from min/max bounds.
 *
 * Computes scale = (max - min) * 65536 / (2^bit_count - 1), then
 * zero_point = -(min * 65536 / scale).
 *
 * @param[in]  min         Minimum representable value.
 * @param[in]  max         Maximum representable value.
 * @param[in]  bit_count   Quantized bit width.
 * @param[out] scale_q16   Pointer to store scale in Q16.
 * @param[out] zero_point  Pointer to store zero point.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *scale_q16 and *zero_point are unchanged.
 * @req{ML_001}
 */
si32_error_t si32_ml_quant_bounds_from_minmax_f(const si32_t min, const si32_t max, const si32_t bit_count,
                                                si32_t* const scale_q16, si32_t* const zero_point);

/**
 * @brief Test whether a candidate reaches or exceeds the current top-k threshold.
 *
 * Returns SI32_TRUE when candidate >= threshold.
 *
 * @param[in] kth_value   Current k-th value.
 * @param[in] candidate   Candidate value.
 * @return SI32_TRUE if candidate >= kth_value (should enter the top-k set), SI32_FALSE otherwise.
 * @req{ML_001}
 */
SI32_ATTR_CONST si32_bool_t si32_ml_topk_threshold_f(const si32_t kth_value, const si32_t candidate);

/** @} */

#endif /* SI32_ML_H */
