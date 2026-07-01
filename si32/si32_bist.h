// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_bist.h
 * @brief Built-in self-test patterns: RAM march, CRC flash check, and register verify.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Power-on and periodic built-in self-test (BIST) pattern generators for
 * verifying RAM, ROM/NVM, CPU ALU, and register integrity without
 * external test equipment.  This header provides operations to:
 *
 *  - generate March-C- RAM test patterns for a given word address;
 *  - produce walking-ones and walking-zeros register test vectors;
 *  - compute address-as-data patterns for memory uniqueness checks;
 *  - accumulate ROM/NVM integrity checksums one word at a time;
 *  - validate canary / magic-number constants in constant time;
 *  - verify complemented safety copies and dual-store equality;
 *  - measure remaining stack watermark depth;
 *  - perform deterministic CPU ALU and multiplier self-tests against
 *    pre-computed golden values.
 *
 * All generators are stateless and produce deterministic outputs from
 * their step/address parameters, enabling both sequential and random-
 * access test scheduling.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_BIST_H
#define SI32_BIST_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup bist Built-In Self-Test Primitives
 *  @brief Integer building blocks for CPU/RAM/ROM self-tests required by
 *         DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, and
 *         NASA NPR 7150.2 Class A.
 *
 *  These functions are purely computational -- they do not perform memory
 *  accesses on their own.  The caller drives the test loop and feeds each
 *  word to the appropriate helper.  This keeps the helpers portable and
 *  suitable for placement in a dedicated tested memory region.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_diag.h
 *  @see si32_health.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                 | Effect                       | Detection                      | Mitigation                        |
 *  |------------------------------|------------------------------|--------------------------------|-----------------------------------|
 *  | BIST pass on faulty hardware | Latent defect undetected     | Periodic re-test and diversity | Cross-check with external test    |
 *  | BIST false failure           | Unnecessary safe-state entry | Retry / confirmation test      | Require N consecutive failures    |
 *  | NULL pointer passed          | No test result stored        | NULL check at entry            | Return SI32_ERROR_NULL_POINTER    |
 *  | Incomplete coverage          | Hardware fault escapes       | Coverage analysis              | Supplement with external patterns |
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
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, output parameters contain a valid, deterministic result.
 */
/* clang-format on */

/* --- RAM test pattern helpers -------------------------------------------- */

/**
 * @brief Compute the expected March-C- RAM test pattern for one word.
 *
 * March-C- uses six passes over each memory location.  This function
 * returns the value that @b shall be written to (or read back from) the
 * word at address @p address during pass @p pass_index according to the
 * standard March-C- sequence:
 *
 *   Pass 0 -- write 0x00000000  (^W0)
 *   Pass 1 -- read 0, write 1   (^R0W1)
 *   Pass 2 -- read 1, write 0   (^R1W0)
 *   Pass 3 -- read 0, write 1   (vR0W1)
 *   Pass 4 -- read 1, write 0   (vR1W0)
 *   Pass 5 -- read 0            (vR0)
 *
 * The address is used to determine the background pattern polarity when
 * a checkerboard (address-sensitive) variant is requested via
 * @p checkerboard = SI32_TRUE.
 *
 * @param[in]  address      Word-aligned address index of the location under test.
 * @param[in]  pass_index   March pass index (0..5). If pass_index < 0 or > 5, SI32_ERROR_OUT_OF_RANGE is returned.
 * @param[in]  checkerboard SI32_TRUE to use address-derived polarity inversion.
 * @param[out] pattern      Pointer to store the expected 32-bit pattern.
 * @param[out] is_write     Pointer to store SI32_TRUE if this pass step writes.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (pass_index < 0 or pass_index > 5).
 * @post On success, *pattern and *is_write are set to the correct March-C- values.
 * @post On any error return, *pattern and *is_write are unchanged.
 * @req{BIST_001}
 */
si32_error_t si32_bist_march_c_pattern_f(const si32_t address, const si32_t pass_index, const si32_bool_t checkerboard,
                                         si32_t* const pattern, si32_bool_t* const is_write);

/**
 * @brief Generate the walking-1s test pattern for register bit @p step.
 *
 * Returns a word with exactly one bit set at position @p step (0 = LSB).
 * Used to verify that each bit of a CPU register or I/O register can be
 * independently set.
 *
 * @param[in] step Bit position to set (0..31).
 * @return 1 << step.  If step > 31, returns 0 (undefined bit position).
 * @req{BIST_001}
 */
SI32_ATTR_CONST si32_t si32_bist_walking_ones_f(const si32_t step);

/**
 * @brief Generate the walking-0s test pattern for register bit @p step.
 *
 * Returns a word with all bits set except bit @p step (0 = LSB).
 * Used to verify that each bit of a CPU register or I/O register can be
 * independently cleared.
 *
 * @param[in] step Bit position to clear (0..31).
 * @return ~(1 << step).  If step > 31, returns ~0.
 * @req{BIST_001}
 */
SI32_ATTR_CONST si32_t si32_bist_walking_zeros_f(const si32_t step);

