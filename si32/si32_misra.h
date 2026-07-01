// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_misra.h
 * @brief MISRA C:2012 compliance helpers: safe narrowing, boolean conversion, and index checks.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Provides named, single-purpose functions that decompose patterns commonly
 * flagged by MISRA C:2012 static analysis into explicit, auditable
 * operations.  Each function documents the rule(s) it addresses.  This
 * header supplies operations to:
 *
 *  - normalize an integer predicate to SI32_TRUE / SI32_FALSE (Rule 10.1);
 *  - narrow si32_t to si32_u8_t or si32_u16_t with range checking (Rule 10.3);
 *  - validate an array index against a count (Rule 18.1 / bounds safety);
 *  - convert a signed value to an unsigned type with domain checking.
 *
 * All conversions that may lose information return an error code rather
 * than silently truncating, satisfying the MISRA principle of explicit,
 * developer-acknowledged type changes.
 *
 * @see si32_types.h  Definitions of si32_t, si32_bool_t, and si32_error_t.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_MISRA_H
#define SI32_MISRA_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup misra MISRA C:2012 Support Primitives
 *  @brief Helper functions and macros supporting MISRA C:2012 rule compliance:
 *         essential-type conversion, composite-expression decomposition, and
 *         defensive coding annotations.  All functions are pure and reentrant.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                        | Effect                        | Detection                    | Mitigation                        |
 *  |-------------------------------------|-------------------------------|------------------------------|-----------------------------------|
 *  | Narrowing cast loses data           | Truncated value silently used | Range check before narrowing | Return SI32_ERROR_OVERFLOW        |
 *  | Boolean conversion of non-0/1 value | Unexpected truthy evaluation  | Explicit != 0 comparison     | Normalize to SI32_TRUE/SI32_FALSE |
 *  | NULL pointer passed                 | No conversion performed       | NULL check at entry          | Return SI32_ERROR_NULL_POINTER    |
 *  | Index check off-by-one              | Access one past end of array  | Strict < count comparison    | Return SI32_ERROR_OUT_OF_RANGE    |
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
 *  - Character width: CHAR_BIT == 8 (required for si32_u8_t and si32_u16_t narrowing semantics).
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Convert a boolean expression result to a MISRA-compliant boolean.
 *
 * Wraps an integer predicate so the result is guaranteed to be either
 * SI32_TRUE (1) or SI32_FALSE (0), satisfying MISRA C:2012 Rule 10.1
 * (operands of essentially Boolean type).
 *
 * @param[in] value Integer value to interpret as a boolean.
 * @return SI32_TRUE when value != 0, SI32_FALSE when value == 0.
 * @req{MSR_001}
 */
SI32_ATTR_CONST si32_bool_t si32_msr_to_bool_f(si32_t value);

/**
 * @brief Safe narrowing conversion: si32_t -> si32_u8_t with range check.
 *
 * Returns SI32_ERROR_OUT_OF_RANGE when @p value < 0 or @p value > 255.
 * Satisfies MISRA C:2012 Rule 10.3 (value not assigned to narrower type
 * without an explicit check).
 *
 * @param[in]  value  Source value.
 * @param[out] result Pointer to receive the narrowed value.
 * @post On success, *result is in the range [0, 255].
 * @post On any error return, *result is unchanged.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @req{MSR_002}
 */
si32_error_t si32_msr_narrow_u8_f(si32_t value, si32_u8_t* const result);

/**
 * @brief Safe narrowing conversion: si32_t -> si32_u16_t with range check.
 *
 * Returns SI32_ERROR_OUT_OF_RANGE when @p value < 0 or @p value > 65535.
 *
 * @param[in]  value  Source value.
 * @param[out] result Pointer to receive the narrowed value.
 * @post On success, *result is in the range [0, 65535].
 * @post On any error return, *result is unchanged.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @req{MSR_003}
 */
si32_error_t si32_msr_narrow_u16_f(si32_t value, si32_u16_t* const result);

/**
 * @brief Decompose a composite arithmetic expression into safe steps.
 *
 * Computes (@p a * @p b) + @p c via a 64-bit intermediate, storing the
 * 32-bit result in *result.  Provides a named, single-purpose function
 * that satisfies MISRA C:2012 Rule 12.1 (precedence of operators) by
 * making evaluation order explicit.
 *
 * @param[in]  a      Multiplicand.
 * @param[in]  b      Multiplier.
 * @param[in]  c      Addend.
 * @param[out] result Pointer to receive the result.
 * @post On success, *result == (a * b) + c (computed without overflow).
 * @post On any error return, *result is unchanged.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @req{MSR_004}
 */
si32_error_t si32_msr_mul_add_f(si32_t a, si32_t b, si32_t c, si32_t* const result);

/**
 * @brief Validate that an array index is within bounds before use.
 *
 * Returns SI32_TRUE when 0 <= @p index < @p length, providing an explicit
 * bounds check that satisfies MISRA C:2012 Rule 18.1 (pointer arithmetic
 * within array bounds).
 *
 * @param[in] index  Array index to validate.
 * @param[in] length Array length.
 * @return SI32_TRUE if the index is valid, SI32_FALSE otherwise.
 * @req{MSR_001}
 */
SI32_ATTR_CONST si32_bool_t si32_msr_index_ok_f(si32_t index, si32_t length);

/**
 * @brief Verify that a pointer is not NULL before dereferencing.
 *
 * Returns SI32_TRUE when @p ptr is non-NULL.  Provides a named NULL-check
 * that static-analysis tools can associate with MISRA C:2012 Rule 22.1
 * (all resources explicitly validated).
 *
 * @param[in] ptr Pointer to validate (type-erased as const void *).
 * @return SI32_TRUE if @p ptr is non-NULL, SI32_FALSE if @p ptr is SI32_NULL_PTR.
 * @req{MSR_001}
 */
SI32_ATTR_CONST si32_bool_t si32_msr_ptr_ok_f(const void* const ptr);

/**
 * @brief Check that a switch/case default branch is explicitly annotated.
 *
 * Always returns SI32_ERROR_INVALID_ARGUMENT.  Place in the default branch of every
 * switch statement to satisfy MISRA C:2012 Rule 16.4 (every switch shall
 * have a default label) while producing a testable, named return path.
 *
 * @return SI32_ERROR_INVALID_ARGUMENT.
 * @req{MSR_001}
 */
SI32_ATTR_CONST si32_error_t si32_msr_default_branch_f(void);

/**
 * @brief Verify that two values have the same essential type width.
 *
 * Returns SI32_TRUE when both values fit within the same signed bit width
 * (computed as the minimum number of bits to represent each), enabling
 * runtime detection of implicit widening that MISRA C:2012 Rule 10.7
 * forbids at the source level.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if both values share the same minimum bit width, SI32_FALSE otherwise.
 * @req{MSR_001}
 */
SI32_ATTR_CONST si32_bool_t si32_msr_same_width_f(si32_t a, si32_t b);

/** @} */
#endif /* SI32_MISRA_H */
