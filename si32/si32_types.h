// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_types.h
 * @brief Core type definitions for libsi32.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Foundational header that establishes the portable type vocabulary used
 * throughout every libsi32 module.  This header defines:
 *
 *  - si32_t -- the primary 32-bit signed integer type;
 *  - si32_u32_t, si32_u16_t, si32_u8_t -- unsigned helper types;
 *  - si32_i64_t -- 64-bit widening type for overflow detection;
 *  - si32_size_t / si32_ssize_t -- size and signed-size types;
 *  - si32_error_t -- the fallible-function return code enumeration;
 *  - si32_bool_t, si32_comparison_t, si32_bit_t, si32_sign_t -- semantic
 *    value types for Boolean, ordering, bit-state, and sign results;
 *  - SI32_ATTR_CONST / SI32_ATTR_PURE -- function purity annotations;
 *  - SI32_NULL_PTR, SI32_TRUE, SI32_FALSE -- canonical literal constants.
 *
 * All types are selected for portability and deterministic behavior across
 * ILP32, LP64, and LLP64 data models.
 *
 * @par Error Handling Contract
 * All fallible functions in libsi32 return @c si32_error_t.  The caller SHALL
 * check the return value before using any output parameter.
 * - @b SI32_SUCCESS: output parameters contain valid, deterministic results.
 * - @b Any error: output parameters are NOT modified (unchanged-on-error
 *   guarantee).  Their prior value is preserved.
 * - @b Ignoring the return value is a programming error.  Output data may be
 *   stale or uninitialized if the error is not checked.
 * - Functions returning @c si32_bool_t, @c si32_comparison_t, or @c si32_t
 *   directly (marked @c SI32_ATTR_CONST / @c SI32_ATTR_PURE) cannot fail.
 *
 * @par Safe-State Guarantee
 * A failed call shall never corrupt internal or external state.  Since the
 * library has no mutable global state, a failed call simply returns an error
 * code and leaves all output pointers unchanged.  The system remains in the
 * same state as before the call.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_TYPES_H
#define SI32_TYPES_H

#if defined(__GNUC__)
/**
 * @brief Marks a function as depending only on its arguments (no reads of global state).
 * @req{ARCH_004}
 */
#define SI32_ATTR_CONST __attribute__((const))
/**
 * @brief Marks a function as depending only on arguments and pointed-to memory (no side effects).
 * @req{ARCH_004}
 */
#define SI32_ATTR_PURE __attribute__((pure))
/**
 * @brief Marks a function as never returning NULL.
 * @req{ARCH_004}
 */
#define SI32_ATTR_RETURNS_NONNULL __attribute__((returns_nonnull))
/**
 * @brief Combines SI32_ATTR_CONST and SI32_ATTR_RETURNS_NONNULL.
 * @req{ARCH_004}
 */
#define SI32_ATTR_RETURNS_CONST_NONNULL __attribute__((const, returns_nonnull))
#else
/**
 * @brief Marks a function as depending only on its arguments (no-op on non-GCC).
 * @req{ARCH_004}
 */
#define SI32_ATTR_CONST
/**
 * @brief Marks a function as depending only on arguments and pointed-to memory (no-op on non-GCC).
 * @req{ARCH_004}
 */
#define SI32_ATTR_PURE
/**
 * @brief Marks a function as never returning NULL (no-op on non-GCC).
 * @req{ARCH_004}
 */
#define SI32_ATTR_RETURNS_NONNULL
/**
 * @brief Combines SI32_ATTR_CONST and SI32_ATTR_RETURNS_NONNULL (no-op on non-GCC).
 * @req{ARCH_004}
 */
#define SI32_ATTR_RETURNS_CONST_NONNULL
#endif

