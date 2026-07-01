// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_integrity.h
 * @brief Software self-integrity and control-flow checking primitives.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Runtime control-flow integrity and execution-time monitoring for
 * detecting silent corruption, skipped code paths, and timing
 * violations.  This header provides operations to:
 *
 *  - record control-flow checkpoints into a running XOR signature;
 *  - verify accumulated signatures against golden references;
 *  - advance strictly-ordered checkpoint sequence counters;
 *  - consume and replenish WCET execution-time budgets;
 *  - emit severity-tagged runtime assertions;
 *  - mark unreachable paths and return fatal error codes;
 *  - compute golden reference signatures for expected checkpoint
 *    sequences.
 *
 * All functions are stateless single-step operations; the caller owns
 * the signature accumulator, counter, and budget variables.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_INTEGRITY_H
#define SI32_INTEGRITY_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup integrity Software Self-Integrity and Control-Flow Checking
 *  @brief DO-178C Level A / NPR 7150.2 Class A primitives for execution-path
 *         tracking, checkpoint sequencing, WCET budget monitoring, and
 *         assertion annotation.  All functions are pure and reentrant.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @see si32_e2e.h
 *  @see si32_error_coding.h
 *  @see si32_access.h  Access control: permission checks, lockstep comparison, and role validation.
 *  @see si32_protected.h  Complemented-pair and multi-copy protected variable storage.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                      | Effect                       | Detection                     | Mitigation                     |
 *  |-----------------------------------|------------------------------|-------------------------------|--------------------------------|
 *  | Data corruption after CRC compute | Stale CRC does not match     | CRC verify fails              | Return SI32_ERROR_DOMAIN       |
 *  | Wrong polynomial used             | CRC mismatch on receiver     | Receiver uses same polynomial | Configuration management       |
 *  | NULL pointer passed               | No CRC computed              | NULL check at entry           | Return SI32_ERROR_NULL_POINTER |
 *  | Empty data (count == 0)           | Trivial CRC (seed unchanged) | Caller validates count > 0    | Document as precondition       |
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

/**
 * @brief Record a control-flow checkpoint into a running XOR signature.
 *
 * XORs @p checkpoint_id into *signature, producing a path-dependent accumulator
 * that can be compared against a golden reference at the end of a code path.
 * Use distinct non-zero IDs at every checkpoint.
 *
 * @param[in,out] signature     Running XOR signature accumulator.
 * @param[in]     checkpoint_id Unique non-zero identifier for this point.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *signature is unchanged.
 * @req{INT_001}
 */
si32_error_t si32_int_checkpoint_step_f(si32_t* const signature, si32_t checkpoint_id);

/**
 * @brief Verify a control-flow signature matches a golden reference.
 *
 * Returns SI32_TRUE when *signature == @p golden, indicating all expected
 * checkpoints were visited in order.
 *
 * @param[in] signature Pointer to the accumulated signature.
 * @param[in] golden    Expected signature value after the complete path.
 * @return SI32_TRUE if the path signature is correct, SI32_FALSE otherwise.
 * @req{INT_002}
 */
SI32_ATTR_PURE si32_bool_t si32_int_signature_ok_f(const si32_t* const signature, si32_t golden);

/**
 * @brief Reset a control-flow signature accumulator to zero.
 *
 * @param[out] signature Pointer to the signature to reset.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *signature is unchanged.
 * @req{INT_003}
 */
si32_error_t si32_int_signature_reset_f(si32_t* const signature);

/**
 * @brief Advance a strictly-ordered checkpoint counter.
 *
 * Verifies that @p observed_id == *expected_id, then increments *expected_id.
 * Returns SI32_ERROR_DOMAIN if the sequence is violated.
 *
 * @param[in,out] expected_id   Pointer to the next expected checkpoint ID.
 * @param[in]     observed_id   Checkpoint ID observed at this call site.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN,
 *         or SI32_ERROR_OVERFLOW (if *expected_id == INT32_MAX).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *expected_id is unchanged.
 * @req{INT_004}
 */
