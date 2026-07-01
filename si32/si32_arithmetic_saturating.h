// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_arithmetic_saturating.h
 * @brief Saturating arithmetic operations that clamp to INT32_MIN / INT32_MAX on overflow.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Every pure function in this module is infallible: results are clamped to the
 * representable 32-bit signed range rather than returning an error code.  The
 * sole exception is @ref si32_sat_mod_f, which must report division-by-zero.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ARITHMETIC_SATURATING_H
#define SI32_ARITHMETIC_SATURATING_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup arithmetic_saturating Arithmetic -- Saturating
 *  @brief Clamp to INT32_MIN/INT32_MAX on overflow.  Never fail.
 *
 *  All functions in this module are pure and reentrant.  Unless noted
 *  otherwise, each function is infallible (always returns a valid si32_t
 *  clamped to [INT32_MIN, INT32_MAX]).  The sole exception is
 *  @ref si32_sat_mod_f, which must report division-by-zero.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @see si32_arithmetic_checked.h   Checked arithmetic (returns overflow error).
 *  @see si32_arithmetic_wrapping.h  Wrapping (modular) arithmetic.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                                                   | Detection                                              | Mitigation                                                                                                                                               |
 *  |--------------------------------------|----------------------------------------------------------|--------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------|
 *  | Saturation masks real overflow       | Value clamped but caller unaware of data loss            | Application-level range monitoring                     | Use checked variant when detection required                                                                                                              |
 *  | Wrong saturation bound applied       | Result clamped to INT32_MIN instead of MAX or vice versa | Sign-based branch coverage                             | MC/DC testing of sign paths                                                                                                                              |
 *  | NULL pointer passed                  | No result written                                        | NULL check at entry                                    | Return SI32_ERROR_NULL_POINTER                                                                                                                           |
 *  | Division by zero in sat_mod_f        | No result computed                                       | b == 0 check at entry                                  | Return SI32_ERROR_DIVIDE_BY_ZERO                                                                                                                         |
 *  | Division by zero passed to sat_div_f | Silently returns INT32_MAX                               | Documented in @return; caller must validate b != 0     | Use si32_chk_div_f if error reporting is required                                                                                                        |
 *  | Compiler reorders saturation branch  | Incorrect result on boundary                             | MC/DC branch coverage on each saturation comparison.   | Sequence-point-safe if/else expressions with MC/DC-verified boundary tests; volatile decoration applied only if compiler analysis identifies reordering. |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - CHAR_BIT: Exactly 8 bits per byte (CHAR_BIT == 8).
 *  - Compiler: ISO C99 conformant; compiled with -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion; no extensions required.
 *  - Widening: si32_i64_t provides at least 64 bits for overflow-detection intermediates.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Saturating addition: clamps to INT32_MIN/INT32_MAX on overflow.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return Clamped sum.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_002}
 */
SI32_ATTR_CONST si32_t si32_sat_add_f(const si32_t a, const si32_t b);

/**
 * @brief Saturating subtraction: clamps to INT32_MIN/INT32_MAX on overflow.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Minuend.
 * @param[in] b Subtrahend.
 * @return Clamped difference.
 * @req{SAT_003}
 */
SI32_ATTR_CONST si32_t si32_sat_sub_f(const si32_t a, const si32_t b);

/**
 * @brief Saturating multiplication: clamps to INT32_MIN/INT32_MAX on overflow.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @return Clamped product.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_mul_f(const si32_t a, const si32_t b);

/**
 * @brief Saturating division: clamps INT32_MIN / -1 to INT32_MAX; returns INT32_MAX if b == 0.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Dividend.
 * @param[in] b Divisor.
 * @return Clamped quotient.
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_div_f(const si32_t a, const si32_t b);

/**
 * @brief Saturating negation: clamps neg(INT32_MIN) to INT32_MAX.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Operand.
 * @return Clamped negation.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_004}
 */
SI32_ATTR_CONST si32_t si32_sat_neg_f(const si32_t a);

