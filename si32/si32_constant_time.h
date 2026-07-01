// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_constant_time.h
 * @brief Branchless, constant-time operations to resist timing side-channels.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Branchless, constant-time equivalents of common operations designed to
 * resist timing side-channel attacks.  This header provides operations to:
 *
 *  - compare, test equality/ordering without data-dependent branches;
 *  - generate full-width masks from boolean conditions;
 *  - conditionally select, swap, move, add, subtract, XOR, and negate;
 *  - compute min, max, clamp, and absolute value without branching;
 *  - perform constant-time array lookup and array write (full scan);
 *  - securely zero scalar values and arrays with compiler barriers;
 *  - multiply and divide/modulo by power-of-two without early exit;
 *  - compute popcount without lookup tables;
 *  - perform 3-way sign-based selection.
 *
 * Every function executes the same instruction sequence regardless of
 * operand values, preventing observable timing variation on sensitive
 * data paths (keys, tokens, nonces).
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_CONSTANT_TIME_H
#define SI32_CONSTANT_TIME_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup constant_time Constant-Time Helpers
 *  @brief Branchless, constant-time operations to resist timing side-channels.
 *
 *  @note Constant-time guarantees depend on compiler and target architecture.
 *        These implementations avoid branches and data-dependent memory accesses
 *        but can still be optimized by aggressive compilers. Use with appropriate
 *        compiler barriers where required.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_comparison.h
 *  @see si32_cryptography.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                            | Effect                                   | Detection                           | Mitigation                               |
 *  |-----------------------------------------|------------------------------------------|-------------------------------------|------------------------------------------|
 *  | Compiler optimizes branchless to branch | Timing side-channel introduced           | Assembly inspection or timing tests | Volatile or barrier annotation           |
 *  | Conditional select leaks via cache      | Data-dependent cache line access         | Constant-address access pattern     | Operate on registers, not indexed memory |
 *  | NULL pointer passed                     | No comparison performed                  | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER           |
 *  | Comparison length mismatch              | Partial data compared, remainder ignored | Length validation at entry          | Return SI32_ERROR_INVALID_ARGUMENT       |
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
 *  - Compiler flags: @c -std=c99 -Wall -Wextra; no special flags required for bitmask or 64-bit widening.
 *  - CHAR_BIT == 8 (required for correct byte-extraction type-width interpretation).
 *  - Compiler barrier: volatile-qualified accesses in @c si32_ct_zeroize_f and @c si32_ct_zeroize_array_f prevent dead-store elimination; no additional intrinsics are required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Constant-time three-way comparison.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_LESS, SI32_EQUAL, or SI32_GREATER (computed without branches).
 * @req{CT_001}
 */
SI32_ATTR_CONST si32_comparison_t si32_ct_cmp_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time equality test.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if a == b, SI32_FALSE otherwise.
 * @req{CT_002}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_eq_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time inequality test.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if a != b, SI32_FALSE otherwise.
 * @req{CT_003}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_ne_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time less-than test.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if a < b, SI32_FALSE otherwise.
 * @req{CT_004}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_lt_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time less-than-or-equal test.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if a <= b, SI32_FALSE otherwise.
 * @req{CT_005}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_le_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time greater-than test.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if a > b, SI32_FALSE otherwise.
 * @req{CT_006}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_gt_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time greater-than-or-equal test.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if a >= b, SI32_FALSE otherwise.
 * @req{CT_007}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_ge_f(const si32_t a, const si32_t b);

/**
 * @brief Convert a boolean to a full-width mask in constant time.
 *
 * Expands an si32_bool_t value to an all-zero or all-ones 32-bit mask
 * using arithmetic negation (no branches).
 *
 * @param[in] cond Boolean condition.
 * @return 0x00000000 if cond == SI32_FALSE, 0xFFFFFFFF (-1) if cond == SI32_TRUE.
 * @req{CT_074}
 */
SI32_ATTR_CONST si32_t si32_ct_mask_from_bool_f(const si32_bool_t cond);

/**
 * @brief Constant-time conditional select: return a if cond is true, else b.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] cond Condition.
 * @param[in] a    Value returned when cond == SI32_TRUE.
 * @param[in] b    Value returned when cond == SI32_FALSE.
 * @return a or b (selected without branching).
 * @req{CT_075}
 */