si32_error_t si32_int_sequence_step_f(si32_t* const expected_id, si32_t observed_id);

/**
 * @brief Consume a WCET execution budget and signal overrun.
 *
 * Subtracts @p cost from *remaining_budget.  Sets *overrun to SI32_TRUE when
 * the budget is exhausted (cost >= remaining); *remaining_budget is floored
 * at 0.  Negative @p cost values are clamped to 0 (no effect).
 *
 * @param[in,out] remaining_budget Pointer to remaining WCET budget (ticks).
 * @param[in]     cost             Cost of the current execution unit
 *                                 (negative values clamped to 0).
 * @param[out]    overrun          Set to SI32_TRUE if budget is exhausted.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *remaining_budget and *overrun are unchanged.
 * @req{INT_001}
 */
si32_error_t si32_int_wcet_consume_f(si32_t* const remaining_budget, si32_t cost, si32_bool_t* const overrun);

/**
 * @brief Replenish a WCET budget at the start of a new period.
 *
 * Sets *remaining_budget to @p capacity.  Validates that @p capacity > 0.
 *
 * @param[out] remaining_budget Pointer to receive the fresh budget.
 * @param[in]  capacity         Full-period WCET budget (must be > 0).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *remaining_budget is unchanged.
 * @req{INT_001}
 */
si32_error_t si32_int_wcet_replenish_f(si32_t* const remaining_budget, si32_t capacity);

/**
 * @brief Runtime assertion with severity tagging.
 *
 * Evaluates @p condition.  Returns SI32_SUCCESS when true; returns an error
 * code derived from @p severity_level when false:
 *  - 0 (info)    -> SI32_ERROR_NOT_FOUND
 *  - 1 (warning) -> SI32_ERROR_OUT_OF_RANGE
 *  - 2 (error)   -> SI32_ERROR_INVALID_ARGUMENT
 *  - 3+ (fatal)  -> SI32_ERROR_DOMAIN
 *
 * This enables the caller to dispatch to the appropriate fault handler
 * without branching on severity inline.
 *
 * @param[in] condition      Assertion predicate.
 * @param[in] severity_level Severity tag (0-3; values > 3 treated as fatal).
 * @return SI32_SUCCESS (condition is true); SI32_ERROR_NOT_FOUND (condition is false,
 *         severity 0); SI32_ERROR_OUT_OF_RANGE (condition is false, severity 1);
 *         SI32_ERROR_INVALID_ARGUMENT (condition is false, severity 2);
 *         SI32_ERROR_DOMAIN (condition is false, severity >= 3).
 * @req{INT_001}
 */
SI32_ATTR_CONST si32_error_t si32_int_assert_f(si32_bool_t condition, si32_t severity_level);

/**
 * @brief Mark a code path as unreachable and return a fatal error code.
 *
 * Provides a well-typed return from branches that must never execute (MISRA
 * Rule 15.7 / CERT C MSC12-C).  Always returns SI32_ERROR_DOMAIN so the
 * caller can propagate the fault.
 *
 * @return SI32_ERROR_DOMAIN unconditionally.
 * @req{INT_001}
 */
SI32_ATTR_CONST si32_error_t si32_int_unreachable_f(void);

/**
 * @brief Compute a Golden Reference Signature for a sequence of checkpoint IDs.
 *
 * XORs all IDs in @p ids[0..count-1] and writes the result to *golden.
 * Useful for pre-computing the expected signature offline.
 *
 * @param[in]  ids    Array of checkpoint IDs (none shall be zero).
 * @param[in]  count  Number of IDs in the array (> 0).
 * @param[out] golden Pointer to receive the computed golden signature.
 * @pre ids[i] != 0 for all i in [0, count-1]. (not validated by the function)
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *golden is unchanged.
 * @req{INT_001}
 */
si32_error_t si32_int_golden_compute_f(const si32_t* const ids, si32_t count, si32_t* const golden);

/** @} */
#endif /* SI32_INTEGRITY_H */