/**
 * @brief Saturating absolute value: clamps abs(INT32_MIN) to INT32_MAX.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Operand.
 * @return Clamped absolute value.
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_abs_f(const si32_t a);

/**
 * @brief Saturating left shift: clamps to INT32_MIN/INT32_MAX if bits shift out.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @note If @p shift is negative the value is returned unchanged (no-op).
 *       If @p shift exceeds 31 the result saturates to INT32_MAX for
 *       non-negative @p a or INT32_MIN for negative @p a.
 *
 * @param[in] a     Value to shift.
 * @param[in] shift Number of positions to shift left.
 * @return Clamped shifted value.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_shl_f(const si32_t a, const si32_t shift);

/**
 * @brief Saturating multiply-accumulate: clamps acc + a * b to INT32_MIN/INT32_MAX.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] acc Accumulator.
 * @param[in] a   First factor.
 * @param[in] b   Second factor.
 * @return Clamped result.
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_mac_f(const si32_t acc, const si32_t a, const si32_t b);

/**
 * @brief Saturating increment: clamps a + 1 to INT32_MAX.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Operand.
 * @return Clamped incremented value.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_incr_f(const si32_t a);

/**
 * @brief Saturating decrement: clamps a - 1 to INT32_MIN.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Operand.
 * @return Clamped decremented value.
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_decr_f(const si32_t a);

/**
 * @brief Saturating exponentiation: clamps base^exp to INT32_MIN/INT32_MAX.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] base Base value.
 * @param[in] exp  Exponent (negative exp returns 0 except for base +/-1).
 * @return Clamped power.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @note Complexity: O(log exp).
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_pow_f(const si32_t base, const si32_t exp);

/**
 * @brief Saturating fused multiply-add: clamps a * b + c to INT32_MIN/INT32_MAX.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @param[in] c Addend.
 * @return Clamped result.
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_fma_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Saturating right shift: clamps negative shift counts to 0.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a     Value to shift.
 * @param[in] shift Number of positions to shift right.
 * @return Shifted value (shift clamped to [0, 31]).
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_shr_f(const si32_t a, const si32_t shift);

/**
 * @brief Saturating modulus: handles MIN % -1 safely (returns 0 clamped).
 *
 * Computes the remainder using saturating semantics so that the special case
 * of INT32_MIN % -1 produces zero rather than triggering undefined behavior.
 * The divisor must not be zero.
 *
 * @param[in]  a      Dividend.
 * @param[in]  b      Divisor. If b == 0, SI32_ERROR_DIVIDE_BY_ZERO is returned.
 * @param[out] result Pointer to store the saturating remainder.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains the saturating remainder.
 * @post On any error return, *result is unchanged.
 * @req{SAT_001}
 */
si32_error_t si32_sat_mod_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Saturating a + b + c, clamped to INT32_MIN/INT32_MAX on overflow.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @param[in] c Third operand.
 * @return Saturated sum.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_add3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Saturating a - b - c, clamped to INT32_MIN/INT32_MAX on overflow.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @param[in] c Third operand.
 * @return Saturated difference.
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_sub3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Saturating square: a * a, clamped to INT32_MAX on overflow.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Operand.
 * @return Saturated square.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_square_f(const si32_t a);

/**
 * @brief Saturating average of two values (overflow-safe midpoint with saturation).
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @note Uses 64-bit widening to compute the sum overflow-safely.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return Saturated average.
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_avg_f(const si32_t a, const si32_t b);

/**
 * @brief Saturating weighted add: a*wa + b*wb, clamped on overflow.
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a  First value.
 * @param[in] wa Weight for first value.
 * @param[in] b  Second value.
 * @param[in] wb Weight for second value.
 * @return Saturated weighted sum.
 * @post The return value is in [SI32_I32_MIN, SI32_I32_MAX].
 * @req{SAT_001}
 */
SI32_ATTR_CONST si32_t si32_sat_weighted_add_f(const si32_t a, const si32_t wa, const si32_t b, const si32_t wb);

/** @} */

#endif /* SI32_ARITHMETIC_SATURATING_H */