SI32_ATTR_CONST si32_t si32_ct_select_f(const si32_bool_t cond, const si32_t a, const si32_t b);

/**
 * @brief Constant-time minimum.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return min(a, b) computed without branches.
 * @req{CT_042}
 */
SI32_ATTR_CONST si32_t si32_ct_min_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time maximum.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return max(a, b) computed without branches.
 * @req{CT_043}
 */
SI32_ATTR_CONST si32_t si32_ct_max_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time range check: min <= value <= max.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] value Value to check.
 * @param[in] min   Lower bound (inclusive).
 * @param[in] max   Upper bound (inclusive).
 * @return SI32_TRUE if value is in [min, max], SI32_FALSE otherwise.
 * @req{CT_008}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_in_range_f(const si32_t value, const si32_t min, const si32_t max);

/**
 * @brief Constant-time conditional swap of two values.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in,out] a    Pointer to first value; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @param[in,out] b    Pointer to second value; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @param[in]     swap If SI32_TRUE, swap *a and *b; otherwise leave unchanged.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *a and *b are swapped (if swap == SI32_TRUE) or unchanged.
 * @post On any error return, *a and *b are unchanged.
 * @req{CT_009}
 */
si32_error_t si32_ct_cond_swap_f(si32_t* const a, si32_t* const b, const si32_bool_t swap);

/**
 * @brief Constant-time conditional move: *dst = src if take is true.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in,out] dst  Pointer to destination value; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @param[in]     src  Source value.
 * @param[in]     take If SI32_TRUE, overwrite *dst with src; otherwise leave unchanged.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *dst == src (if take == SI32_TRUE) or *dst is unchanged.
 * @post On any error return, *dst is unchanged.
 * @req{CT_010}
 */
si32_error_t si32_ct_cond_move_f(si32_t* const dst, const si32_t src, const si32_bool_t take);

/**
 * @brief Constant-time absolute value (saturating for INT32_MIN).
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Operand.
 * @return |a|, clamped to INT32_MAX if a == INT32_MIN.
 * @req{CT_046}
 */
SI32_ATTR_CONST si32_t si32_ct_abs_f(const si32_t a);

/**
 * @brief Constant-time negation (saturating for INT32_MIN).
 *
 * Clamps the result to the representable range [INT32_MIN, INT32_MAX] rather
 * than exhibiting undefined behavior or signaling an error on overflow. This
 * function is infallible and always returns a valid 32-bit signed integer.
 *
 * @param[in] a Operand.
 * @return -a, clamped to INT32_MAX if a == INT32_MIN.
 * @req{CT_076}
 */
SI32_ATTR_CONST si32_t si32_ct_neg_f(const si32_t a);

/**
 * @brief Constant-time clamp: clamp value into [min, max] without branches.
 *
 * Restricts the value to lie within the closed interval [min, max]. If the
 * value is already within bounds it is returned unchanged; otherwise it is
 * clamped to the nearest bound.
 *
 * @pre min <= max (not validated by the function).
 *
 * @param[in] value Value to clamp.
 * @param[in] min   Lower bound (inclusive).
 * @param[in] max   Upper bound (inclusive).
 * @return Clamped value.
 * @req{CT_077}
 */
SI32_ATTR_CONST si32_t si32_ct_clamp_f(const si32_t value, const si32_t min, const si32_t max);

/**
 * @brief Constant-time zero test.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if a == 0, SI32_FALSE otherwise.
 * @req{CT_011}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_is_zero_f(const si32_t a);

/**
 * @brief Constant-time sign classification.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a Value to classify.
 * @return SI32_SIGN_NEGATIVE, SI32_SIGN_ZERO, or SI32_SIGN_POSITIVE (without branches).
 * @req{CT_012}
 */
SI32_ATTR_CONST si32_sign_t si32_ct_sign_f(const si32_t a);

/**
 * @brief Constant-time conditional negation: negate a only if negate is true.
 *
 * Computes the arithmetic negation. In two's-complement, INT32_MIN has no
 * representable positive counterpart, making it the sole overflow case for
 * this operation.
 *
 * @param[in] a      Operand.
 * @param[in] negate If SI32_TRUE, return -a; otherwise return a.
 * @return Conditionally negated value (saturating for INT32_MIN).
 * @req{CT_078}
 */