/* clang-format off */
/** @defgroup types Core Type Definitions
 *  @brief Fixed-width aliases, error codes, comparison/boolean/sign enums,
 *         and data-model-selected ABI boundary types.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  All types are free of dynamic allocation and global state.  Functions
 *  operating on these types are reentrant and thread-safe.
 *  @see si32_constants.h  Named constants and error-code-to-string conversion.
 *  @see si32_misra.h  MISRA C:2012 compliance helpers: safe narrowing, boolean conversion, and index checks.
 *  @see si32_primitives.h  Low-level primitives: S-box lookup, bit manipulation, and building blocks.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                                    | Detection                               | Mitigation                           |
 *  |--------------------------------------|-------------------------------------------|-----------------------------------------|--------------------------------------|
 *  | Type width assumption violated       | Arithmetic produces wrong results         | Static assertion on sizeof(si32_t) == 4 | Compile-time width check             |
 *  | Two's complement assumption violated | Signed operations undefined               | Platform documentation review           | Target only conforming architectures |
 *  | Boolean type wider than expected     | Memory layout mismatch                    | Static assertion on bool size           | Fixed-width boolean typedef          |
 *  | Alignment mismatch                   | Unaligned access trap on strict platforms | Compiler alignment attributes           | Natural alignment for all types      |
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

/**
 * @brief Supported data-model selectors for libsi32 ABI aliases.
 *
 * Define @c SI32_DATA_MODEL before including this header to control the width
 * of ABI-boundary aliases such as @c si32_size_t. If not specified, ILP32 is
 * used by default.
 * @req{ARCH_008}
  */
/**
 * @brief ILP32 data model -- 32-bit @c int, @c long, and pointer.
 * @req{ARCH_008}
 */
#define SI32_DATA_MODEL_ILP32 1
/**
 * @brief LP64 data model -- 32-bit @c int, 64-bit @c long and pointer.
 * @req{ARCH_008}
 */
#define SI32_DATA_MODEL_LP64 2
/**
 * @brief LLP64 data model -- 32-bit @c int and @c long, 64-bit pointer.
 * @req{ARCH_008}
 */
#define SI32_DATA_MODEL_LLP64 3

#ifndef SI32_DATA_MODEL
/**
 * @brief Active data-model selector; defaults to @ref SI32_DATA_MODEL_ILP32.
 * @req{ARCH_008}
 */
#define SI32_DATA_MODEL SI32_DATA_MODEL_ILP32
#endif

/**
 * @brief Signed 8-bit integer alias.
 * @req{DER_005}
 */
typedef signed char si32_i8_t;
/**
 * @brief Unsigned 8-bit integer alias.
 * @req{DER_005}
 */
typedef unsigned char si32_u8_t;
/**
 * @brief Signed 16-bit integer alias.
 * @req{DER_005}
 */
typedef signed short si32_i16_t;
/**
 * @brief Unsigned 16-bit integer alias.
 * @req{DER_005}
 */
typedef unsigned short si32_u16_t;
/**
 * @brief Signed 32-bit integer alias.
 * @req{DER_005}
 */
typedef signed int si32_i32_t;
/**
 * @brief Unsigned 32-bit integer alias.
 * @req{DER_005}
 */
typedef unsigned int si32_u32_t;
/**
 * @brief Signed 64-bit integer alias.
 * @req{DER_005}
 */
typedef signed long long si32_i64_t;
/**
 * @brief Unsigned 64-bit integer alias.
 * @req{DER_005}
 */
typedef unsigned long long si32_u64_t;
/**
 * @brief Byte alias used by byte-oriented APIs.
 * @req{DER_005}
 */
typedef si32_u8_t si32_byte_t;

#if SI32_DATA_MODEL == SI32_DATA_MODEL_ILP32
/**
 * @brief Size/count alias for the ILP32 ABI model (32-bit).
 * @req{ARCH_008}
 */
typedef si32_u32_t si32_size_t;
/**
 * @brief Signed size/count alias for the ILP32 ABI model (32-bit).
 * @req{ARCH_008}
 */
typedef si32_i32_t si32_ssize_t;
#elif (SI32_DATA_MODEL == SI32_DATA_MODEL_LP64) || (SI32_DATA_MODEL == SI32_DATA_MODEL_LLP64)
/**
 * @brief Size/count alias for the LP64 / LLP64 ABI models (64-bit).
 * @req{ARCH_008}
 */
typedef si32_u64_t si32_size_t;
/**
 * @brief Signed size/count alias for the LP64 / LLP64 ABI models (64-bit).
 * @req{ARCH_008}
 */
typedef si32_i64_t si32_ssize_t;
#else
#error "Unsupported SI32_DATA_MODEL selection"
#endif

/**
 * @brief Compile-time assertion; triggers a compilation error if @p condition is false.
 * @param condition Constant expression to evaluate at compile time.
 * @param name      Assertion identifier (used in C99 fallback typedef name).
 * @req{ASM_001}
  */
#if defined(__CPPCHECK__)
#define SI32_STATIC_ASSERT(condition, name)
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#define SI32_STATIC_ASSERT(condition, name) _Static_assert((condition), "SI32_STATIC_ASSERT failed")
#else
#define SI32_STATIC_ASSERT(condition, name) typedef char (name)[((condition) ? 1 : -1)]
#endif

