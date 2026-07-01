// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_linalg.h
 * @brief Integer linear algebra: vector dot product, matrix multiply, and determinant.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Integer linear algebra for 2-D and 3-D vector/matrix computations
 * in embedded control, robotics, and signal processing.  This header
 * provides operations to:
 *
 *  - add, subtract, dot-product, and scale 2-D and 3-D vectors;
 *  - compute cross products, squared norms, and perpendiculars;
 *  - multiply 2x2 and 3x3 matrices and matrix-vector products;
 *  - compute determinants, transposes, traces, and 2x2 inverses;
 *  - solve 2x2 and 3x3 linear systems via Cramer's rule;
 *  - apply and compose 2-D affine transforms in Q16;
 *  - normalize 3-D vectors to unit length in Q16;
 *  - linearly interpolate 2-D vector pairs.
 *
 * Widening to si32_i64_t is used internally for dot-product and
 * determinant accumulation to prevent intermediate overflow.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_LINALG_H
#define SI32_LINALG_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup linalg Linear Algebra
 *  @brief Small fixed-size vector and matrix helpers for integer workflows.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  @par Numerical Stability
 *  All Q16 operations truncate toward zero. Intermediate widening to
 *  si32_i64_t prevents overflow but final results lose the lower 16 bits.
 *  Repeated multiply-then-shift chains accumulate truncation error.

 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_geometry.h
 *  @see si32_math.h
 *  @see si32_kalman.h  Scalar Kalman filter primitives in Q16 fixed-point arithmetic.
 *  @see si32_ml.h  Integer machine-learning primitives: activation functions, quantisation, and dot product.
 *  @see si32_space.h  3-D integer geometry: vector arithmetic, cross product, and coordinate transforms.
 *  @see si32_vision.h  Integer computer-vision primitives: convolution, thresholding, SSD, and histogram.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                            | Effect                          | Detection                           | Mitigation                         |
 *  |-----------------------------------------|---------------------------------|-------------------------------------|------------------------------------|
 *  | Dot-product accumulator overflow        | Incorrect magnitude or sign     | 64-bit accumulator with range check | Return SI32_ERROR_OVERFLOW         |
 *  | Matrix dimension mismatch               | Out-of-bounds memory access     | Dimension parameters validated      | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | NULL pointer passed                     | No result written               | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER     |
 *  | Determinant overflow for large matrices | Incorrect singularity detection | 64-bit intermediate products        | Return SI32_ERROR_OVERFLOW         |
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
 *  - Character width: CHAR_BIT == 8; si32_t is exactly 32 bits.
 *
 *  @{
 */
/* clang-format on */

/** @brief 3D integer vector. */
typedef struct
{
    si32_t x; /**< X component. */
    si32_t y; /**< Y component. */
    si32_t z; /**< Z component. */
} si32_vec3_t;

/** @brief 2*2 integer matrix (row-major). */
typedef struct
{
    si32_t m00; /**< Row 0, column 0. */
    si32_t m01; /**< Row 0, column 1. */
    si32_t m10; /**< Row 1, column 0. */
    si32_t m11; /**< Row 1, column 1. */
} si32_mat2_t;

/** @brief 3*3 integer matrix (row-major). */
typedef struct
{
    si32_t m00; /**< Row 0, column 0. */
    si32_t m01; /**< Row 0, column 1. */
    si32_t m02; /**< Row 0, column 2. */
    si32_t m10; /**< Row 1, column 0. */
    si32_t m11; /**< Row 1, column 1. */
    si32_t m12; /**< Row 1, column 2. */
    si32_t m20; /**< Row 2, column 0. */
    si32_t m21; /**< Row 2, column 1. */
    si32_t m22; /**< Row 2, column 2. */
} si32_mat3_t;

/**
 * @brief Add two 2D vectors.
 *
 * Component-wise addition with 64-bit overflow checking on each element.
 *
 * @param[in]  left   First vector.
 * @param[in]  right  Second vector.
 * @param[out] result Pointer to store the sum vector.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_001}
 */
si32_error_t si32_lin_vec2_add_f(const si32_vec2_t left, const si32_vec2_t right, si32_vec2_t* const result);

/**
 * @brief Subtract two 2D vectors.
 *
 * Component-wise subtraction (left - right) with overflow checking
 * on each element.
 *
 * @param[in]  left   Minuend vector.
 * @param[in]  right  Subtrahend vector.
 * @param[out] result Pointer to store the difference vector.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_001}
 */
si32_error_t si32_lin_vec2_sub_f(const si32_vec2_t left, const si32_vec2_t right, si32_vec2_t* const result);

/**
 * @brief Compute the dot product of two 2D vectors.
 *
 * Computes the dot (inner) product of two vectors, which is the sum of
 * element-wise products. Overflow is checked using wider intermediate
 * arithmetic.
 *
 * @param[in]  left   First vector.
 * @param[in]  right  Second vector.
 * @param[out] result Pointer to store the scalar dot product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_001}
 */
si32_error_t si32_lin_vec2_dot_f(const si32_vec2_t left, const si32_vec2_t right, si32_t* const result);

/**
 * @brief Compute the squared Euclidean norm of a 2D vector.
 *
 * Computes x*x + y*y using 64-bit intermediate products.
 *
 * @param[in]  value  Input vector.
 * @param[out] result Pointer to store x^2 + y^2.
 * @note Result is always non-negative; only upper overflow is possible.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_001}
 */
si32_error_t si32_lin_vec2_norm_sq_f(const si32_vec2_t value, si32_t* const result);

/**
 * @brief Add two 3D vectors.
 *
 * Component-wise addition with overflow checking on x, y, z sequentially;
 * stops on the first overflow.
 *
 * @param[in]  left   First vector.
 * @param[in]  right  Second vector.
 * @param[out] result Pointer to store the sum vector.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_vec3_add_f(const si32_vec3_t left, const si32_vec3_t right, si32_vec3_t* const result);

/**
 * @brief Compute the dot product of two 3D vectors.
 *
 * Computes the dot (inner) product of two vectors, which is the sum of
 * element-wise products. Overflow is checked using wider intermediate
 * arithmetic.
 *
 * @param[in]  left   First vector.
 * @param[in]  right  Second vector.
 * @param[out] result Pointer to store the scalar dot product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_vec3_dot_f(const si32_vec3_t left, const si32_vec3_t right, si32_t* const result);

/**
 * @brief Compute the cross product of two 3D vectors.
 *
 * Computes the cross product, which yields a vector (3D) or scalar (2D)
 * perpendicular to the input vectors. Used for orientation tests and area
 * computations.
 *
 * @param[in]  left   First vector.
 * @param[in]  right  Second vector.
 * @param[out] result Pointer to store the cross product vector.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_vec3_cross_f(const si32_vec3_t left, const si32_vec3_t right, si32_vec3_t* const result);

/**
 * @brief Multiply two 2x2 matrices.
 *
 * Standard matrix product left * right using 64-bit intermediate
 * dot products; all four entries are overflow-checked atomically.
 *
 * @param[in]  left   Left matrix operand.
 * @param[in]  right  Right matrix operand.
 * @param[out] result Pointer to store the product matrix.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat2_mul_f(const si32_mat2_t left, const si32_mat2_t right, si32_mat2_t* const result);

/**
 * @brief Compute the determinant of a 2*2 matrix.
 *
 * Computes the matrix determinant, which indicates whether the matrix is
 * invertible (non-zero determinant) and encodes the signed scaling factor of
 * the linear transformation.
 *
 * @param[in]  value  Input matrix.
 * @param[out] result Pointer to store the determinant (m00*m11 - m01*m10).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat2_det_f(const si32_mat2_t value, si32_t* const result);

/**
 * @brief Multiply a 2x2 matrix by a 2D vector.
 *
 * Computes the matrix-vector product: each output component is the
 * dot product of a matrix row with the input vector, using 64-bit
 * intermediates.
 *
 * @param[in]  matrix Input matrix.
 * @param[in]  value  Input vector.
 * @param[out] result Pointer to store the transformed vector.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat2_mul_vec_f(const si32_mat2_t matrix, const si32_vec2_t value, si32_vec2_t* const result);

/**
 * @brief Multiply a 3x3 matrix by a 3D vector.
 *
 * Row-major matrix-vector product: each output component is the dot
 * product of a matrix row with the input vector, using 64-bit
 * intermediates for all three sums.
 *
 * @param[in]  matrix Input matrix.
 * @param[in]  value  Input vector.
 * @param[out] result Pointer to store the transformed vector.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat3_mul_vec_f(const si32_mat3_t matrix, const si32_vec3_t value, si32_vec3_t* const result);

/**
 * @brief Solve a 2x2 linear system Ax = b using Cramer's rule.
 *
 * Computes det(A), det_x, and det_y, then returns
 * x_i = det_i / det (integer result).
 *
 * @param[in]  matrix  Coefficient matrix A.
 * @param[in]  rhs     Right-hand side vector b.
 * @param[out] result  Pointer to store the solution vector x.
 * @warning Precision degrades for near-singular matrices (small determinant).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_NOT_INVERTIBLE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_003}
 */
si32_error_t si32_lin_solve2x2_f(const si32_mat2_t matrix, const si32_vec2_t rhs, si32_vec2_t* const result);

/**
 * @brief Apply a 2D affine transform (linear + translation) to a point (Q16).
 *
 * Applies a 2D affine transformation (linear * point + translation)
 * using Q16 matrix and translation vector.
 *
 * @param[in]  linear_q16      2*2 linear part in Q16 format.
 * @param[in]  translation_q16 Translation vector in Q16 format.
 * @param[in]  point_q16       Input point in Q16 format.
 * @param[out] result_q16      Pointer to store the transformed point (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_004}
 */
si32_error_t si32_lin_affine2d_apply_q16_f(const si32_mat2_t linear_q16, const si32_vec2_t translation_q16,
                                           const si32_vec2_t point_q16, si32_vec2_t* const result_q16);

/**
 * @brief Scale a 2D vector by a Q16 scalar.
 *
 * Multiplies each component of a 2-element vector by a Q16 scalar,
 * producing a scaled output vector.
 *
 * @param[in]  value      Input vector.
 * @param[in]  scale_q16  Scale factor in Q16.
 * @param[out] result     Pointer to store scaled vector.
 * @warning Q16 division truncates toward zero; result can lose fractional
 *          precision.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_001}
 */
si32_error_t si32_lin_vec2_scale_q16_f(const si32_vec2_t value, const si32_t scale_q16, si32_vec2_t* const result);

/**
 * @brief Scale a 3D vector by a Q16 scalar.
 *
 * Multiplies each component of a 3-element vector by a Q16 scalar,
 * producing a scaled output vector.
 *
 * @param[in]  value      Input vector.
 * @param[in]  scale_q16  Scale factor in Q16.
 * @param[out] result     Pointer to store scaled vector.
 * @warning Q16 division truncates toward zero; result can lose fractional
 *          precision.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_vec3_scale_q16_f(const si32_vec3_t value, const si32_t scale_q16, si32_vec3_t* const result);

/**
 * @brief Compute squared Euclidean norm of a 3D vector.
 *
 * Computes x*x + y*y + z*z using 64-bit intermediate products.
 *
 * @param[in]  value   Input vector.
 * @param[out] result  Pointer to store x^2 + y^2 + z^2.
 * @note Result is always non-negative; only upper overflow is possible.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_vec3_norm_sq_f(const si32_vec3_t value, si32_t* const result);

/**
 * @brief Transpose a 2x2 matrix.
 *
 * Swaps the off-diagonal elements: m01 and m10. No arithmetic
 * is performed.
 *
 * @param[in]  value   Input matrix.
 * @param[out] result  Pointer to store transposed matrix.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat2_transpose_f(const si32_mat2_t value, si32_mat2_t* const result);

/**
 * @brief Multiply two 3x3 matrices.
 *
 * Standard matrix product left * right; computes all nine dot-product
 * sums into a temporary using 64-bit intermediates and checks
 * overflow atomically.
 *
 * @param[in]  left    Left matrix operand.
 * @param[in]  right   Right matrix operand.
 * @param[out] result  Pointer to store matrix product.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat3_mul_f(const si32_mat3_t left, const si32_mat3_t right, si32_mat3_t* const result);

/**
 * @brief Compute determinant of a 3*3 matrix.
 *
 * Computes the matrix determinant, which indicates whether the matrix is
 * invertible (non-zero determinant) and encodes the signed scaling factor of
 * the linear transformation.
 *
 * @param[in]  value   Input matrix.
 * @param[out] result  Pointer to store determinant.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat3_det_f(const si32_mat3_t value, si32_t* const result);

/**
 * @brief Transpose a 3x3 matrix.
 *
 * Permutes elements so that m[i][j] becomes m[j][i]. Diagonal
 * elements are unchanged. No arithmetic is performed.
 *
 * @param[in]  value   Input matrix.
 * @param[out] result  Pointer to store transposed matrix.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat3_transpose_f(const si32_mat3_t value, si32_mat3_t* const result);

/**
 * @brief Compute trace of a 3x3 matrix.
 *
 * Sums the diagonal elements m00 + m11 + m22 using a 64-bit
 * intermediate accumulator.
 *
 * @param[in]  value   Input matrix.
 * @param[out] result  Pointer to store diagonal sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_mat3_trace_f(const si32_mat3_t value, si32_t* const result);

/**
 * @brief Solve a 3x3 linear system with Q16 result.
 *
 * Cramer's rule: computes det(A) and three cofactor determinants,
 * then returns x_i = det_i * 65536 / det in Q16 fixed-point.
 *
 * @param[in]  matrix      Coefficient matrix.
 * @param[in]  rhs         Right-hand-side vector.
 * @param[out] result_q16  Pointer to store solution in Q16.
 * @note Solution is in Q16; divide by 65536 for integer scale.
 * @warning Precision degrades for near-singular matrices (small determinant).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_NOT_INVERTIBLE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_003}
 */
si32_error_t si32_lin_solve3x3_q16_f(const si32_mat3_t matrix, const si32_vec3_t rhs, si32_vec3_t* const result_q16);

/**
 * @brief Compose two 2D affine transforms in Q16 form.
 *
 * Computes out = left compose right: the composed linear part is
 * left_linear * right_linear / Q16, and the composed translation is
 * left_linear * right_translation / Q16 + left_translation.
 *
 * @param[in]  left_linear         Left linear component.
 * @param[in]  left_translation    Left translation component.
 * @param[in]  right_linear        Right linear component.
 * @param[in]  right_translation   Right translation component.
 * @param[out] out_linear          Pointer to store composed linear component.
 * @param[out] out_translation     Pointer to store composed translation.
 * @note Composition order: result = left after right (evaluate right first).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_004}
 */
si32_error_t si32_lin_affine2d_compose_q16_f(const si32_mat2_t left_linear, const si32_vec2_t left_translation,
                                             const si32_mat2_t right_linear, const si32_vec2_t right_translation,
                                             si32_mat2_t* const out_linear, si32_vec2_t* const out_translation);

/**
 * @brief Compute the inverse of a 2*2 matrix in Q16.
 *
 * Computes M^-^1 = (1/det) * adj(M) where the determinant is computed in Q16.
 * Returns SI32_ERROR_DOMAIN if the matrix is singular (|det| < 1 in Q16 units).
 *
 * @param[in]  m       Input 2*2 matrix.
 * @param[out] result  Pointer to store the inverse matrix in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_NOT_INVERTIBLE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_003}
 */
si32_error_t si32_lin_mat2_inv_q16_f(const si32_mat2_t m, si32_mat2_t* const result);

/**
 * @brief Compute the perpendicular (90deg CCW rotation) of a 2D vector.
 *
 * Returns (-v.y, v.x), which is the input vector rotated 90deg counter-clockwise.
 * No overflow is possible since the values are unchanged in magnitude.
 *
 * @param[in] v         Input 2D vector.
 * @param[out] result   Pointer to store the perpendicular vector.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_001}
 */
si32_error_t si32_lin_vec2_perp_f(const si32_vec2_t v, si32_vec2_t* const result);

/**
 * @brief Normalize a 3D vector to unit length in Q16.
 *
 * Computes the Q16-scaled unit vector: result = v * 65536 / |v|.
 * Returns SI32_ERROR_DOMAIN if the input is the zero vector.
 *
 * @param[in]  v       Input 3D vector.
 * @param[out] result  Pointer to store the normalized Q16 vector.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_002}
 */
si32_error_t si32_lin_vec3_normalize_q16_f(const si32_vec3_t v, si32_vec3_t* const result);

/**
 * @brief Linear interpolation of two 2D vectors in Q16.
 *
 * Computes result = a + (b - a) * t_q16 / 65536, component-wise.
 * @p t_q16 is not clamped; values outside [0, 65536] extrapolate.
 *
 * @param[in]  a       Start vector.
 * @param[in]  b       End vector.
 * @param[in]  t_q16   Interpolation factor in Q16.
 * @param[out] result  Pointer to store the interpolated vector.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LA_001}
 */
si32_error_t si32_lin_vec2_lerp_q16_f(const si32_vec2_t a, const si32_vec2_t b, const si32_t t_q16,
                                      si32_vec2_t* const result);

/** @} */

#endif /* SI32_LINALG_H */