SI32_ATTR_CONST si32_t si32_ct_cond_neg_f(const si32_t a, const si32_bool_t negate);

/**
 * @brief Constant-time conditional addition: return a + b if cond is true, else a.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a    Base value.
 * @param[in] b    Value to conditionally add.
 * @param[in] cond Condition.
 * @return a + b if cond == SI32_TRUE, a otherwise (without branching).
 * @req{CT_079}
 */
SI32_ATTR_CONST si32_t si32_ct_cond_add_f(const si32_t a, const si32_t b, const si32_bool_t cond);

/**
 * @brief Constant-time conditional subtraction: return a - b if cond is true, else a.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a    Base value.
 * @param[in] b    Value to conditionally subtract.
 * @param[in] cond Condition.
 * @return a - b if cond == SI32_TRUE, a otherwise (without branching).
 * @req{CT_049}
 */
SI32_ATTR_CONST si32_t si32_ct_cond_sub_f(const si32_t a, const si32_t b, const si32_bool_t cond);

/**
 * @brief Absolute difference with saturating result (variable-time).
 *
 * Computes |a - b| using 64-bit widening, clamping to INT32_MAX on overflow.
 * @warning This function is NOT constant-time. The implementation uses
 *          conditional branches for the sign check and saturation guard;
 *          execution time can vary with input values. Do not use in
 *          timing-sensitive security contexts.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return |a - b|, clamped to INT32_MAX if the difference overflows.
 * @req{CT_050}
 */
SI32_ATTR_CONST si32_t si32_ct_abs_diff_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time byte extraction with index masked to [0, 3].
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] value Source value.
 * @param[in] index Byte index (masked to 0..3 internally).
 * @return Extracted byte value (0..255).
 * @req{CT_013}
 */
SI32_ATTR_CONST si32_u8_t si32_ct_byte_get_f(const si32_t value, const si32_t index);

/**
 * @brief Constant-time array lookup: select arr[index] by scanning the entire array.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in]  arr    Array of values.
 * @param[in]  len    Length of the array.
 * @param[in]  index  Index to select (must be in [0, len)); if out of range, SI32_ERROR_OUT_OF_RANGE is returned.
 * @param[out] result Pointer to store the selected value; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result == arr[index].
 * @post On any error return, *result is unchanged.
 * @req{CT_014}
 */
si32_error_t si32_ct_select_array_f(const si32_t* const arr, const si32_t len, const si32_t index,
                                    si32_t* const result);

/**
 * @brief Securely zero a value with a compiler barrier to prevent dead-store elimination.
 * @pre ptr shall not be SI32_NULL_PTR (not validated by the function).
 * @param[in,out] ptr Pointer to the value to zero.
 * @req{CT_072}
 */
void si32_ct_zeroize_f(volatile si32_t* const ptr);

/**
 * @brief Constant-time equality verification that always takes the same time.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return SI32_TRUE if a == b, SI32_FALSE otherwise (constant-time, suitable for MAC comparison).
 * @req{CT_015}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_verify_eq_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time nonzero check.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if a != 0, SI32_FALSE otherwise.
 * @req{CT_016}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_is_nonzero_f(const si32_t a);

/**
 * @brief Constant-time conditional XOR: return a ^ b if cond is true, else a.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a    Base value.
 * @param[in] b    Value to conditionally XOR.
 * @param[in] cond Condition.
 * @return a ^ b if cond == SI32_TRUE, a otherwise (without branching).
 * @req{CT_053}
 */
SI32_ATTR_CONST si32_t si32_ct_cond_xor_f(const si32_t a, const si32_t b, const si32_bool_t cond);

/**
 * @brief Bitwise multiplexer: (a & mask) | (b & ~mask) in constant time.
 *
 * Selects bits from a where mask bits are 1 and from b where mask bits
 * are 0, performing the blend in unsigned arithmetic without branches.
 *
 * @param[in] a    Value selected where mask bits are 1.
 * @param[in] b    Value selected where mask bits are 0.
 * @param[in] mask Selection mask.
 * @return Blended result.
 * @req{CT_054}
 */