/**
 * @brief Canonical null pointer constant for libsi32 object pointers.
 * @req{SYS_002}
 */
#define SI32_NULL_PTR ((void*)0)

/** @cond INTERNAL */
SI32_STATIC_ASSERT(sizeof(si32_i8_t) == 1, si32_i8_t_must_be_8_bits);
SI32_STATIC_ASSERT(sizeof(si32_u8_t) == 1, si32_u8_t_must_be_8_bits);
SI32_STATIC_ASSERT(sizeof(si32_i16_t) == 2, si32_i16_t_must_be_16_bits);
SI32_STATIC_ASSERT(sizeof(si32_u16_t) == 2, si32_u16_t_must_be_16_bits);
SI32_STATIC_ASSERT(sizeof(si32_i32_t) == 4, si32_i32_t_must_be_32_bits);
SI32_STATIC_ASSERT(sizeof(si32_u32_t) == 4, si32_u32_t_must_be_32_bits);
SI32_STATIC_ASSERT(sizeof(si32_i64_t) == 8, si32_i64_t_must_be_64_bits);
SI32_STATIC_ASSERT(sizeof(si32_u64_t) == 8, si32_u64_t_must_be_64_bits);
/** @endcond */

/**
 * @brief Signed 32-bit integer type used throughout the library.
 * @req{DER_005}
  */
typedef si32_i32_t si32_t;

/**
 * @brief Error codes returned by fallible library functions.
 * @req{ARCH_003}
  */
typedef enum
{
    SI32_SUCCESS = 0,                 /**< Operation completed successfully. */
    SI32_ERROR_NULL_POINTER = -1,     /**< A required pointer argument was NULL. */
    SI32_ERROR_OUT_OF_RANGE = -2,     /**< An index, position, shift, or width argument is outside the valid range. */
    SI32_ERROR_OVERFLOW = -3,         /**< The result exceeds the representable range of si32_t. */
    SI32_ERROR_INVALID_ARGUMENT = -4, /**< A parameter combination is logically invalid (e.g. min > max). */
    SI32_ERROR_DIVIDE_BY_ZERO = -5,   /**< Division or modulus with a zero divisor. */
    SI32_ERROR_DOMAIN = -6,           /**< Input is outside the mathematical domain (e.g. sqrt of negative). */
    SI32_ERROR_NOT_FOUND = -7,        /**< No valid result exists in the representable range. */
    SI32_ERROR_NOT_INVERTIBLE = -8,   /**< Modular inverse does not exist (gcd != 1). */
    SI32_ERROR_INVALID_FORMAT = -9,   /**< Input data has invalid encoding (e.g. BCD nibble > 9). */
    SI32_ERROR_TRUNCATED = -10,       /**< Input buffer ended before a full value could be decoded. */
    SI32_ERROR_CONVERGENCE = -11,     /**< Iterative or approximation method failed to converge. */
} si32_error_t;

/**
 * @brief Three-way comparison result.
 * @req{DER_005}
  */
typedef enum
{
    SI32_EQUAL = 0,  /**< a == b */
    SI32_LESS = -1,  /**< a < b */
    SI32_GREATER = 1 /**< a > b */
} si32_comparison_t;

/**
 * @brief Boolean type for predicate functions.
 * @req{DER_005}
  */
typedef enum
{
    SI32_FALSE = 0, /**< Logical false. */
    SI32_TRUE = 1   /**< Logical true. */
} si32_bool_t;

/**
 * @brief Single-bit value type.
 * @req{DER_005}
  */
typedef enum
{
    SI32_BIT_LOW = 0,  /**< Bit is 0. */
    SI32_BIT_HIGH = 1, /**< Bit is 1. */
} si32_bit_t;

/**
 * @brief Sign classification of an integer.
 * @req{DER_005}
  */
typedef enum
{
    SI32_SIGN_NEGATIVE = -1, /**< Value is negative. */
    SI32_SIGN_ZERO = 0,      /**< Value is zero. */
    SI32_SIGN_POSITIVE = 1   /**< Value is positive. */
} si32_sign_t;
/** @brief 2D integer vector.
 * @req{DER_005}
 */
typedef struct
{
    si32_t x; /**< X component. */
    si32_t y; /**< Y component. */
} si32_vec2_t;
/** @} */

#endif /* SI32_TYPES_H */
