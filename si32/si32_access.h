// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_access.h
 * @brief Access control: capability checks, privilege gating, lock-step redundancy, token-bucket rate limiting, and session identifier validation.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Access-control and authorization primitives for gating operations
 * behind capability and privilege checks.  This header provides
 * operations to:
 *
 *  - test whether a capability bitmask grants a required permission;
 *  - validate minimum privilege levels before sensitive operations;
 *  - compare lock-step redundant privilege tokens;
 *  - refill and consume token-bucket rate-limiter credits;
 *  - validate session identifiers for authenticity and freshness;
 *  - combine independent capability masks via meet/join operations.
 *
 * All checks are constant-time where noted, preventing timing-based
 * privilege inference attacks.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ACCESS_H
#define SI32_ACCESS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup access Access Control and Privilege Gating
 *  @brief CERT C / CWE-compliant helpers for capability bitmask checks,
 *         operation-mode gating, privilege-level validation, and lock-step
 *         software redundancy.  All functions are pure and reentrant.
 *
 *  All functions execute in constant time (O(1)).
 *
 *  @see si32_protected.h
 *  @see si32_integrity.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                                       | Effect                                       | Detection                                     | Mitigation                                   |
 *  |----------------------------------------------------|----------------------------------------------|-----------------------------------------------|----------------------------------------------|
 *  | Permission bitmask corrupted                       | Unauthorized access granted or denied        | Lockstep comparison with inverse copy         | Dual-store permission words                  |
 *  | Role ID out of valid range                         | Incorrect privilege level applied            | Range check at entry                          | Return SI32_ERROR_INVALID_ARGUMENT           |
 *  | NULL pointer passed                                | No result written                            | NULL check at entry                           | Return SI32_ERROR_NULL_POINTER               |
 *  | Bit-flip in capability word                        | Single permission bit inverted               | Hamming distance check or parity              | Application-level redundancy                 |
 *  | Token bucket empty (count <= 0)                    | Rate limit not enforced                      | Range check on *token_count entry             | Return SI32_ERROR_OUT_OF_RANGE               |
 *  | Incorrect permission decision (wrong branch taken) | Unauthorised access granted or access denied | Independent re-computation of result polarity | Review comparison operator and mask polarity |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Char width: CHAR_BIT == 8 assumed throughout.
 *  - Widening: A 64-bit signed integer type (si32_i64_t) is available for widening operations.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Compiler flags: -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion assumed.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Test whether an entity holds all required capabilities.
 *
 * Returns SI32_TRUE when every bit set in @p required_mask is also set in
 * @p granted_mask (AND-based capability check).
 *
 * @param[in] granted_mask  Bitmask of capabilities held by the requester.
 * @param[in] required_mask Bitmask of capabilities the operation requires.
 * @return SI32_TRUE if all bits of @p required_mask are set in @p granted_mask;
 *         SI32_FALSE if one or more required capability bits are absent.
 * @req{ACC_001}
 */
SI32_ATTR_CONST si32_bool_t si32_acc_capable_f(si32_t granted_mask, si32_t required_mask);

/**
 * @brief Test whether an operation is permitted in the current system mode.
 *
 * @p allowed_modes_mask is a bitmask of mode indices (bit i set = mode i is
 * allowed).  Returns SI32_TRUE when bit @p current_mode of that mask is set.
 *
 * @param[in] current_mode       Index of the current operating mode; the value is masked
 *                               to [0, 31] via modulo-32 reduction internally.
 * @param[in] allowed_modes_mask Bitmask of permitted modes for this operation.
 * @return SI32_TRUE if bit @p current_mode (mod 32) is set in @p allowed_modes_mask;
 *         SI32_FALSE otherwise.
 * @req{ACC_001}
 */
SI32_ATTR_CONST si32_bool_t si32_acc_mode_allowed_f(si32_t current_mode, si32_t allowed_modes_mask);

/**
 * @brief Validate a privilege level against a required minimum.
 *
 * Returns SI32_TRUE when @p actual_level >= @p required_level.  Higher
 * values represent higher privilege (e.g., 0 = user, 3 = supervisor).
 *
 * @param[in] actual_level   Privilege level of the requester.
 * @param[in] required_level Minimum privilege level required.
 * @return SI32_TRUE if @p actual_level >= @p required_level;
 *         SI32_FALSE if the requester's privilege is below the required minimum.
 * @req{ACC_001}
 */