SI32_ATTR_CONST si32_t si32_ct_select_bit_f(const si32_t a, const si32_t b, const si32_t mask);

/**
 * @brief Constant-time array write: set arr[index] = value by scanning entire array.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in,out] arr   Array of values.
 * @param[in]     len   Length of the array.
 * @param[in]     index Index to write to (must be in [0, len)); if out of range, SI32_ERROR_OUT_OF_RANGE is returned.
 * @param[in]     value Value to write.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, arr[index] == value and all other elements are unchanged.
 * @post On any error return, arr is unchanged.
 * @req{CT_017}
 */
si32_error_t si32_ct_array_write_f(si32_t* const arr, const si32_t len, const si32_t index, const si32_t value);

/**
 * @brief Constant-time popcount (no lookup tables, no data-dependent branches).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a Value to inspect.
 * @return Number of 1-bits (0..32).
 * @req{CT_055}
 */
SI32_ATTR_CONST si32_t si32_ct_popcount_f(const si32_t a);

/**
 * @brief Securely zero an array of si32_t values with a compiler barrier.
 * @pre arr shall not be SI32_NULL_PTR (not validated by the function).
 * @param[in,out] arr Array to zero.
 * @param[in]     len Number of elements.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{CT_073}
 */
void si32_ct_zeroize_array_f(volatile si32_t* const arr, const si32_t len);

/**
 * @brief Reduce all bits to a single nonzero flag in constant time.
 *
 * Cascades OR-shift operations (v |= v >> 16, v |= v >> 8, ...)
 * to propagate any set bit to position 0, then extracts bit 0.
 *
 * @param[in] a Value to reduce.
 * @return 1 if any bit is set, 0 otherwise.
 * @req{CT_056}
 */
SI32_ATTR_CONST si32_t si32_ct_reduce_or_f(const si32_t a);

/**
 * @brief Volatile read barrier to prevent dead-store elimination.
 *
 * Reads through a volatile-qualified pointer to ensure the compiler
 * does not optimise away the preceding store.
 *
 * @param[in] ptr Pointer to the value to read through a volatile barrier.
 * @pre ptr shall not be SI32_NULL_PTR (not validated by the function).
 * @return The value at *ptr.
 * @req{CT_057}
 */
si32_t si32_ct_barrier_f(const volatile si32_t* const ptr);

/**
 * @brief Constant-time equality of two byte values (0..255).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First byte value.
 * @param[in] b Second byte value.
 * @return SI32_TRUE if (a & 0xFF) == (b & 0xFF), SI32_FALSE otherwise.
 * @req{CT_018}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_byte_eq_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time sign-bit check (negative test).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if a < 0, SI32_FALSE otherwise.
 * @req{CT_019}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_is_negative_f(const si32_t a);

/**
 * @brief Constant-time conditional bulk copy: dst[i] = src[i] if cond is true.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[out]    dst  Destination array; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @param[in]     src  Source array; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @param[in]     len  Number of elements.
 * @param[in]     cond Condition (SI32_TRUE to copy, SI32_FALSE to leave dst unchanged).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, dst[i] == src[i] for all i (if cond == SI32_TRUE) or dst is unchanged.
 * @post On any error return, dst is unchanged.
 * @req{CT_020}
 */
si32_error_t si32_ct_conditional_copy_array_f(si32_t* const dst, const si32_t* const src, const si32_t len,
                                              const si32_bool_t cond);

/**
 * @brief Constant-time multiplication: no early-exit optimization.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First factor.
 * @param[in] b Second factor.
 * @return a * b (wrapping on overflow).
 * @req{CT_080}
 */
SI32_ATTR_CONST si32_t si32_ct_mul_f(const si32_t a, const si32_t b);

/**
 * @brief Constant-time division by power-of-2: a >> shift without variable-time div.
 *
 * Performs arithmetic right-shift by the given amount, which is equivalent to
 * dividing by a power of two. The operation executes in constant time with no
 * data-dependent branches.
 *
 * @param[in] a     Value to divide.
 * @param[in] shift Log2 of divisor (0..31).
 * @return a / (1 << shift) (arithmetic shift).
 * @req{CT_081}
 */