/**
 * @brief Generate an address-as-data test pattern from an address.
 *
 * Returns a value derived from @p address by mixing its bits so that
 * adjacent addresses produce distinct patterns.  Useful for detecting
 * address decoder faults (e.g. stuck address lines).
 *
 * @param[in] address Word-aligned address index.
 * @return Mixed address pattern (deterministic function of address).
 * @req{BIST_001}
 */
SI32_ATTR_CONST si32_t si32_bist_address_pattern_f(const si32_t address);

/* --- ROM/NVM checksum helpers -------------------------------------------- */

/**
 * @brief Accumulate one word into a ROM/NVM integrity checksum.
 *
 * Performs a wrapping unsigned addition of @p word to @p acc.
 * The checksum wraps on overflow by design (unsigned semantics).
 *
 * @param[in]  acc    Current accumulator value.
 * @param[in]  word   Next data word to accumulate.
 * @param[out] result Pointer to store the updated accumulator.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the updated checksum accumulator.
 * @post On any error return, *result is unchanged.
 * @req{BIST_002}
 */
si32_error_t si32_bist_checksum_step_f(const si32_t acc, const si32_t word, si32_t* const result);

/* --- Safety-copy and canary verification ---------------------------------- */

/**
 * @brief Constant-time canary / magic-number validation.
 *
 * Compares @p value against @p expected using direct equality.
 * Used for stack overflow guards and ROM header magic words.
 *
 * @param[in] value    Value to validate (e.g. stack canary read-back).
 * @param[in] expected Expected reference value.
 * @return SI32_TRUE if values are equal, SI32_FALSE otherwise.
 * @req{BIST_003}
 */
SI32_ATTR_CONST si32_bool_t si32_bist_canary_check_f(const si32_t value, const si32_t expected);

/**
 * @brief Constant-time verify that @p value equals the bitwise complement of @p inv_copy.
 *
 * Safety-critical storage schemes sometimes store both a value and its
 * one's-complement (inverted copy) to detect single-event upsets.
 * This function checks `value == ~inv_copy` in constant time.
 *
 * @param[in] value    Original stored value.
 * @param[in] inv_copy Bitwise-inverted safety copy.
 * @return SI32_TRUE if the pair is consistent (constant-time), SI32_FALSE otherwise.
 * @req{BIST_004}
 */
SI32_ATTR_CONST si32_bool_t si32_bist_complement_pair_ok_f(const si32_t value, const si32_t inv_copy);

/**
 * @brief Constant-time verify that two safety copies are equal.
 *
 * Implemented without data-dependent branches or memory access patterns to
 * resist timing side-channel attacks. The execution path is identical
 * regardless of input values, assuming the compiler does not introduce
 * secret-dependent optimizations.
 *
 * @param[in] original Primary stored value.
 * @param[in] copy     Secondary redundant copy.
 * @return SI32_TRUE if equal (constant-time), SI32_FALSE otherwise.
 * @req{BIST_001}
 */
SI32_ATTR_CONST si32_bool_t si32_bist_redundant_copy_ok_f(const si32_t original, const si32_t copy);

/* --- Stack watermark helpers --------------------------------------------- */

/**
 * @brief Count the number of untouched watermark words in a stack canary region.
 *
 * The stack is assumed to have been pre-filled with @p pattern at startup.
 * This function counts from index 0 how many consecutive words still hold
 * the original pattern (i.e. have never been written by stack growth).
 *
 * @param[in]  pattern     Expected fill pattern.
 * @param[in]  stack       Pointer to the base of the watermarked region.
 * @param[in]  count       Number of words in the watermarked region (must be > 0).
 * @param[out] result      Pointer to store the count of untouched words.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(count) in the worst case.
 * @post On success, *result contains the number of untouched watermark words.
 * @post On any error return, *result is unchanged.
 * @req{BIST_001}
 */
si32_error_t si32_bist_stack_watermark_remaining_f(const si32_t pattern, const si32_t* const stack, const si32_t count,
                                                   si32_t* const result);

/* --- CPU ALU self-test --------------------------------------------------- */

/**
 * @brief Perform a deterministic CPU ALU self-test and compare to a golden value.
 *
 * Exercises ADD, XOR, and AND operations with known operands
 * and accumulates a result that is compared to a pre-computed golden value.
 * If the result matches, the ALU is functioning correctly for those operations.
 *
 * This function does not require external data -- it is self-contained and
 * can be placed in an independently checksummed code section.
 *
 * @param[out] result Pointer to store SI32_TRUE if the ALU self-test passed.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains SI32_TRUE if the ALU self-test passed, SI32_FALSE otherwise.
 * @post On any error return, *result is unchanged.
 * @req{BIST_001}
 */
si32_error_t si32_bist_cpu_alu_test_f(si32_bool_t* const result);

/**
 * @brief Perform a deterministic CPU multiplier self-test.
 *
 * Exercises signed 32-bit multiplication with a set of known operand
 * pairs, accumulates the results, and compares against a golden value.
 *
 * @param[out] result Pointer to store SI32_TRUE if the multiplier self-test passed.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains SI32_TRUE if the multiplier self-test passed, SI32_FALSE otherwise.
 * @post On any error return, *result is unchanged.
 * @req{BIST_001}
 */
si32_error_t si32_bist_cpu_mul_test_f(si32_bool_t* const result);

/** @} */

#endif /* SI32_BIST_H */