SI32_ATTR_CONST si32_bool_t si32_acc_privilege_ok_f(si32_t actual_level, si32_t required_level);

/**
 * @brief Guard an escalation request: allow privilege increase only from
 *        a permitted set of source levels.
 *
 * Returns SI32_TRUE when bit @p from_level of @p allowed_escalation_mask is
 * set, permitting the transition to a higher privilege level.
 *
 * @param[in] from_level              Current privilege level.
 * @param[in] allowed_escalation_mask Bitmask of levels that can escalate.
 * @return SI32_TRUE if escalation is permitted, SI32_FALSE otherwise.
 * @req{ACC_001}
 */
SI32_ATTR_CONST si32_bool_t si32_acc_escalation_allowed_f(si32_t from_level, si32_t allowed_escalation_mask);

/**
 * @brief Lock-step software redundancy comparison.
 *
 * Compares two independently computed results @p result_a and @p result_b.
 * Returns SI32_SUCCESS when they are identical; returns SI32_ERROR_INVALID_ARGUMENT to
 * signal a lock-step divergence that must be escalated.
 *
 * @param[in] result_a First computation result.
 * @param[in] result_b Second (redundant) computation result.
 * @return SI32_SUCCESS, SI32_ERROR_INVALID_ARGUMENT.
 * @req{ACC_001}
 * @req{ACC_003}
 */
SI32_ATTR_CONST si32_error_t si32_acc_lockstep_check_f(si32_t result_a, si32_t result_b);

/**
 * @brief Enforce a token-based operation rate limit.
 *
 * Decrements *token_count by 1 when a token is available (> 0).  Returns
 * SI32_ERROR_OUT_OF_RANGE when the token bucket is empty, gating the operation.
 *
 * @param[in,out] token_count  Pointer to the caller-managed token bucket count.
 *                             On entry, *token_count holds the current bucket level.
 *                             On SI32_SUCCESS, *token_count is decremented by one.
 * @pre All output pointer parameters shall not be NULL.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On SI32_SUCCESS, *token_count has been decremented by one and is >= 0.
 *       On any error return, *token_count is not modified and retains its value
 *       at the time of the call.
 * @req{ACC_001}
 * @req{ACC_002}
 * @req{ACC_003}
 */
si32_error_t si32_acc_token_consume_f(si32_t* const token_count);

/**
 * @brief Replenish a token bucket up to a maximum capacity.
 *
 * Adds @p refill tokens to *token_count, clamping to @p max_tokens.
 *
 * @param[in,out] token_count  Pointer to the caller-managed token bucket count.
 *                             On entry, *token_count holds the current bucket level.
 *                             On SI32_SUCCESS, *token_count holds the new token count.
 * @param[in]     refill       Number of tokens to add (must be >= 0;
 *                             SI32_ERROR_INVALID_ARGUMENT is returned for negative values).
 *                             A value of 0 is accepted and leaves *token_count unchanged.
 * @param[in]     max_tokens   Token bucket capacity (must be >= 0;
 *                             SI32_ERROR_INVALID_ARGUMENT is returned for negative values).
 *                             A value of 0 is accepted; the bucket is clamped at zero.
 * @pre All output pointer parameters shall not be NULL.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On SI32_SUCCESS, *token_count holds min(*token_count + refill, max_tokens).
 *       On any error return, *token_count is not modified and retains its value
 *       at the time of the call.
 * @req{ACC_001}
 * @req{ACC_002}
 * @req{ACC_003}
 */
si32_error_t si32_acc_token_replenish_f(si32_t* const token_count, si32_t refill, si32_t max_tokens);

/**
 * @brief Constant-time session identifier equality check.
 *
 * Returns SI32_TRUE when @p session_id equals @p expected_id.
 *
 * @param[in] session_id  Session identifier presented by the requester.
 * @param[in] expected_id Expected (reference) session identifier.
 * @return SI32_TRUE if identifiers match, SI32_FALSE otherwise.
 * @req{ACC_001}
 */
SI32_ATTR_CONST si32_bool_t si32_acc_session_valid_f(si32_t session_id, si32_t expected_id);

/** @} */
#endif /* SI32_ACCESS_H */