SI32_ATTR_CONST si32_t si32_ct_div_pow2_f(const si32_t a, const si32_t shift);

/**
 * @brief Constant-time modulus by power-of-2: a & ((1 << shift) - 1).
 *
 * Computes the remainder of division by a power of two using a bitmask
 * operation. The operation executes in constant time with no data-dependent
 * branches.
 *
 * @param[in] a     Value.
 * @param[in] shift Log2 of divisor (0..31).
 * @return a mod (1 << shift).
 * @req{CT_059}
 */
SI32_ATTR_CONST si32_t si32_ct_mod_pow2_f(const si32_t a, const si32_t shift);

/**
 * @brief Constant-time power-of-two check: no branching.
 *
 * Tests whether the value is an exact power of two using bitwise arithmetic.
 * The check executes in constant time with no data-dependent branches,
 * making it safe for use in security-sensitive contexts.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if a is a power of two (and a > 0), SI32_FALSE otherwise.
 * @req{CT_021}
 */
SI32_ATTR_CONST si32_bool_t si32_ct_is_power_of_two_f(const si32_t a);

/**
 * @brief Constant-time 3-way select based on sign of selector.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] neg_val  Value returned if selector < 0.
 * @param[in] zero_val Value returned if selector == 0.
 * @param[in] pos_val  Value returned if selector > 0.
 * @param[in] selector Sign-determining value.
 * @return One of neg_val, zero_val, or pos_val.
 * @req{CT_061}
 */
SI32_ATTR_CONST si32_t si32_ct_select_3way_f(const si32_t neg_val, const si32_t zero_val, const si32_t pos_val,
                                             const si32_t selector);

/**
 * @brief Constant-time table lookup: scans all entries to avoid cache-timing leaks.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] table Array of values.
 * @param[in] len   Number of entries in table.
 * @param[in] index Index to look up (must be in [0, len-1]).
 * @return table[index] fetched in constant time.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{CT_082}
 */
SI32_ATTR_PURE si32_t si32_ct_lookup_table_f(const si32_t* const table, const si32_t len, const si32_t index);

/**
 * @brief Constant-time conditional OR: returns a | b if cond, else a.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a    Base value.
 * @param[in] b    Value to OR in.
 * @param[in] cond Condition (SI32_TRUE to OR, SI32_FALSE to keep a).
 * @return a | (b & mask_from_cond).
 * @req{CT_062}
 */
SI32_ATTR_CONST si32_t si32_ct_cond_or_f(const si32_t a, const si32_t b, const si32_bool_t cond);

/**
 * @brief Constant-time minimum of three values (branchless).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @return Minimum of a, b, and c.
 * @req{CT_063}
 */
SI32_ATTR_CONST si32_t si32_ct_min3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Constant-time maximum of three values (branchless).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @return Maximum of a, b, and c.
 * @req{CT_064}
 */
SI32_ATTR_CONST si32_t si32_ct_max3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Constant-time median of three values (branchless).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @return Median of a, b, and c.
 * @req{CT_065}
 */
SI32_ATTR_CONST si32_t si32_ct_median3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Constant-time symmetric clamp to [-limit, +limit] (branchless).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] value Value to clamp.
 * @param[in] limit Symmetric bound (must be >= 0).
 * @return Clamped value.
 * @req{CT_066}
 */
SI32_ATTR_CONST si32_t si32_ct_clamp_symmetric_f(const si32_t value, const si32_t limit);

/**
 * @brief Constant-time array equality comparison (resists timing attacks).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a   Pointer to first array.
 * @param[in] b   Pointer to second array.
 * @param[in] len Number of elements to compare.
 * @return SI32_TRUE if all elements are equal, SI32_FALSE otherwise.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{CT_022}
 */
SI32_ATTR_PURE si32_bool_t si32_ct_eq_array_f(const si32_t* const a, const si32_t* const b, const si32_t len);

/**
 * @brief Constant-time lexicographic comparison of two arrays.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a   Pointer to first array.
 * @param[in] b   Pointer to second array.
 * @param[in] len Number of elements to compare.
 * @return SI32_LESS, SI32_EQUAL, or SI32_GREATER.
 * @req{CT_023}
 */
SI32_ATTR_PURE si32_comparison_t si32_ct_lex_cmp_array_f(const si32_t* const a, const si32_t* const b,
                                                         const si32_t len);

/**
 * @brief Constant-time 2-to-1 multiplexer (branchless).
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] cond Condition: SI32_TRUE selects a, SI32_FALSE selects b.
 * @param[in] a    Value returned when cond is true.
 * @param[in] b    Value returned when cond is false.
 * @return a if cond is true, b otherwise.
 * @req{CT_068}
 */
SI32_ATTR_CONST si32_t si32_ct_mux_f(const si32_bool_t cond, const si32_t a, const si32_t b);

/**
 * @brief Constant-time byte-array equality.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] a   First byte buffer.
 * @param[in] b   Second byte buffer.
 * @param[in] len Number of bytes.
 * @return SI32_TRUE if equal, SI32_FALSE otherwise.
 * @note Complexity: O(n) where n is the input count/size.
 * @req{CT_024}
 */
SI32_ATTR_PURE si32_bool_t si32_ct_eq_bytes_f(const si32_u8_t* const a, const si32_u8_t* const b, const si32_t len);

/**
 * @brief Comparison of limb arrays in most-significant-first order (variable-time).
 *
 * Compares two limb arrays in most-significant-first order.
 * @warning This function is NOT constant-time. The implementation uses
 *          early-return branches on the first differing limb; execution
 *          time can reveal the position of the first mismatch. Do not
 *          use in timing-sensitive security contexts.
 *
 * @param[in] a     First array.
 * @param[in] b     Second array.
 * @param[in] count Number of limbs.
 * @return Lexicographic comparison result.
 * @req{CT_025}
 */
SI32_ATTR_PURE si32_comparison_t si32_ct_cmp_limb_array_f(const si32_t* const a, const si32_t* const b,
                                                          const si32_t count);

/**
 * @brief Constant-time conditional swap of two limb arrays.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in,out] a     First limb array; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @param[in,out] b     Second limb array; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @param[in]     count Number of limbs.
 * @param[in]     swap  Whether to swap.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, arrays are swapped (if swap == SI32_TRUE) or unchanged.
 * @post On any error return, both arrays are unchanged.
 * @req{CT_026}
 */
si32_error_t si32_ct_cond_swap_limb_array_f(si32_t* const a, si32_t* const b, const si32_t count,
                                            const si32_bool_t swap);

/**
 * @brief Constant-time selection between two limb arrays.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in]  a        First array.
 * @param[in]  b        Second array.
 * @param[in]  count    Number of limbs.
 * @param[in]  take_a   Whether to select @p a.
 * @param[out] result   Output array; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, result[] == a[] (if take_a == SI32_TRUE) or result[] == b[].
 * @post On any error return, result is unchanged.
 * @req{CT_027}
 */
si32_error_t si32_ct_select_limb_array_f(const si32_t* const a, const si32_t* const b, const si32_t count,
                                         const si32_bool_t take_a, si32_t* const result);

/**
 * @brief Scan for the first non-zero element in an array (variable-time).
 *
 * Scans the array for the first non-zero element.
 * @warning This function is NOT constant-time. The implementation uses
 *          an early-return branch on the first non-zero element;
 *          execution time can reveal the position of the match. Do not
 *          use in timing-sensitive security contexts.
 *
 * @param[in]  values Array of values.
 * @param[in]  count  Number of elements.
 * @param[out] result Pointer to store the first non-zero index; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_NOT_FOUND.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result holds the index of the first non-zero element.
 * @post On any error return, *result is unchanged.
 * @req{CT_028}
 */
si32_error_t si32_ct_find_first_nonzero_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Constant-time popcount over a bitmap represented by word array.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in]  words      Bitmap words.
 * @param[in]  word_count Number of words.
 * @param[out] result     Pointer to store the total number of set bits; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result contains the total count of set bits across all words.
 * @post On any error return, *result is unchanged.
 * @req{CT_029}
 */
si32_error_t si32_ct_bitmap_popcount_f(const si32_t* const words, const si32_t word_count, si32_t* const result);

/**
 * @brief Return all-ones mask if @p a is zero, else all-zero mask.
 *
 * Uses cascading OR-shifts and XOR to detect zero without branches,
 * then expands the flag to a full 32-bit mask (-1 or 0).
 *
 * @param[in] a Input value.
 * @return Branchless zero-equality mask.
 * @req{CT_083}
 */
SI32_ATTR_CONST si32_t si32_ct_mask_eq_zero_f(const si32_t a);

/**
 * @brief Return all-ones mask if @p a is less than @p b, else all-zero mask.
 *
 * Uses 64-bit widening subtraction to extract the sign bit and expands
 * it to a full 32-bit all-ones or all-zero mask without branches.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return 0xFFFFFFFF (all-ones) if a < b, 0x00000000 (all-zero) otherwise.
 * @req{CT_084}
 */
SI32_ATTR_CONST si32_t si32_ct_mask_lt_f(const si32_t a, const si32_t b);

/**
 * @brief Reduce an array by XOR in constant time.
 *
 * Accumulates XOR of all array elements into a single word.
 *
 * @param[in]  values   Input array.
 * @param[in]  count    Number of elements.
 * @param[out] result   Pointer to store XOR reduction; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result == XOR of all elements in values[].
 * @post On any error return, *result is unchanged.
 * @req{CT_030}
 */
si32_error_t si32_ct_reduce_xor_array_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Count non-zero elements in an array in constant time.
 *
 * Scans all elements using branchless reduce-or to count non-zero words.
 *
 * @param[in]  values   Input array.
 * @param[in]  count    Number of elements.
 * @param[out] result   Pointer to store non-zero count; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result contains the count of non-zero elements.
 * @post On any error return, *result is unchanged.
 * @req{CT_031}
 */
si32_error_t si32_ct_count_nonzero_f(const si32_t* const values, const si32_t count, si32_t* const result);

/**
 * @brief Find first mismatch index between two arrays (variable-time).
 *
 * Scans for the first index where left[i] != right[i].
 * @warning This function is NOT constant-time. The implementation uses
 *          an early-return branch on the first mismatch; execution time
 *          can reveal the mismatch position. Do not use in timing-sensitive
 *          security contexts.
 *
 * @param[in]  left     First array.
 * @param[in]  right    Second array.
 * @param[in]  count    Number of elements.
 * @param[out] result   Pointer to store first mismatch index; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_NOT_FOUND.
 * @post On success, *result holds the index of the first mismatch.
 * @post On any error return, *result is unchanged.
 * @req{CT_032}
 */
si32_error_t si32_ct_find_mismatch_index_f(const si32_t* const left, const si32_t* const right, const si32_t count,
                                           si32_t* const result);

/**
 * @brief Find first set bit in a bitmap (variable-time).
 *
 * Scans words in order; within each word, the bit search is branchless.
 * @warning This function is NOT constant-time. The implementation exits
 *          early at the first non-zero word, so execution time can reveal
 *          the word containing the first set bit. Do not use in
 *          timing-sensitive security contexts.
 *
 * @param[in]  words       Bitmap words.
 * @param[in]  word_count  Number of words.
 * @param[out] result      Pointer to store bit index; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_NOT_FOUND.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, *result holds the bit index of the first set bit.
 * @post On any error return, *result is unchanged.
 * @req{CT_033}
 */
si32_error_t si32_ct_bitmap_find_first_set_f(const si32_t* const words, const si32_t word_count, si32_t* const result);

/**
 * @brief Find first clear bit in a bitmap (variable-time).
 *
 * Scans words in order; within each word, the bit search is branchless.
 * @warning This function is NOT constant-time. The implementation exits
 *          early at the first non-full word, so execution time can reveal
 *          the word containing the first clear bit. Do not use in
 *          timing-sensitive security contexts.
 *
 * @param[in]  words       Bitmap words.
 * @param[in]  word_count  Number of words.
 * @param[out] result      Pointer to store bit index; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_NOT_FOUND.
 * @post On success, *result holds the bit index of the first clear bit.
 * @post On any error return, *result is unchanged.
 * @req{CT_034}
 */
si32_error_t si32_ct_bitmap_find_first_clear_f(const si32_t* const words, const si32_t word_count,
                                               si32_t* const result);

/** @} */

#endif /* SI32_CONSTANT_TIME_H */
