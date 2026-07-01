@page api_page Complete Function Reference

# libsi32 -- Complete Function Reference

| Field | Value |
| ----- | ----- |
| Document ID | API-LIBSI32-001 |
| Version | 1.0.0 |
| Date | 2026-05-24 |
| Status | Active |
| Classification | Safety-Critical |
| Integrity Levels | DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS-E-ST-40C Cat A, NASA-STD-8739.8 Class A |
| Approval Authority | _Pending -- Safety Review Board_ |
| Configuration Item | CI-LIBSI32-API |
| Prepared By | libsi32 Documentation Maintainers |

---

All types are defined in `si32/si32_types.h`. The umbrella include is `si32.h`.

**Core types:**

- `si32_t` -- signed 32-bit integer (`si32_i32_t`)
- `si32_u8_t`, `si32_u16_t`, `si32_u32_t` -- unsigned 8/16/32-bit scalar aliases
- `si32_size_t`, `si32_ssize_t` -- ABI-boundary size aliases selected by `SI32_DATA_MODEL` (default: `SI32_DATA_MODEL_ILP32`)
- `si32_error_t` -- error/status code enum
- `si32_bool_t` -- boolean (`SI32_TRUE` / `SI32_FALSE`)
- `si32_comparison_t` -- three-way comparison result (`SI32_LESS`, `SI32_EQUAL`, `SI32_GREATER`)
- `si32_sign_t` -- sign classification (`SI32_SIGN_NEGATIVE`, `SI32_SIGN_ZERO`, `SI32_SIGN_POSITIVE`)
- `si32_bit_t` -- single bit (`SI32_BIT_LOW`, `SI32_BIT_HIGH`)
- `si32_ratio_t` -- rational value with numerator and denominator (`si32/si32_rational.h`)
- `si32_interval_t` -- closed interval with minimum and maximum (`si32/si32_interval.h`)
- `si32_welford_q16_t` -- streaming mean/variance accumulator in Q16 (`si32/si32_stats.h`)
- `si32_vec2_t`, `si32_vec3_t`, `si32_mat2_t`, `si32_mat3_t` -- small fixed-size vector/matrix types (`si32/si32_linalg.h`)
- `si32_decimal_t` -- scaled base-10 integer representation (`si32/si32_decimal.h`)

**Error codes** (returned by all fallible functions via `si32_error_t`):

- `SI32_SUCCESS` (0) -- operation completed successfully
- `SI32_ERROR_NULL_POINTER` (-1) -- a required pointer argument was NULL
- `SI32_ERROR_OUT_OF_RANGE` (-2) -- index, shift, or width outside valid range
- `SI32_ERROR_OVERFLOW` (-3) -- result exceeds representable range of `si32_t`
- `SI32_ERROR_INVALID_ARGUMENT` (-4) -- parameter combination is logically invalid
- `SI32_ERROR_DIVIDE_BY_ZERO` (-5) -- division or modulus with zero divisor
- `SI32_ERROR_DOMAIN` (-6) -- input outside mathematical domain
- `SI32_ERROR_NOT_FOUND` (-7) -- no valid result in representable range
- `SI32_ERROR_NOT_INVERTIBLE` (-8) -- modular inverse does not exist
- `SI32_ERROR_INVALID_FORMAT` (-9) -- invalid input encoding
- `SI32_ERROR_TRUNCATED` (-10) -- buffer ended before full decode
- `SI32_ERROR_CONVERGENCE` (-11) -- iterative method failed to converge

---

## Access Control and Privilege Gating -- `si32/si32_access.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_acc_capable_f(granted_mask, required_mask)` | `si32_bool_t` | Test whether an entity holds all required capability bits. |
| `si32_acc_mode_allowed_f(current_mode, allowed_modes_mask)` | `si32_bool_t` | Test whether an operation is permitted in the current system mode. |
| `si32_acc_privilege_ok_f(actual_level, required_level)` | `si32_bool_t` | Validate a privilege level against a required minimum. |
| `si32_acc_escalation_allowed_f(from_level, allowed_escalation_mask)` | `si32_bool_t` | Guard an escalation request to a higher privilege level. |
| `si32_acc_lockstep_check_f(result_a, result_b)` | `si32_error_t` | Lock-step software redundancy comparison; fails on divergence. |
| `si32_acc_token_consume_f(token_count)` | `si32_error_t` | Consume one token from a rate-limiting bucket; fails if empty. |
| `si32_acc_token_replenish_f(token_count, refill, max_tokens)` | `si32_error_t` | Replenish a token bucket up to its maximum capacity. |
| `si32_acc_session_valid_f(session_id, expected_id)` | `si32_bool_t` | Constant-time session identifier equality check. |

---

## Algorithm Utilities -- `si32/si32_algorithm.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_alg_sort3_f(a, b, c)` | `si32_error_t` | Sort three values in place using an optimal comparison network. |
| `si32_alg_reduce_xor_bytes_f(a)` | `si32_u8_t` | XOR all 4 bytes of a 32-bit value into a single byte. |
| `si32_alg_reduce_add_bytes_f(a)` | `si32_t` | Sum all 4 bytes of a 32-bit value (unsigned byte sum). |
| `si32_alg_sequence_arith_f(a, d, n, result)` | `si32_error_t` | n-th term of arithmetic sequence: `a + n * d`. |
| `si32_alg_sequence_geom_f(a, r, n, result)` | `si32_error_t` | n-th term of geometric sequence: `a * r^n`. |
| `si32_alg_is_palindrome10_f(n)` | `si32_bool_t` | Check if decimal representation of `\|n\|` is a palindrome. |
| `si32_alg_reverse_digits10_f(n, result)` | `si32_error_t` | Reverse the decimal digits of `\|n\|`. |
| `si32_alg_count_ones_range_f(lo, hi, result)` | `si32_error_t` | Total number of 1-bits across all integers in `[lo, hi]`. |
| `si32_alg_choose_min_bits_f(n, result)` | `si32_error_t` | Minimum number of bits to represent values `0..n-1`. |
| `si32_alg_signum_f(a)` | `si32_t` | Signum: -1, 0, or +1. |
| `si32_alg_sort4_f(a, b, c, d)` | `si32_error_t` | Sort four values in place using an optimal 5-comparison network. |
| `si32_alg_sort5_f(a, b, c, d, e)` | `si32_error_t` | Sort five values in place using an optimal 9-comparison network. |
| `si32_alg_reduce_min_bytes_f(a)` | `si32_u8_t` | Minimum of the 4 bytes in a 32-bit word. |
| `si32_alg_reduce_max_bytes_f(a)` | `si32_u8_t` | Maximum of the 4 bytes in a 32-bit word. |
| `si32_alg_binary_search_step_f(lo, hi, target, mid_value, new_lo, new_hi)` | `si32_error_t` | Single step of binary search: compute midpoint, narrow bounds. |
| `si32_alg_count_distinct_sorted_f(arr, n, result)` | `si32_error_t` | Count distinct values in a sorted array. |
| `si32_alg_insertion_sort_step_f(arr, n, pos)` | `si32_error_t` | Single step of insertion sort (insert element at `pos`). |
| `si32_alg_partition_around_pivot_f(arr, n, pivot, split_index)` | `si32_error_t` | Partition an array around a pivot value. |
| `si32_alg_merge_sorted_step_f(left, left_len, right, right_len, left_index, right_index, out_value)` | `si32_error_t` | Emit one merged value from two sorted inputs. |
| `si32_alg_heap_sift_down_f(arr, n, index)` | `si32_error_t` | Sift an element down in a binary heap. |
| `si32_alg_heap_sift_up_f(arr, n, index)` | `si32_error_t` | Sift an element up in a binary heap. |
| `si32_alg_rotate_left_array_f(arr, n, amount)` | `si32_error_t` | Rotate an array left by a number of positions. |

---

## Wrap-Safe Angle Arithmetic -- `si32/si32_angle.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_ang_normalize_f(angle, half_period, result)` | `si32_error_t` | Normalize an angle to the half-open symmetric range [-half_period, +half_period). |
| `si32_ang_normalize_positive_f(angle, period, result)` | `si32_error_t` | Normalize an angle to the half-open positive range [0, period). |
| `si32_ang_shortest_distance_f(from, to, period, result)` | `si32_error_t` | Compute the shortest signed arc from one angle to another. |
| `si32_ang_diff_magnitude_f(a, b, period, result)` | `si32_error_t` | Unsigned angular distance between two angles (always non-negative). |
| `si32_ang_add_f(a, b, period, result)` | `si32_error_t` | Add two angles with full-circle wrapping. |
| `si32_ang_lerp_f(from, to, t, t_max, period, result)` | `si32_error_t` | Wrap-aware angular linear interpolation. |
| `si32_ang_sector_f(angle, sector_count, period, result)` | `si32_error_t` | Compute the sector (quadrant, octant, or N-sector) index for an angle. |
| `si32_ang_within_arc_f(angle, center, half_width, period)` | `si32_bool_t` | Test whether an angle lies within a symmetric arc centered on a reference. |
| `si32_ang_velocity_step_f(angle, omega, dt, period, result)` | `si32_error_t` | Integrate an angular velocity for one time step. |
| `si32_ang_mean_f(a, b, period, result)` | `si32_error_t` | Compute the angular mean of two angles (shortest-path midpoint). |
| `si32_ang_within_tolerance_f(a, b, tolerance, period)` | `si32_bool_t` | Test whether two angles are within a given tolerance of each other. |

---

## Checked Arithmetic -- `si32/si32_arithmetic_checked.h`

Overflow returns `SI32_ERROR_OVERFLOW`.

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_chk_add_f(a, b, result)` | `si32_error_t` | `a + b` with overflow check. |
| `si32_chk_sub_f(a, b, result)` | `si32_error_t` | `a - b` with overflow check. |
| `si32_chk_mul_f(a, b, result)` | `si32_error_t` | `a * b` with overflow check. |
| `si32_chk_div_f(a, b, result)` | `si32_error_t` | `a / b` with divide-by-zero and overflow check. |
| `si32_chk_mod_f(a, b, result)` | `si32_error_t` | `a % b` with divide-by-zero and overflow check. |
| `si32_chk_neg_f(a, result)` | `si32_error_t` | `-a` with overflow check (`INT32_MIN` overflows). |
| `si32_chk_abs_f(a, result)` | `si32_error_t` | `\|a\|` with overflow check (`INT32_MIN` overflows). |
| `si32_chk_pow_f(base, exp, result)` | `si32_error_t` | `base^exp` with overflow check. |
| `si32_chk_fma_f(a, b, c, result)` | `si32_error_t` | Fused multiply-add `a*b + c` via 64-bit intermediate. |
| `si32_chk_mac_f(acc, a, b, result)` | `si32_error_t` | Multiply-accumulate `acc + a*b` via 64-bit intermediate. |
| `si32_chk_incr_f(a, result)` | `si32_error_t` | `a + 1` with overflow check. |
| `si32_chk_decr_f(a, result)` | `si32_error_t` | `a - 1` with overflow check. |
| `si32_chk_add3_f(a, b, c, result)` | `si32_error_t` | `a + b + c` with overflow check. |
| `si32_chk_widening_mul_f(a, b, hi, lo)` | `si32_error_t` | Full 64-bit product split into high and low 32-bit halves. |
| `si32_chk_mulhi_f(a, b)` | `si32_t` | High 32 bits of the 64-bit product `a * b`. |
| `si32_chk_sumsq3_f(a, b, c, result)` | `si32_error_t` | `a*a + b*b + c*c` with overflow check. |
| `si32_chk_square_f(a, result)` | `si32_error_t` | `a*a` with overflow check. |
| `si32_chk_cube_f(a, result)` | `si32_error_t` | `a*a*a` with overflow check. |
| `si32_chk_diff_of_squares_f(a, b, result)` | `si32_error_t` | `a^2 - b^2` via factored form `(a+b)*(a-b)`. |
| `si32_chk_add_overflows_f(a, b)` | `si32_bool_t` | Check if `a + b` would overflow. |
| `si32_chk_sub_overflows_f(a, b)` | `si32_bool_t` | Check if `a - b` would overflow. |
| `si32_chk_mul_overflows_f(a, b)` | `si32_bool_t` | Check if `a * b` would overflow. |
| `si32_chk_div_overflows_f(a, b)` | `si32_bool_t` | Check if `a / b` would overflow (`INT32_MIN / -1`). |
| `si32_chk_neg_overflows_f(a)` | `si32_bool_t` | Check if `-a` would overflow (`a == INT32_MIN`). |
| `si32_chk_abs_overflows_f(a)` | `si32_bool_t` | Check if `\|a\|` would overflow (`a == INT32_MIN`). |
| `si32_chk_pow_overflows_f(base, exp)` | `si32_bool_t` | Check if `base^exp` would overflow. |
| `si32_chk_fma_overflows_f(a, b, c)` | `si32_bool_t` | Check if `a*b + c` would overflow. |
| `si32_chk_shl_overflows_f(a, shift)` | `si32_bool_t` | Check if `a << shift` would overflow. |
| `si32_chk_sub3_f(a, b, c, result)` | `si32_error_t` | `a - b - c` with overflow check. |
| `si32_chk_add4_f(a, b, c, d, result)` | `si32_error_t` | `a + b + c + d` with overflow check. |
| `si32_chk_incr_overflows_f(a)` | `si32_bool_t` | Check if `a + 1` would overflow (`a == INT32_MAX`). |
| `si32_chk_decr_overflows_f(a)` | `si32_bool_t` | Check if `a - 1` would overflow (`a == INT32_MIN`). |
| `si32_chk_add3_overflows_f(a, b, c)` | `si32_bool_t` | Check if `a + b + c` would overflow. |
| `si32_chk_mul_overflows_64_f(a, b)` | `si32_bool_t` | Check if `a * b` would overflow a 64-bit result (for `widening_mul` users). |

---

## Saturating Arithmetic -- `si32/si32_arithmetic_saturating.h`

Results clamp to `INT32_MIN` / `INT32_MAX` on overflow.

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_sat_add_f(a, b)` | `si32_t` | Saturating `a + b`. |
| `si32_sat_sub_f(a, b)` | `si32_t` | Saturating `a - b`. |
| `si32_sat_mul_f(a, b)` | `si32_t` | Saturating `a * b`. |
| `si32_sat_div_f(a, b)` | `si32_t` | Saturating `a / b`. |
| `si32_sat_neg_f(a)` | `si32_t` | Saturating `-a`. |
| `si32_sat_abs_f(a)` | `si32_t` | Saturating `\|a\|`. |
| `si32_sat_shl_f(a, shift)` | `si32_t` | Saturating left shift. |
| `si32_sat_mac_f(acc, a, b)` | `si32_t` | Saturating `acc + a*b`. |
| `si32_sat_incr_f(a)` | `si32_t` | Saturating `a + 1`. |
| `si32_sat_decr_f(a)` | `si32_t` | Saturating `a - 1`. |
| `si32_sat_pow_f(base, exp)` | `si32_t` | Saturating `base^exp`. |
| `si32_sat_fma_f(a, b, c)` | `si32_t` | Saturating fused multiply-add `a*b + c`. |
| `si32_sat_shr_f(a, shift)` | `si32_t` | Saturating right shift (negative shift count clamped to 0). |
| `si32_sat_mod_f(a, b, result)` | `si32_error_t` | Saturating modulus; handles `MIN % -1` safely. |
| `si32_sat_add3_f(a, b, c)` | `si32_t` | Saturating `a + b + c`. |
| `si32_sat_sub3_f(a, b, c)` | `si32_t` | Saturating `a - b - c`. |
| `si32_sat_square_f(a)` | `si32_t` | Saturating `a * a`. |
| `si32_sat_avg_f(a, b)` | `si32_t` | Saturating average (overflow-safe midpoint with saturation). |
| `si32_sat_weighted_add_f(a, wa, b, wb)` | `si32_t` | Saturating `a*wa + b*wb` (common in DSP gain mixing). |

---

## Wrapping Arithmetic -- `si32/si32_arithmetic_wrapping.h`

Two's-complement wrap-around semantics.

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_wrp_add_f(a, b)` | `si32_t` | Wrapping `a + b`. |
| `si32_wrp_sub_f(a, b)` | `si32_t` | Wrapping `a - b`. |
| `si32_wrp_mul_f(a, b)` | `si32_t` | Wrapping `a * b`. |
| `si32_wrp_neg_f(a)` | `si32_t` | Wrapping `-a`. |
| `si32_wrp_shl_f(a, shift)` | `si32_t` | Wrapping left shift. |
| `si32_wrp_incr_f(a)` | `si32_t` | Wrapping `a + 1`. |
| `si32_wrp_decr_f(a)` | `si32_t` | Wrapping `a - 1`. |
| `si32_wrp_abs_f(a)` | `si32_t` | Wrapping `\|a\|`. |
| `si32_wrp_mac_f(acc, a, b)` | `si32_t` | Wrapping `acc + a*b`. |
| `si32_wrp_fma_f(a, b, c)` | `si32_t` | Wrapping fused multiply-add `a*b + c`. |
| `si32_wrp_div_f(a, b, result)` | `si32_error_t` | Wrapping `a / b`; `MIN / -1` wraps to `MIN`. |
| `si32_wrp_mod_f(a, b, result)` | `si32_error_t` | Wrapping `a % b`; `MIN % -1` returns 0. |
| `si32_wrp_pow_f(base, exp)` | `si32_t` | Wrapping `base^exp`. |
| `si32_wrp_div_euclid_f(a, b, result)` | `si32_error_t` | Wrapping Euclidean division. |
| `si32_wrp_rem_euclid_f(a, b, result)` | `si32_error_t` | Wrapping Euclidean remainder. |
| `si32_wrp_add3_f(a, b, c)` | `si32_t` | Wrapping `a + b + c`. |
| `si32_wrp_sub3_f(a, b, c)` | `si32_t` | Wrapping `a - b - c`. |
| `si32_wrp_square_f(a)` | `si32_t` | Wrapping `a * a`. |

---

## Array Utilities -- `si32/si32_array.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_arr_lower_bound_f(values, count, target, result)` | `si32_error_t` | Lower-bound search in a sorted array. |
| `si32_arr_upper_bound_f(values, count, target, result)` | `si32_error_t` | Upper-bound search in a sorted array. |
| `si32_arr_prefix_sum_f(values, count, output)` | `si32_error_t` | Prefix-sum transform over an array. |
| `si32_arr_adjacent_difference_f(values, count, output)` | `si32_error_t` | Adjacent-difference transform over an array. |
| `si32_arr_merge_sorted_f(left, left_count, right, right_count, output, output_count)` | `si32_error_t` | Merge two sorted arrays. |
| `si32_arr_dedup_sorted_f(values, count, unique_count)` | `si32_error_t` | Remove duplicates from a sorted array in place. |
| `si32_arr_run_length_step_f(current_value, next_value, run_length, run_ended)` | `si32_error_t` | One run-length encoding update step. |
| `si32_arr_heap_push_min_f(heap, count, capacity, value)` | `si32_error_t` | Push a value into a min-heap. |
| `si32_arr_heap_pop_min_f(heap, count, result)` | `si32_error_t` | Pop the minimum value from a min-heap. |
| `si32_arr_rotate_left_f(values, count, amount)` | `si32_error_t` | Rotate an array left by a number of positions. |
| `si32_arr_argmin_array_f(values, count, result_index)` | `si32_error_t` | Find the index of the minimum element in an array. |
| `si32_arr_argmax_array_f(values, count, result_index)` | `si32_error_t` | Find the index of the maximum element in an array. |
| `si32_arr_binary_search_f(values, count, target, result_index)` | `si32_error_t` | Binary search a sorted array for an exact target. |
| `si32_arr_all_in_range_f(values, count, minimum, maximum)` | `si32_bool_t` | Test whether all array elements lie inside an inclusive range. |
| `si32_arr_any_of_range_f(values, count, minimum, maximum)` | `si32_bool_t` | Test whether any array element lies inside an inclusive range. |
| `si32_arr_sum_array_sat_f(values, count, result)` | `si32_error_t` | Compute a saturating sum of array elements. |

---

## Built-In Self-Test Primitives -- `si32/si32_bist.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_bist_march_c_pattern_f(address, pass_index, checkerboard, pattern, is_write)` | `si32_error_t` | Compute the expected March-C- RAM test pattern for one word. |
| `si32_bist_walking_ones_f(step)` | `si32_t` | Generate the walking-1s test pattern for register bit @p step. |
| `si32_bist_walking_zeros_f(step)` | `si32_t` | Generate the walking-0s test pattern for register bit @p step. |
| `si32_bist_address_pattern_f(address)` | `si32_t` | Generate an address-as-data test pattern from an address. |
| `si32_bist_checksum_step_f(acc, word, result)` | `si32_error_t` | Accumulate one word into a ROM/NVM integrity checksum. |
| `si32_bist_canary_check_f(value, expected)` | `si32_bool_t` | Constant-time canary / magic-number validation. |
| `si32_bist_complement_pair_ok_f(value, inv_copy)` | `si32_bool_t` | Constant-time verify that a value equals the bitwise complement of its inverse copy. |
| `si32_bist_redundant_copy_ok_f(original, copy)` | `si32_bool_t` | Constant-time verify that two safety copies are equal. |
| `si32_bist_stack_watermark_remaining_f(pattern, stack, count, result)` | `si32_error_t` | Count the number of untouched watermark words in a stack canary region. |
| `si32_bist_cpu_alu_test_f(result)` | `si32_error_t` | Perform a deterministic CPU ALU self-test and compare to a golden value. |
| `si32_bist_cpu_mul_test_f(result)` | `si32_error_t` | Perform a deterministic CPU multiplier self-test. |

---

## Bit Operations -- `si32/si32_bit_operations.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_bit_popcount_f(a)` | `si32_t` | Count set bits. |
| `si32_bit_count_zeros_f(a)` | `si32_t` | Count zero bits (32 - popcount). |
| `si32_bit_leading_zeros_f(a)` | `si32_t` | Count leading zero bits (CLZ). |
| `si32_bit_leading_ones_f(a)` | `si32_t` | Count leading one bits. |
| `si32_bit_clrsb_f(a)` | `si32_t` | Count leading redundant sign bits. |
| `si32_bit_ctz_f(a)` | `si32_t` | Count trailing zero bits (CTZ). |
| `si32_bit_trailing_ones_f(a)` | `si32_t` | Count trailing one bits. |
| `si32_bit_first_leading_zero_f(a)` | `si32_t` | 1-based position of first leading zero, or 0 if none. |
| `si32_bit_first_leading_one_f(a)` | `si32_t` | 1-based position of first leading one, or 0 if none. |
| `si32_bit_first_trailing_zero_f(a)` | `si32_t` | 1-based position of first trailing zero, or 0 if none. |
| `si32_bit_first_trailing_one_f(a)` | `si32_t` | 1-based position of first trailing one, or 0 if none. |
| `si32_bit_hamming_distance_f(a, b)` | `si32_t` | Number of differing bits: `popcount(a ^ b)`. |
| `si32_bit_bit_transitions_f(a)` | `si32_t` | Count 0-to-1 and 1-to-0 transitions. |
| `si32_bit_bit_get_f(a, pos, result)` | `si32_error_t` | Get value of bit at position `pos`. |
| `si32_bit_bit_set_f(a, pos, result)` | `si32_error_t` | Set bit at position `pos` to 1. |
| `si32_bit_bit_clear_f(a, pos, result)` | `si32_error_t` | Clear bit at position `pos` to 0. |
| `si32_bit_bit_toggle_f(a, pos, result)` | `si32_error_t` | Toggle bit at position `pos`. |
| `si32_bit_bit_field_get_f(a, pos, width, result)` | `si32_error_t` | Extract unsigned bit field (zero-extended). |
| `si32_bit_bit_field_get_signed_f(a, pos, width, result)` | `si32_error_t` | Extract signed bit field (sign-extended). |
| `si32_bit_bit_field_set_f(a, pos, width, value, result)` | `si32_error_t` | Insert unsigned value into a bit field. |
| `si32_bit_bit_field_set_signed_f(a, pos, width, value, result)` | `si32_error_t` | Insert signed value into a bit field with width validation. |
| `si32_bit_sign_extend_f(value, width, result)` | `si32_error_t` | Sign-extend a `width`-bit value to full 32 bits. |
| `si32_bit_bit_deposit_f(value, mask)` | `si32_t` | Scatter bits to positions indicated by mask (PDEP). |
| `si32_bit_bit_extract_f(value, mask)` | `si32_t` | Gather bits from positions indicated by mask (PEXT). |
| `si32_bit_bit_mask_f(pos, width, result)` | `si32_error_t` | Generate a contiguous bitmask of `width` bits starting at `pos`. |
| `si32_bit_bit_blend_f(a, b, mask)` | `si32_t` | Merge bits under mask: `(a & ~mask) \| (b & mask)`. |
| `si32_bit_bit_isolate_lowest_f(a)` | `si32_t` | Isolate lowest set bit: `a & (-a)`. |
| `si32_bit_bit_clear_lowest_f(a)` | `si32_t` | Clear lowest set bit: `a & (a - 1)`. |
| `si32_bit_bit_set_lowest_clear_f(a)` | `si32_t` | Set lowest clear bit: `a \| (a + 1)`. |
| `si32_bit_bit_propagate_lowest_f(a)` | `si32_t` | Fill bits below lowest set bit: `a \| (a - 1)`. |
| `si32_bit_bit_ceil_log2_f(a, result)` | `si32_error_t` | Ceiling of `log2(a)` using bit operations. |
| `si32_bit_nibble_reverse_f(a)` | `si32_t` | Reverse the order of 8 nibbles in a 32-bit value. |
| `si32_bit_bit_replicate_f(pattern, width)` | `si32_t` | Tile a `width`-bit pattern across all 32 bits. |
| `si32_bit_has_zero_byte_f(a)` | `si32_bool_t` | Check if any byte in the word is zero (SWAR). |
| `si32_bit_has_byte_value_f(a, byte)` | `si32_bool_t` | Check if any byte in the word equals `byte`. |
| `si32_bit_majority3_f(a, b, c)` | `si32_t` | Bitwise majority: `(a & b) \| (b & c) \| (a & c)`. |
| `si32_bit_bit_count_in_range_f(a, lo, hi)` | `si32_t` | Popcount in bit range `[lo, hi]`. |
| `si32_bit_next_set_bit_f(a, pos, result)` | `si32_error_t` | Find next set bit at or after position `pos`. |
| `si32_bit_prev_set_bit_f(a, pos, result)` | `si32_error_t` | Find last set bit at or before position `pos`. |
| `si32_bit_bit_swap_f(a, pos1, pos2, result)` | `si32_error_t` | Swap two individual bits. |
| `si32_bit_bit_field_toggle_f(a, pos, width, result)` | `si32_error_t` | Toggle a contiguous bit field. |
| `si32_bit_bit_field_clear_f(a, pos, width, result)` | `si32_error_t` | Clear a contiguous bit field. |
| `si32_bit_pdep_mask_f(value, positions, n, result)` | `si32_error_t` | Deposit bits at explicit positions given by an array. |
| `si32_bit_bitreverse_f(a)` | `si32_t` | Reverse all 32 bits. |
| `si32_bit_parity_f(a)` | `si32_t` | Parity (popcount mod 2): 0 if even, 1 if odd. |
| `si32_bit_bswap_f(a)` | `si32_t` | Reverse byte order (endian swap). |
| `si32_bit_is_power_of_two_f(a)` | `si32_bool_t` | Check if `a` is a positive power of two. |
| `si32_bit_next_power_of_two_f(a, result)` | `si32_error_t` | Smallest power of 2 >= `a` (bit ceiling). |
| `si32_bit_bit_floor_f(a, result)` | `si32_error_t` | Largest power of 2 <= `a` (bit floor). |
| `si32_bit_bit_width_f(a, result)` | `si32_error_t` | Minimum number of bits to represent `a` (`floor(log2(a)) + 1`). |
| `si32_bit_gray_encode_f(a)` | `si32_t` | Binary to Gray code. |
| `si32_bit_gray_decode_f(a)` | `si32_t` | Gray code to binary. |
| `si32_bit_interleave_bits_f(x, y, result)` | `si32_error_t` | Morton/Z-order encode: interleave bits of two 16-bit values. |
| `si32_bit_deinterleave_bits_f(z, x, y)` | `si32_error_t` | Morton/Z-order decode: deinterleave bits. |
| `si32_bit_clmul16_f(a, b)` | `si32_t` | Carry-less (polynomial) multiply of two 16-bit values. |
| `si32_bit_bit_scatter_f(value, positions, n, result)` | `si32_error_t` | Deposit bits at positions given by array (inverse of `pdep_mask`). |
| `si32_bit_bit_reverse_n_f(a, n, result)` | `si32_error_t` | Reverse the lowest `n` bits. |
| `si32_bit_lowest_set_bit_pos_f(a, result)` | `si32_error_t` | 0-based position of lowest set bit (or error if `a == 0`). |
| `si32_bit_highest_set_bit_pos_f(a, result)` | `si32_error_t` | 0-based position of highest set bit (or error if `a == 0`). |
| `si32_bit_bit_run_length_f(a, pos, result)` | `si32_error_t` | Length of contiguous run of same-value bits starting at `pos`. |

---

## Bitmap Utilities -- `si32/si32_bitmap.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_bmp_test_f(words, word_count, bit_index, result)` | `si32_error_t` | Read one bit from a bitmap word array. |
| `si32_bmp_set_f(words, word_count, bit_index)` | `si32_error_t` | Set one bit in a bitmap word array. |
| `si32_bmp_clear_f(words, word_count, bit_index)` | `si32_error_t` | Clear one bit in a bitmap word array. |
| `si32_bmp_flip_f(words, word_count, bit_index)` | `si32_error_t` | Toggle one bit in a bitmap word array. |
| `si32_bmp_union_f(left, right, word_count, result)` | `si32_error_t` | Word-wise bitmap union. |
| `si32_bmp_intersection_f(left, right, word_count, result)` | `si32_error_t` | Word-wise bitmap intersection. |
| `si32_bmp_xor_f(left, right, word_count, result)` | `si32_error_t` | Word-wise bitmap XOR. |
| `si32_bmp_popcount_f(words, word_count, result)` | `si32_error_t` | Total set-bit count across a bitmap. |
| `si32_bmp_find_first_set_f(words, word_count, result)` | `si32_error_t` | First set-bit index in a bitmap. |
| `si32_bmp_find_first_clear_f(words, word_count, result)` | `si32_error_t` | First clear-bit index in a bitmap. |
| `si32_bmp_rank1_f(words, word_count, bit_index, result)` | `si32_error_t` | Number of set bits up to a given bit index. |
| `si32_bmp_set_range_f(words, word_count, first_bit, bit_count)` | `si32_error_t` | Set a contiguous bit range in a bitmap. |
| `si32_bmp_clear_range_f(words, word_count, first_bit, bit_count)` | `si32_error_t` | Clear a contiguous bit range in a bitmap. |
| `si32_bmp_any_f(words, word_count)` | `si32_bool_t` | Test whether any bit is set in a bitmap. |
| `si32_bmp_none_f(words, word_count)` | `si32_bool_t` | Test whether no bits are set in a bitmap. |
| `si32_bmp_all_f(words, word_count, valid_bits)` | `si32_bool_t` | Test whether all valid bits are set in a bitmap. |
| `si32_bmp_subset_f(left, right, word_count)` | `si32_bool_t` | Test whether left bitmap is a subset of right bitmap. |
| `si32_bmp_equal_f(left, right, word_count)` | `si32_bool_t` | Test whether two bitmaps are equal. |
| `si32_bmp_find_next_set_f(words, word_count, start_bit, result)` | `si32_error_t` | Find next set bit at or after a start index. |
| `si32_bmp_find_next_clear_f(words, word_count, start_bit, result)` | `si32_error_t` | Find next clear bit at or after a start index. |
| `si32_bmp_select1_f(words, word_count, rank, result)` | `si32_error_t` | Select the bit index of the given 1-bit rank. |
| `si32_bmp_range_popcount_f(words, word_count, first_bit, bit_count, result)` | `si32_error_t` | Count set bits in a contiguous bitmap range. |

---

## Bitwise Operations -- `si32/si32_bitwise.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_bw_and_f(a, b)` | `si32_t` | Bitwise AND: `a & b`. |
| `si32_bw_or_f(a, b)` | `si32_t` | Bitwise OR: `a \| b`. |
| `si32_bw_xor_f(a, b)` | `si32_t` | Bitwise XOR: `a ^ b`. |
| `si32_bw_nand_f(a, b)` | `si32_t` | Bitwise NAND: `~(a & b)`. |
| `si32_bw_nor_f(a, b)` | `si32_t` | Bitwise NOR: `~(a \| b)`. |
| `si32_bw_xnor_f(a, b)` | `si32_t` | Bitwise XNOR: `~(a ^ b)`. |
| `si32_bw_not_f(a)` | `si32_t` | Bitwise NOT: `~a`. |
| `si32_bw_shl_f(a, shift, result)` | `si32_error_t` | Left shift with range check (`shift` must be 0-31). |
| `si32_bw_shr_f(a, shift, result)` | `si32_error_t` | Arithmetic right shift with range check. |
| `si32_bw_rotl_f(a, shift)` | `si32_t` | Left rotation (shift masked to 0-31). |
| `si32_bw_rotr_f(a, shift)` | `si32_t` | Right rotation (shift masked to 0-31). |
| `si32_bw_unbounded_shl_f(a, shift)` | `si32_t` | Left shift returning 0 when `shift >= 32`. |
| `si32_bw_unbounded_shr_f(a, shift)` | `si32_t` | Right shift returning sign-extended 0 / -1 when `shift >= 32`. |
| `si32_bw_fits_in_bits_f(value, width)` | `si32_bool_t` | Check if `value` fits in a signed field of `width` bits. |
| `si32_bw_saturate_to_bits_f(value, width, result)` | `si32_error_t` | Saturate `value` to a signed field of `width` bits. |
| `si32_bw_wrap_to_bits_f(value, width, result)` | `si32_error_t` | Truncate and sign-extend `value` to `width` bits. |
| `si32_bw_get_bit_f(word, pos)` | `si32_t` | Extract a single bit (0 or 1) from a word at bit position pos. |
| `si32_bw_set_bit_f(word, pos)` | `si32_t` | Return a copy of word with bit pos forced to 1. |
| `si32_bw_clear_bit_f(word, pos)` | `si32_t` | Return a copy of word with bit pos forced to 0. |
| `si32_bw_toggle_bit_f(word, pos)` | `si32_t` | Return a copy of word with bit pos toggled. |
| `si32_bw_extract_field_f(word, start_pos, width, result)` | `si32_error_t` | Extract a contiguous bit field, right-aligned in the result. |
| `si32_bw_insert_field_f(word, field, start_pos, width, result)` | `si32_error_t` | Insert a value into a contiguous bit field of a word. |
| `si32_bw_reverse_bits_f(word)` | `si32_t` | Reverse all 32 bits of a word (bit 0 <-> bit 31). |

---

## Buffer Safety and ABI-Width Size Helpers -- `si32/si32_buffer.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_buf_size_add_checked_f(left, right, result)` | `si32_error_t` | Checked addition of two `si32_size_t` values. |
| `si32_buf_size_sub_checked_f(left, right, result)` | `si32_error_t` | Checked subtraction of two `si32_size_t` values. |
| `si32_buf_size_mul_checked_f(left, right, result)` | `si32_error_t` | Checked multiplication of two `si32_size_t` values. |
| `si32_buf_size_align_up_f(value, alignment, result)` | `si32_error_t` | Align a size upward to the next positive alignment multiple. |
| `si32_buf_size_align_down_f(value, alignment, result)` | `si32_error_t` | Align a size downward to the previous positive alignment multiple. |
| `si32_buf_span_fits_f(buffer_size, offset, span)` | `si32_bool_t` | Check whether `[offset, offset + span)` fits inside a buffer. |
| `si32_buf_remaining_f(buffer_size, offset, result)` | `si32_error_t` | Remaining capacity from `offset` to the end of the buffer. |
| `si32_buf_advance_f(offset, delta, buffer_size, result)` | `si32_error_t` | Advance an offset by `delta` and validate it against a buffer size. |
| `si32_buf_stride_offset_f(index, stride, base_offset, result)` | `si32_error_t` | Compute `base_offset + index * stride` with overflow detection. |
| `si32_buf_ring_index_advance_f(index, delta, capacity, result)` | `si32_error_t` | Advance a ring-buffer index modulo `capacity`. |
| `si32_buf_ring_distance_f(from_index, to_index, capacity, result)` | `si32_error_t` | Forward modular distance between two ring indices. |
| `si32_buf_copy_span_fits_f(dst_size, dst_offset, src_size, src_offset, count)` | `si32_bool_t` | Check whether a copy span fits in both destination and source windows. |
| `si32_buf_window_count_f(total_size, window_size, step, result)` | `si32_error_t` | Count how many fixed-size sliding windows fit in a total span. |
| `si32_buf_slice_f(buffer_size, offset, span, slice_offset, slice_size)` | `si32_bool_t` | Check whether a sub-slice fits within a parent span inside a buffer. |
| `si32_buf_regions_overlap_f(base_a, size_a, base_b, size_b)` | `si32_bool_t` | Test whether two byte ranges in a flat address space overlap. |
| `si32_buf_2d_offset_f(row, col, rows, cols, result)` | `si32_error_t` | Compute the flat offset for a 2-D row-major array element, with bounds check. |
| `si32_buf_hwm_update_f(hwm, current)` | `si32_error_t` | Update a high-water-mark (maximum occupancy ever seen). |
| `si32_buf_lwm_update_f(lwm, current)` | `si32_error_t` | Update a low-water-mark (minimum free space ever seen). |
| `si32_buf_block_count_f(byte_count, block_size, blocks, remainder)` | `si32_error_t` | Compute the number of complete blocks in a byte count. |

---

## Byte Encoding -- `si32/si32_byte_encoding.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_byt_byte_get_f(value, index, result)` | `si32_error_t` | Extract byte at `index` (0 = LSB, 3 = MSB). |
| `si32_byt_byte_set_f(value, index, byte, result)` | `si32_error_t` | Replace byte at `index`. |
| `si32_byt_to_le_bytes_f(value, bytes)` | `si32_error_t` | Decompose to little-endian bytes. |
| `si32_byt_to_be_bytes_f(value, bytes)` | `si32_error_t` | Decompose to big-endian bytes. |
| `si32_byt_from_le_bytes_f(bytes, result)` | `si32_error_t` | Compose from little-endian bytes. |
| `si32_byt_from_be_bytes_f(bytes, result)` | `si32_error_t` | Compose from big-endian bytes. |
| `si32_byt_to_bcd_f(value, result)` | `si32_error_t` | Convert binary integer to packed BCD. |
| `si32_byt_from_bcd_f(value, result)` | `si32_error_t` | Convert packed BCD to binary integer. |
| `si32_byt_nibble_get_f(value, index, result)` | `si32_error_t` | Extract 4-bit nibble at index (0 = LS nibble, 7 = MS nibble). |
| `si32_byt_nibble_set_f(value, index, nibble, result)` | `si32_error_t` | Replace 4-bit nibble at index. |
| `si32_byt_checksum_xor_f(a, b)` | `si32_t` | XOR-accumulate checksum: `a ^ b`. |
| `si32_byt_crc32_step_f(crc, byte)` | `si32_t` | Single-byte CRC-32 update step. |
| `si32_byt_to_hex_char_f(nibble, result)` | `si32_error_t` | Convert nibble (0-15) to lowercase hex character. |
| `si32_byt_from_hex_char_f(c, result)` | `si32_error_t` | Parse hex character to numeric value. |
| `si32_byt_from_str_f(str, result)` | `si32_error_t` | Parse decimal string to `si32_t`. |
| `si32_byt_to_str_f(value, buf, buf_size, len)` | `si32_error_t` | Write decimal string representation. |
| `si32_byt_to_native_le_f(a)` | `si32_t` | Convert from assumed little-endian to native byte order. |
| `si32_byt_to_native_be_f(a)` | `si32_t` | Convert from assumed big-endian to native byte order. |
| `si32_byt_from_native_le_f(a)` | `si32_t` | Convert from native byte order to little-endian. |
| `si32_byt_from_native_be_f(a)` | `si32_t` | Convert from native byte order to big-endian. |
| `si32_byt_swap_16_f(a)` | `si32_t` | Swap the two 16-bit halves within the 32-bit word. |
| `si32_byt_from_str_base_f(str, base, result)` | `si32_error_t` | Parse a string as a signed integer in a given base (2-36). |
| `si32_byt_to_str_base_f(value, base, buf, buf_size, len)` | `si32_error_t` | Write string representation in a given base (2-36). |
| `si32_byt_from_str_hex_f(str, result)` | `si32_error_t` | Parse hexadecimal string (optional "0x"/"0X" prefix). |
| `si32_byt_from_str_bin_f(str, result)` | `si32_error_t` | Parse binary string (optional "0b"/"0B" prefix). |
| `si32_byt_to_str_hex_f(value, buf, buf_size)` | `si32_error_t` | Write hexadecimal string (lowercase, no prefix). |
| `si32_byt_to_str_bin_f(value, buf, buf_size)` | `si32_error_t` | Write binary string (no prefix). |
| `si32_byt_count_digits_base_f(value, base)` | `si32_t` | Count digits needed to represent `value` in `base`. |
| `si32_byt_luhn_step_f(sum, digit, position)` | `si32_t` | Luhn algorithm accumulation step. |
| `si32_byt_hamming_encode_7_4_f(nibble)` | `si32_t` | Hamming(7,4) encode 4 data bits to a 7-bit codeword. |
| `si32_byt_hamming_decode_7_4_f(code, data, error)` | `si32_error_t` | Hamming(7,4) decode with single-error correction. |
| `si32_byt_parity_byte_f(byte)` | `si32_t` | Parity bit of a single byte (0 or 1). |
| `si32_byt_from_str_oct_f(str, result)` | `si32_error_t` | Parse octal string (optional "0o"/"0O" prefix). |
| `si32_byt_to_str_oct_f(value, buf, buf_size)` | `si32_error_t` | Write octal string (no prefix). |
| `si32_byt_from_str_n_f(str, len, result)` | `si32_error_t` | Parse decimal string with explicit length (no NUL required). |
| `si32_byt_from_str_base_n_f(str, len, base, result)` | `si32_error_t` | Parse string with explicit length in given base (no NUL required). |
| `si32_byt_is_valid_bcd_f(value)` | `si32_bool_t` | Check if all nibbles are valid BCD digits (0-9). |
| `si32_byt_to_hex_char_upper_f(nibble, result)` | `si32_error_t` | Convert nibble to uppercase hex character. |
| `si32_byt_to_str_hex_upper_f(value, buf, buf_size)` | `si32_error_t` | Write uppercase hexadecimal string. |
| `si32_byt_from_le24_f(bytes, result)` | `si32_error_t` | Deserialize 3 little-endian bytes into the low 24 bits of `si32_t`. |
| `si32_byt_from_be24_f(bytes, result)` | `si32_error_t` | Deserialize 3 big-endian bytes into the low 24 bits of `si32_t`. |
| `si32_byt_to_le24_f(value, bytes)` | `si32_error_t` | Serialize the low 24 bits of a value to little-endian byte order. |
| `si32_byt_to_be24_f(value, bytes)` | `si32_error_t` | Serialize the low 24 bits of a value to big-endian byte order. |

---

## Sensor Calibration and Scaling -- `si32/si32_calibrate.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_cal_poly_eval_f(x, coeffs, degree, shift, result)` | `si32_error_t` | Evaluate a polynomial using Horner's method (integer arithmetic). |
| `si32_cal_linear_2pt_f(raw, raw_lo, raw_hi, out_lo, out_hi, result)` | `si32_error_t` | Two-point linear scaling (sensor offset + gain correction). |
| `si32_cal_linear_2pt_q16_f(raw_q16, raw_lo_q16, raw_hi_q16, out_lo_q16, out_hi_q16, result_q16)` | `si32_error_t` | Q16 two-point linear scaling. |
| `si32_cal_offset_gain_q16_f(raw, offset, gain_q16, result)` | `si32_error_t` | Apply fixed offset and gain correction to a raw reading. |
| `si32_cal_piecewise_linear_f(x, xs, ys, count, result)` | `si32_error_t` | Piecewise-linear interpolation from a lookup table; returns `SI32_ERROR_DOMAIN` when xs is not strictly monotonically increasing. |
| `si32_cal_adc_to_mv_f(raw, vref_mv, bits, result)` | `si32_error_t` | Convert ADC counts to millivolts. |
| `si32_cal_ntc_resistance_f(raw, full_scale, r_ref_ohm, result)` | `si32_error_t` | Compute NTC thermistor resistance from an ADC ratiometric reading. |
| `si32_cal_ntc_beta_f(r_ohm, t_nom_dk, r_nom_ohm, b_param, result_dk)` | `si32_error_t` | Simplified Steinhart-Hart NTC temperature estimation (Kelvin * 10). |
| `si32_cal_deadband_compensate_f(value, dead_half, result)` | `si32_error_t` | Apply dead-band compensation to an actuator command. |
| `si32_cal_param_plausible_f(value, lo, hi)` | `si32_bool_t` | Validate that a calibration value is within an expected range. |
| `si32_cal_map_select_hysteresis_f(input, current, lo_thresh, hi_thresh, result)` | `si32_error_t` | Hysteretic calibration switch -- select between two calibration modes. |

---

## Comparison -- `si32/si32_comparison.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_cmp_cmp_f(a, b)` | `si32_comparison_t` | Three-way comparison: `SI32_LESS`, `SI32_EQUAL`, or `SI32_GREATER`. |
| `si32_cmp_eq_f(a, b)` | `si32_bool_t` | `a == b`. |
| `si32_cmp_ne_f(a, b)` | `si32_bool_t` | `a != b`. |
| `si32_cmp_lt_f(a, b)` | `si32_bool_t` | `a < b`. |
| `si32_cmp_le_f(a, b)` | `si32_bool_t` | `a <= b`. |
| `si32_cmp_gt_f(a, b)` | `si32_bool_t` | `a > b`. |
| `si32_cmp_ge_f(a, b)` | `si32_bool_t` | `a >= b`. |
| `si32_cmp_minmax_f(a, b, min, max)` | `si32_error_t` | Write `min(a,b)` and `max(a,b)` to output pointers. |
| `si32_cmp_minmax3_f(a, b, c, min, max)` | `si32_error_t` | Write `min(a,b,c)` and `max(a,b,c)` to output pointers. |
| `si32_cmp_clamp_to_range_f(value, lo, hi)` | `si32_t` | -1 if clamped to `lo`, 0 if within `[lo, hi]`, +1 if clamped to `hi`. |
| `si32_cmp_sign_f(a)` | `si32_sign_t` | Classify sign of `a`. |
| `si32_cmp_is_zero_f(a)` | `si32_bool_t` | `a == 0`. |
| `si32_cmp_is_positive_f(a)` | `si32_bool_t` | `a > 0`. |
| `si32_cmp_is_negative_f(a)` | `si32_bool_t` | `a < 0`. |
| `si32_cmp_is_non_positive_f(a)` | `si32_bool_t` | `a <= 0`. |
| `si32_cmp_is_non_negative_f(a)` | `si32_bool_t` | `a >= 0`. |
| `si32_cmp_is_even_f(a)` | `si32_bool_t` | `a % 2 == 0`. |
| `si32_cmp_is_odd_f(a)` | `si32_bool_t` | `a % 2 != 0`. |
| `si32_cmp_is_divisible_f(a, b)` | `si32_bool_t` | `a % b == 0`. |
| `si32_cmp_in_range_f(value, min, max)` | `si32_bool_t` | `min <= value <= max`. |
| `si32_cmp_is_between_exclusive_f(value, lo, hi)` | `si32_bool_t` | `lo < value < hi` (strict/exclusive range check). |
| `si32_cmp_cmp_abs_f(a, b)` | `si32_comparison_t` | Compare by absolute value: `cmp(\|a\|, \|b\|)`. |
| `si32_cmp_is_multiple_of_f(a, b)` | `si32_bool_t` | Check if `a % b == 0` with `b != 0`. |

---

## AUTOSAR/OSEK Communication Queue Safety -- `si32/si32_comqueue.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_cq_priority_cmp_f(prio_a, prio_b)` | `si32_comparison_t` | Compare two message priorities for binary-heap queue ordering. |
| `si32_cq_deadline_expired_f(now, deadline_tick)` | `si32_bool_t` | Test whether a message has exceeded its reception deadline. |
| `si32_cq_deadline_compute_f(base_tick, timeout_ticks, deadline_tick)` | `si32_error_t` | Compute an absolute message deadline from base tick and timeout. |
| `si32_cq_seq_gap_f(prev_seq, current_seq, expected_delta, modulus)` | `si32_bool_t` | Detect a message sequence gap in an AUTOSAR COM I-PDU. |
| `si32_cq_warn_level_f(current_depth, warn_threshold)` | `si32_bool_t` | Test whether a queue has reached its fullness warning threshold. |
| `si32_cq_aged_priority_f(base_priority, wait_ticks, ticks_per_boost, max_priority, result)` | `si32_error_t` | Compute effective priority with age-based anti-starvation promotion. |
| `si32_cq_valid_f(capacity, depth)` | `si32_bool_t` | Validate queue capacity and depth for consistency. |

---

## Constant-Time Operations -- `si32/si32_constant_time.h`

All operations execute without data-dependent branches for use in security-sensitive code.

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_ct_cmp_f(a, b)` | `si32_comparison_t` | Three-way comparison (constant-time). |
| `si32_ct_eq_f(a, b)` | `si32_bool_t` | `a == b` (constant-time). |
| `si32_ct_ne_f(a, b)` | `si32_bool_t` | `a != b` (constant-time). |
| `si32_ct_lt_f(a, b)` | `si32_bool_t` | `a < b` (constant-time). |
| `si32_ct_le_f(a, b)` | `si32_bool_t` | `a <= b` (constant-time). |
| `si32_ct_gt_f(a, b)` | `si32_bool_t` | `a > b` (constant-time). |
| `si32_ct_ge_f(a, b)` | `si32_bool_t` | `a >= b` (constant-time). |
| `si32_ct_mask_from_bool_f(cond)` | `si32_t` | Convert `si32_bool_t` to an all-ones (`-1`) or all-zeros (`0`) mask. |
| `si32_ct_select_f(cond, a, b)` | `si32_t` | Return `a` if `cond` is true, else `b` (branchless). |
| `si32_ct_min_f(a, b)` | `si32_t` | `min(a, b)` without branches. |
| `si32_ct_max_f(a, b)` | `si32_t` | `max(a, b)` without branches. |
| `si32_ct_in_range_f(value, min, max)` | `si32_bool_t` | Range check without branches. |
| `si32_ct_cond_swap_f(a, b, swap)` | `si32_error_t` | Conditional swap of two values (branchless). |
| `si32_ct_cond_move_f(dst, src, take)` | `si32_error_t` | Conditional overwrite of `*dst = src` (branchless). |
| `si32_ct_abs_f(a)` | `si32_t` | Constant-time absolute value (saturating for `INT32_MIN`). |
| `si32_ct_neg_f(a)` | `si32_t` | Constant-time negation (saturating for `INT32_MIN`). |
| `si32_ct_clamp_f(value, min, max)` | `si32_t` | Constant-time clamp to `[min, max]`. |
| `si32_ct_is_zero_f(a)` | `si32_bool_t` | `a == 0` (constant-time). |
| `si32_ct_sign_f(a)` | `si32_sign_t` | Sign classification (branchless). |
| `si32_ct_cond_neg_f(a, negate)` | `si32_t` | Negate `a` only if `negate` is true (branchless). |
| `si32_ct_cond_add_f(a, b, cond)` | `si32_t` | Return `a + b` if `cond`, else `a` (branchless). |
| `si32_ct_cond_sub_f(a, b, cond)` | `si32_t` | Return `a - b` if `cond`, else `a` (branchless). |
| `si32_ct_abs_diff_f(a, b)` | `si32_t` | Constant-time absolute difference (saturating). |
| `si32_ct_byte_get_f(value, index)` | `si32_u8_t` | Extract byte at `index` (masked to 0-3) without branching. |
| `si32_ct_select_array_f(arr, len, index, result)` | `si32_error_t` | Constant-time array lookup (scans entire array). |
| `si32_ct_zeroize_f(ptr)` | `void` | Securely zero a value (compiler barrier). |
| `si32_ct_verify_eq_f(a, b)` | `si32_bool_t` | Constant-time equality check (suitable for MAC comparison). |
| `si32_ct_is_nonzero_f(a)` | `si32_bool_t` | `a != 0` (constant-time). |
| `si32_ct_cond_xor_f(a, b, cond)` | `si32_t` | `a ^ b` if `cond`, else `a` (branchless). |
| `si32_ct_select_bit_f(a, b, mask)` | `si32_t` | Bitwise mux: `(a & mask) \| (b & ~mask)`. |
| `si32_ct_array_write_f(arr, len, index, value)` | `si32_error_t` | Constant-time array write (scans entire array). |
| `si32_ct_popcount_f(a)` | `si32_t` | Popcount without lookup tables or data-dependent branches. |
| `si32_ct_zeroize_array_f(arr, len)` | `void` | Securely zero an array (compiler barrier). |
| `si32_ct_reduce_or_f(a)` | `si32_t` | Reduce all bits to a single nonzero flag (constant-time). |
| `si32_ct_barrier_f(ptr)` | `si32_t` | Volatile read barrier to prevent dead-store elimination. |
| `si32_ct_byte_eq_f(a, b)` | `si32_bool_t` | Constant-time equality of two byte values. |
| `si32_ct_is_negative_f(a)` | `si32_bool_t` | Constant-time sign-bit check. |
| `si32_ct_conditional_copy_array_f(dst, src, len, cond)` | `si32_error_t` | Constant-time conditional bulk copy. |
| `si32_ct_mul_f(a, b)` | `si32_t` | Constant-time multiplication (no early-exit optimization). |
| `si32_ct_div_pow2_f(a, shift)` | `si32_t` | Constant-time division by power-of-2 (arithmetic shift). |
| `si32_ct_mod_pow2_f(a, shift)` | `si32_t` | Constant-time modulus by power-of-2. |
| `si32_ct_is_power_of_two_f(a)` | `si32_bool_t` | Constant-time power-of-two check. |
| `si32_ct_select_3way_f(neg_val, zero_val, pos_val, selector)` | `si32_t` | Constant-time 3-way select based on sign of `selector`. |
| `si32_ct_lookup_table_f(table, len, index)` | `si32_t` | Constant-time table lookup (scans all entries). |
| `si32_ct_cond_or_f(a, b, cond)` | `si32_t` | `a \| b` if `cond`, else `a` (branchless). |
| `si32_ct_min3_f(a, b, c)` | `si32_t` | Constant-time minimum of three values. |
| `si32_ct_max3_f(a, b, c)` | `si32_t` | Constant-time maximum of three values. |
| `si32_ct_median3_f(a, b, c)` | `si32_t` | Constant-time median of three values. |
| `si32_ct_clamp_symmetric_f(value, limit)` | `si32_t` | Constant-time clamp to `[-limit, +limit]`. |
| `si32_ct_eq_array_f(a, b, len)` | `si32_bool_t` | Constant-time array equality comparison (resists timing attacks). |
| `si32_ct_lex_cmp_array_f(a, b, len)` | `si32_comparison_t` | Constant-time lexicographic comparison of two arrays. |
| `si32_ct_mux_f(cond, a, b)` | `si32_t` | Constant-time 2-to-1 multiplexer (branchless). |
| `si32_ct_eq_bytes_f(a, b, len)` | `si32_bool_t` | Constant-time equality over byte buffers. |
| `si32_ct_cmp_limb_array_f(a, b, count)` | `si32_comparison_t` | Constant-time comparison of equal-length limb arrays. |
| `si32_ct_cond_swap_limb_array_f(a, b, count, swap)` | `si32_error_t` | Constant-time conditional swap of two limb arrays. |
| `si32_ct_select_limb_array_f(a, b, count, take_a, result)` | `si32_error_t` | Constant-time selection between two limb arrays. |
| `si32_ct_find_first_nonzero_f(values, count, result)` | `si32_error_t` | Constant-time scan for the first non-zero element. |
| `si32_ct_bitmap_popcount_f(words, word_count, result)` | `si32_error_t` | Constant-time popcount across a bitmap word array. |
| `si32_ct_mask_eq_zero_f(a)` | `si32_t` | Return all-ones mask if @p a is zero, else all-zero mask. |
| `si32_ct_mask_lt_f(a, b)` | `si32_t` | Return all-ones mask if @p a is less than @p b, else all-zero mask. |
| `si32_ct_reduce_xor_array_f(values, count, result)` | `si32_error_t` | Reduce an array by XOR in constant time. |
| `si32_ct_count_nonzero_f(values, count, result)` | `si32_error_t` | Count non-zero elements in an array in constant time. |
| `si32_ct_find_mismatch_index_f(left, right, count, result)` | `si32_error_t` | Find first mismatch index between two arrays in constant time. |
| `si32_ct_bitmap_find_first_set_f(words, word_count, result)` | `si32_error_t` | Find first set bit in a bitmap in constant time. |
| `si32_ct_bitmap_find_first_clear_f(words, word_count, result)` | `si32_error_t` | Find first clear bit in a bitmap in constant time. |

---

## Constants -- `si32/si32_constants.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_con_minimum_f()` | `si32_t` | Returns `INT32_MIN` (-2147483648). |
| `si32_con_maximum_f()` | `si32_t` | Returns `INT32_MAX` (2147483647). |
| `si32_con_zero_f()` | `si32_t` | Returns 0. |
| `si32_con_one_f()` | `si32_t` | Returns 1. |
| `si32_con_swap_f(a, b)` | `si32_error_t` | Swap two values via pointers. |
| `si32_con_error_string_f(err)` | `const char *` | Map an error code to a human-readable string. |
| `si32_con_is_min_f(value)` | `si32_bool_t` | Test whether a value equals INT32_MIN. |
| `si32_con_is_max_f(value)` | `si32_bool_t` | Test whether a value equals INT32_MAX. |
| `si32_con_sign_f(value)` | `si32_t` | Return the arithmetic sign of a value: -1, 0, or +1. |
| `si32_con_abs_safe_f(value, result)` | `si32_error_t` | Saturating absolute value -- INT32_MIN saturates to INT32_MAX. |
| `si32_con_clamp_f(value, lo, hi, result)` | `si32_error_t` | Clamp a value to the closed interval [lo, hi]. |

---

## Control and Estimation -- `si32/si32_control.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_ctl_pi_step_q16_f(error_q16, integral_q16, kp_q16, ki_q16, result_q16)` | `si32_error_t` | One PI controller step in Q16. |
| `si32_ctl_pid_antiwindup_q16_f(error_q16, integral_q16, derivative_q16, kp_q16, ki_q16, kd_q16, limit_q16, result_q16)` | `si32_error_t` | PID step with anti-windup saturation handling. |
| `si32_ctl_integrator_sat_step_q16_f(input_q16, limit_q16, state_q16)` | `si32_error_t` | Saturating integrator update. |
| `si32_ctl_lead_lag_step_q16_f(input_q16, alpha_q16, beta_q16, state_q16, result_q16)` | `si32_error_t` | Lead/lag compensator step in Q16. |
| `si32_ctl_alpha_beta_step_q16_f(measurement_q16, dt_q16, alpha_q16, beta_q16, position_q16, velocity_q16)` | `si32_error_t` | Alpha-beta estimator update. |
| `si32_ctl_kalman1d_predict_q16_f(control_q16, process_noise_q16, state_q16, covariance_q16)` | `si32_error_t` | 1D Kalman-style predict step. |
| `si32_ctl_kalman1d_update_q16_f(measurement_q16, measurement_noise_q16, state_q16, covariance_q16)` | `si32_error_t` | 1D Kalman-style measurement update. |
| `si32_ctl_jerk_limit_step_f(current, target, max_delta, max_jerk)` | `si32_t` | Jerk-limited setpoint step. |
| `si32_ctl_accel_limit_step_f(current, target, max_velocity, max_acceleration)` | `si32_t` | Acceleration-limited setpoint step. |
| `si32_ctl_holdoff_state_step_f(input_active, holdoff_ticks, counter, output_active)` | `si32_error_t` | Holdoff/debounce-style state transition helper. |
| `si32_ctl_pid_backcalc_q16_f(error_q16, integral_q16, controller_q16, saturated_q16, kb_q16, result_q16)` | `si32_error_t` | PID back-calculation anti-windup correction step (Q16). |
| `si32_ctl_pid_bumpless_q16_f(manual_output_q16, auto_output_q16, integral_q16, result_q16)` | `si32_error_t` | Bumpless transfer helper for manual-to-auto controller handoff. |
| `si32_ctl_derivative_filter_step_q16_f(input_q16, alpha_q16, state_q16, result_q16)` | `si32_error_t` | First-order derivative filter step in Q16. |
| `si32_ctl_notch_step_q16_f(input_q16, coeffs_q16, state_q16, result_q16)` | `si32_error_t` | Second-order notch filter step in Q16. |
| `si32_ctl_deadband_step_f(value, low, high, result)` | `si32_error_t` | Apply an inclusive deadband window. |
| `si32_ctl_hysteresis_step_f(value, on_threshold, off_threshold, state, result)` | `si32_error_t` | Hysteresis comparator/state update. |
| `si32_ctl_setpoint_ramp_step_f(current, target, step, result)` | `si32_error_t` | Ramp a setpoint toward a target by at most one step. |
| `si32_ctl_feedforward_sum_q16_f(feedback_q16, feedforward_q16, result_q16)` | `si32_error_t` | Sum feedback and feedforward contributions in Q16. |
| `si32_ctl_residual_q16_f(measurement_q16, estimate_q16, result_q16)` | `si32_error_t` | Compute measurement residual in Q16. |
| `si32_ctl_state_lockout_step_f(requested_state, current_state, min_dwell, elapsed, result_state)` | `si32_error_t` | Enforce minimum dwell time before allowing a state transition. |
| `si32_ctl_gain_schedule_f(param, breakpoints, gains, count, result)` | `si32_error_t` | Piecewise gain scheduling by linear interpolation between breakpoints. |
| `si32_ctl_antiwindup_clamp_q16_f(integral, raw_output, out_min, out_max, ki_q16, result_q16)` | `si32_error_t` | Anti-windup integral clamping -- back-calculation method. |
| `si32_ctl_feedforward_add_q16_f(feedback_out, ff_gain_q16, setpoint, result_q16)` | `si32_error_t` | Add a feed-forward term to a feedback controller output. |
| `si32_ctl_deadband_q16_f(error_q16, deadband_q16, result_q16)` | `si32_error_t` | Apply a dead-band to a controller error signal in Q16. |
| `si32_ctl_smith_predictor_f(setpoint, process_out, model_out, delay_buf, buf_size, delay_steps, buf_head, result)` | `si32_error_t` | Smith predictor dead-time compensation step. |

---

## Conversion and Interoperability -- `si32/si32_convert.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_cvt_from_u32_checked_f(value, result)` | `si32_error_t` | Checked conversion from `si32_u32_t` to `si32_t`. |
| `si32_cvt_from_u16_checked_f(value, result)` | `si32_error_t` | Checked conversion from `si32_u16_t` to `si32_t`. |
| `si32_cvt_from_u8_checked_f(value, result)` | `si32_error_t` | Checked conversion from `si32_u8_t` to `si32_t`. |
| `si32_cvt_to_u32_checked_f(value, result)` | `si32_error_t` | Checked conversion from `si32_t` to `si32_u32_t`. |
| `si32_cvt_to_u16_checked_f(value, result)` | `si32_error_t` | Checked conversion from `si32_t` to `si32_u16_t`. |
| `si32_cvt_to_u8_checked_f(value, result)` | `si32_error_t` | Checked conversion from `si32_t` to `si32_u8_t`. |
| `si32_cvt_to_u16_sat_f(value)` | `si32_u16_t` | Saturating conversion from `si32_t` to `si32_u16_t`. |
| `si32_cvt_to_u8_sat_f(value)` | `si32_u8_t` | Saturating conversion from `si32_t` to `si32_u8_t`. |
| `si32_cvt_to_u16_wrap_f(value)` | `si32_u16_t` | Wrapping/truncating conversion to `si32_u16_t`. |
| `si32_cvt_to_u8_wrap_f(value)` | `si32_u8_t` | Wrapping/truncating conversion to `si32_u8_t`. |
| `si32_cvt_sign_extend24_f(value, result)` | `si32_error_t` | Sign-extend a 24-bit value to full `si32_t`. |
| `si32_cvt_zero_extend24_f(value, result)` | `si32_error_t` | Zero-extend the low 24 bits of a value. |
| `si32_cvt_try_from_size_f(value, result)` | `si32_error_t` | Checked conversion from `si32_size_t` to `si32_t`. |
| `si32_cvt_to_size_checked_f(value, result)` | `si32_error_t` | Checked conversion from `si32_t` to `si32_size_t`. |
| `si32_cvt_to_gray_f(binary)` | `si32_t` | Encode a binary value to Gray code (reflected binary). |
| `si32_cvt_from_gray_f(gray)` | `si32_t` | Decode a Gray code value to standard binary. |
| `si32_cvt_to_bcd_f(value, result)` | `si32_error_t` | Encode a byte value (0-99) to two BCD nibbles. |
| `si32_cvt_from_bcd_f(bcd, result)` | `si32_error_t` | Decode a packed BCD byte to a binary integer. |
| `si32_cvt_to_sign_magnitude_f(value, result)` | `si32_error_t` | Encode a signed integer to sign-magnitude representation. |
| `si32_cvt_from_sign_magnitude_f(sm, result)` | `si32_error_t` | Decode a sign-magnitude value to two's complement. |
| `si32_cvt_is_negative_f(value)` | `si32_bool_t` | Test whether a two's complement integer is negative. |

---

## Cryptography -- `si32/si32_cryptography.h`

Primitives for stream ciphers, block ciphers, hashes, and public-key support.

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_cry_chacha20_quarter_round_f(a, b, c, d)` | `si32_error_t` | ChaCha20 quarter-round. |
| `si32_cry_siphash_round_f(v0, v1, v2, v3)` | `si32_error_t` | SipHash compression round. |
| `si32_cry_rc4_swap_f(s, i, j)` | `si32_error_t` | RC4 S-box swap step. |
| `si32_cry_trivium_step_f(s1, s2, s3)` | `si32_t` | Trivium stream cipher step. |
| `si32_cry_lfsr_maximal_f(state, poly, next, is_maximal)` | `si32_error_t` | Galois LFSR step with maximal-length polynomial check. |
| `si32_cry_xtea_round_f(v0, v1, k0, k1, sum, new_v0, new_v1)` | `si32_error_t` | XTEA encrypt single round. |
| `si32_cry_speck32_round_f(x, y, k, xo, yo)` | `si32_error_t` | SPECK-32/64 encryption round. |
| `si32_cry_simon32_round_f(x, y, k, xo, yo)` | `si32_error_t` | SIMON-32/64 encryption round. |
| `si32_cry_present_sbox_f(nibble, result)` | `si32_error_t` | PRESENT cipher 4-bit S-box lookup. |
| `si32_cry_feistel_balanced_f(left, right, round_key, new_left, new_right)` | `si32_error_t` | Balanced Feistel network round with XOR round function. |
| `si32_cry_sha1_f_f(b, c, d, round)` | `si32_t` | SHA-1 auxiliary function F (rounds 0-79). |
| `si32_cry_sha256_sigma0_f(x)` | `si32_t` | SHA-256 sigma_0: `ROTR(x,7) ^ ROTR(x,18) ^ SHR(x,3)`. |
| `si32_cry_sha256_sigma1_f(x)` | `si32_t` | SHA-256 sigma_1: `ROTR(x,17) ^ ROTR(x,19) ^ SHR(x,10)`. |
| `si32_cry_sha256_Sigma0_f(x)` | `si32_t` | SHA-256 Sigma_0: `ROTR(x,2) ^ ROTR(x,13) ^ ROTR(x,22)`. |
| `si32_cry_sha256_Sigma1_f(x)` | `si32_t` | SHA-256 Sigma_1: `ROTR(x,6) ^ ROTR(x,11) ^ ROTR(x,25)`. |
| `si32_cry_sha256_round_f(a, b, c, d, e, f, g, h, w, k)` | `si32_error_t` | SHA-256 compression round step. |
| `si32_cry_keccak_theta_d_f(c_xm1, c_xp1)` | `si32_t` | Keccak theta plane-parity D computation for a single lane. |
| `si32_cry_siphash_finalize_f(v0, v1, v2, v3, result)` | `si32_error_t` | SipHash finalization: XOR four state words into a 32-bit tag. |
| `si32_cry_montgomery_reduce_f(t, m, m_inv, result)` | `si32_error_t` | Montgomery reduction: `t * R^-^1 mod m`. |
| `si32_cry_montgomery_mul_step_f(a, b, m, result)` | `si32_error_t` | Montgomery multiplication step: `a*b*R^-^1 mod m`. |
| `si32_cry_barrett_reduce_f(a, m, m_recip, result)` | `si32_error_t` | Barrett reduction with precomputed reciprocal. |
| `si32_cry_dh_small_subgroup_check_f(x, order, mod, safe)` | `si32_error_t` | Small-subgroup check: verify `x^order == 1 (mod m)`. |
| `si32_cry_hmac_ipad_f(key_word)` | `si32_t` | HMAC ipad: `key_word ^ 0x36363636`. |
| `si32_cry_hmac_opad_f(key_word)` | `si32_t` | HMAC opad: `key_word ^ 0x5C5C5C5C`. |
| `si32_cry_poly1305_clamp_f(r)` | `si32_t` | Poly1305 key clamp (RFC 7539 bitmask). |
| `si32_cry_hkdf_mix_f(prk, info, counter)` | `si32_t` | HKDF-like one-step PRF: mix PRK with info and counter. |
| `si32_cry_aes_sbox_bitslice_f(in, result)` | `si32_error_t` | Bitsliced AES S-box (single 32-bit bit-plane). |
| `si32_cry_des_pbox_f(a)` | `si32_t` | DES 32-bit P-box permutation. |
| `si32_cry_modinv_f(a, m, result)` | `si32_error_t` | Variable-time modular multiplicative inverse. |
| `si32_cry_xtea_round_decrypt_f(v0, v1, k0, k1, sum, new_v0, new_v1)` | `si32_error_t` | XTEA decrypt single round. |
| `si32_cry_speck32_round_inv_f(x, y, k, xo, yo)` | `si32_error_t` | SPECK-32/64 decryption round (inverse). |
| `si32_cry_simon32_round_inv_f(x, y, k, xo, yo)` | `si32_error_t` | SIMON-32/64 decryption round (inverse). |
| `si32_cry_present_sbox_inv_f(nibble, result)` | `si32_error_t` | PRESENT inverse S-box for decryption. |
| `si32_cry_ascon_round_f(x0, x1, x2, x3, x4, rnd, o0, o1, o2, o3, o4)` | `si32_error_t` | Ascon AEAD permutation round (NIST lightweight standard). |
| `si32_cry_gift_sbox_f(nibble, result)` | `si32_error_t` | GIFT cipher 4-bit S-box lookup. |
| `si32_cry_ghash_mul_step_f(h, x, result)` | `si32_error_t` | GCM GHASH multiplication step (GF(2^128) truncated to 32-bit lane). |
| `si32_cry_sha256_ch_f(e, f, g)` | `si32_t` | SHA-256 Ch function: `(e & f) ^ (~e & g)`. |
| `si32_cry_sha256_maj_f(a, b, c)` | `si32_t` | SHA-256 Maj function: `(a & b) ^ (a & c) ^ (b & c)`. |
| `si32_cry_constant_time_memzero_f(arr, len)` | `void` | Zeroize arbitrary byte buffer with compiler barrier. |
| `si32_cry_rsa_import_be_f(bytes, byte_count, limbs, limb_count)` | `si32_error_t` | Import a big-endian byte string into a limb array. |
| `si32_cry_rsa_export_be_f(limbs, limb_count, bytes, byte_count)` | `si32_error_t` | Export a limb array to a fixed-width big-endian byte string. |
| `si32_cry_rsa_modexp_public_f(base, base_count, exponent, exp_count, modulus, mod_count, result, result_count)` | `si32_error_t` | Public-key modular exponentiation over explicit limb arrays. |
| `si32_cry_rsa_modexp_private_ct_f(base, base_count, exponent, exp_count, modulus, mod_count, result, result_count)` | `si32_error_t` | Constant-time private-key modular exponentiation over limb arrays. |
| `si32_cry_crypto_mgf1_counter_mix_f(seed_word, counter, result)` | `si32_error_t` | One-word MGF1-style counter mixing helper. |
| `si32_cry_hchacha20_core_f(input, output)` | `si32_error_t` | HChaCha20 core transformation over a 16-word state. |
| `si32_cry_blake2s_g_f(a, b, c, d, x, y, oa, ob, oc, od)` | `si32_error_t` | BLAKE2s G mixing function. |
| `si32_cry_sha256_schedule_step_f(wm2, wm7, wm15, wm16, result)` | `si32_error_t` | Compute one SHA-256 message-schedule word. |
| `si32_cry_poly1305_block_step_f(acc, r, s, block, result)` | `si32_error_t` | Poly1305 single-block accumulation step. |
| `si32_cry_aes_mixcolumns_word_f(word, result)` | `si32_error_t` | AES MixColumns transform for one packed state word. |
| `si32_cry_aes_inv_mixcolumns_word_f(word, result)` | `si32_error_t` | AES inverse MixColumns transform for one packed state word. |
| `si32_cry_gcm_inc32_f(counter, result)` | `si32_error_t` | Increment low 32 bits of a GCM counter block. |

---

## Decimal Arithmetic -- `si32/si32_decimal.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_dec_make_f(unscaled, scale, result)` | `si32_error_t` | Construct a scaled decimal value. |
| `si32_dec_normalize_f(value, result)` | `si32_error_t` | Normalize a decimal representation by stripping redundant scale. |
| `si32_dec_rescale_f(value, target_scale, result)` | `si32_error_t` | Change decimal scale with overflow-aware adjustment. |
| `si32_dec_add_f(left, right, result)` | `si32_error_t` | Add two scaled decimal values. |
| `si32_dec_sub_f(left, right, result)` | `si32_error_t` | Subtract two scaled decimal values. |
| `si32_dec_mul_f(left, right, result)` | `si32_error_t` | Multiply two scaled decimal values. |
| `si32_dec_div_f(left, right, target_scale, result)` | `si32_error_t` | Divide two scaled decimal values. |
| `si32_dec_round_bankers_f(value, target_scale, result)` | `si32_error_t` | Round a decimal using ties-to-even / bankers rounding. |
| `si32_dec_from_str_f(text, result)` | `si32_error_t` | Parse a decimal string with explicit scale tracking. |
| `si32_dec_to_str_f(value, buffer, buffer_size, written)` | `si32_error_t` | Format a decimal value to a string buffer. |
| `si32_dec_round_floor_f(value, target_scale, result)` | `si32_error_t` | Round a decimal toward negative infinity. |
| `si32_dec_round_ceil_f(value, target_scale, result)` | `si32_error_t` | Round a decimal toward positive infinity. |
| `si32_dec_round_half_up_f(value, target_scale, result)` | `si32_error_t` | Round a decimal using half-up semantics. |
| `si32_dec_round_half_away_f(value, target_scale, result)` | `si32_error_t` | Round a decimal using half-away-from-zero semantics. |
| `si32_dec_mul_pow10_f(value, exponent, result)` | `si32_error_t` | Multiply a decimal by 10^exponent. |
| `si32_dec_tax_bps_f(net, bps, result)` | `si32_error_t` | Compute tax amount from a net amount and basis-point rate. |
| `si32_dec_interest_simple_f(principal, rate_bps, periods, result)` | `si32_error_t` | Compute simple interest from principal, rate, and periods. |
| `si32_dec_compare_f(left, right, result)` | `si32_error_t` | Compare two decimal values. |
| `si32_dec_abs_f(value, result)` | `si32_error_t` | Compute absolute value of a decimal. |
| `si32_dec_neg_f(value, result)` | `si32_error_t` | Negate a decimal value. |

---

## OBD/UDS Diagnostics and DTC Lifecycle -- `si32/si32_diag.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_diag_dtc_status_pack_f(test_failed, confirmed, pending, warning, result)` | `si32_error_t` | Pack a DTC status byte from the four primary diagnostic bits. |
| `si32_diag_dtc_status_unpack_f(status_byte, test_failed, confirmed, pending, warning)` | `si32_error_t` | Unpack a DTC status byte into the four primary diagnostic bits. |
| `si32_diag_dtc_lifecycle_step_f(status_byte, test_failed, clear_request, result)` | `si32_error_t` | Advance the DTC status byte by one monitoring cycle. |
| `si32_diag_readiness_set_f(readiness, monitor_id, result)` | `si32_error_t` | Mark an OBD readiness monitor bit as complete. |
| `si32_diag_readiness_all_f(readiness, required_mask)` | `si32_bool_t` | Test whether all monitors in a required mask are complete. |
| `si32_diag_health_score_step_f(score, fault, incr, decr, lo, hi, result)` | `si32_error_t` | Update a saturating health score based on a fault flag. |
| `si32_diag_event_debounce_step_f(counter, event, on_threshold, state)` | `si32_error_t` | ISO 14229-style threshold-based event debounce step. |
| `si32_diag_freeze_frame_priority_f(status_a, status_b)` | `si32_t` | Select the higher-priority DTC for a freeze-frame storage slot. |
| `si32_diag_dtc_aging_step_f(aging_counter, test_failed, aging_threshold, healed)` | `si32_error_t` | ISO 14229 DTC aging/healing counter step. |
| `si32_diag_nrc_f(result)` | `si32_t` | Map a UDS service result to the appropriate Negative Response Code (NRC). |
| `si32_diag_obd_pid_scale_q16_f(raw, a_q16, b_q16, result)` | `si32_error_t` | Scale a raw ADC count to an OBD PID value using A*raw + B in Q16. |
| `si32_diag_snapshot_hash_step_f(acc, field_value, result)` | `si32_error_t` | One-step hash update for a diagnostic snapshot record integrity check. |

---

## Dimensional Unit Safety -- `si32/si32_dimunits.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_du_pack_f(value, unit_tag, result)` | `si32_error_t` | Pack a value and its unit tag into a single 32-bit word. |
| `si32_du_unpack_f(packed, value, unit_tag)` | `si32_error_t` | Unpack a unit-tagged word into its value and unit tag. |
| `si32_du_unit_ok_f(packed, expected_tag)` | `si32_bool_t` | Check that a packed value's unit tag matches the expected unit. |
| `si32_du_si_prefix_f(value, prefix_exp, result)` | `si32_error_t` | Apply an SI prefix scale factor (10^exp, -9..+9) with overflow guard. |
| `si32_du_plausible_f(converted_value, plausible_min, plausible_max)` | `si32_bool_t` | Plausibility-check a value after a unit conversion. |
| `si32_du_arinc429_bnr_encode_f(value, lsb_q16, field_bits, result)` | `si32_error_t` | Encode an integer as an ARINC 429 BNR field. |
| `si32_du_arinc429_bnr_decode_f(bnr_field, lsb_q16, field_bits, result)` | `si32_error_t` | Decode an ARINC 429 BNR field to a physical integer value. |
| `si32_du_bcd_encode_f(value, result)` | `si32_error_t` | Encode a non-negative integer as packed BCD (up to 8 digits). |
| `si32_du_bcd_decode_f(bcd, result)` | `si32_error_t` | Decode a packed BCD word to a non-negative integer. |

---

## Division -- `si32/si32_division.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_div_floor_div_f(a, b, result)` | `si32_error_t` | Floor division: rounds toward negative infinity. |
| `si32_div_ceil_div_f(a, b, result)` | `si32_error_t` | Ceiling division: rounds toward positive infinity. |
| `si32_div_round_div_f(a, b, result)` | `si32_error_t` | Round division: rounds to nearest integer. |
| `si32_div_div_euclid_f(a, b, result)` | `si32_error_t` | Euclidean division: quotient always rounds toward zero. |
| `si32_div_rem_euclid_f(a, b, result)` | `si32_error_t` | Euclidean remainder: always non-negative. |
| `si32_div_divmod_f(a, b, quot, rem)` | `si32_error_t` | Combined truncating division and remainder. |
| `si32_div_muldiv_f(a, b, c, result)` | `si32_error_t` | Fused multiply-divide `(a * b) / c` via 64-bit intermediate. |
| `si32_div_mod_floor_f(a, b, result)` | `si32_error_t` | Floor modulus: remainder with the sign of the divisor. |
| `si32_div_divmod_euclid_f(a, b, quot, rem)` | `si32_error_t` | Combined Euclidean division and non-negative remainder. |
| `si32_div_div_exact_f(a, b, result)` | `si32_error_t` | Exact division; errors if `a` is not exactly divisible by `b`. |
| `si32_div_round_div_pow2_f(a, shift, result)` | `si32_error_t` | Divide by `2^shift` with rounding to nearest. |
| `si32_div_div_trunc_away_f(a, b, result)` | `si32_error_t` | Truncating division rounding away from zero. |
| `si32_div_mul_high_f(a, b, result)` | `si32_error_t` | Compute the high 32 bits of a 64-bit signed product (a * b) >> 32. |
| `si32_div_ceil_div_pow2_f(a, shift, result)` | `si32_error_t` | Ceiling-divide a non-negative value by a power of two (ceil(a / 2^n)). |
| `si32_div_truncate_to_multiple_f(a, d, result)` | `si32_error_t` | Truncate a value down to the nearest multiple of d (toward zero). |
| `si32_div_round_up_to_multiple_f(a, d, result)` | `si32_error_t` | Round a non-negative value up to the nearest multiple of d. |
| `si32_div_mod_inverse_f(a, m, result)` | `si32_error_t` | Modular multiplicative inverse via extended Euclidean algorithm. |

---

## AUTOSAR End-to-End Protection -- `si32/si32_e2e.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_e2e_counter_next_f(counter, modulus, result)` | `si32_error_t` | Advance an E2E alive/sequence counter by one step, modulo @p modulus. |
| `si32_e2e_counter_delta_ok_f(prev, curr, modulus, max_delta)` | `si32_bool_t` | Validate that a received counter has advanced by an acceptable delta. |
| `si32_e2e_crc8_autosar_step_f(crc, byte)` | `si32_t` | Single-byte CRC-8 update using the AUTOSAR 0x2F polynomial (init 0xFF, final XOR 0xFF). |
| `si32_e2e_p1_data_id_nibble_f(data_id, counter, result)` | `si32_error_t` | Compute the DataID nibble for E2E Profile 1 CRC input. |
| `si32_e2e_p4_header_pack_f(length, counter, data_id, result)` | `si32_error_t` | Pack an E2E Profile 4 header into a 32-bit word. |
| `si32_e2e_p4_header_unpack_f(word, length, counter, data_id)` | `si32_error_t` | Unpack an E2E Profile 4 header from a 32-bit word. |
| `si32_e2e_p5_header_pack_f(counter, crc4, result)` | `si32_error_t` | Pack an E2E Profile 5 header byte (high nibble = counter, low = CRC-4). |
| `si32_e2e_p5_header_unpack_f(byte, counter, crc4)` | `si32_error_t` | Unpack an E2E Profile 5 header byte. |
| `si32_e2e_state_step_f(state, data_available, check_ok, max_error_count, error_count, result)` | `si32_error_t` | Advance the E2E supervisor state machine by one reception cycle. |
| `si32_e2e_check_f(crc_ok, counter_ok, length_ok)` | `si32_bool_t` | Aggregate individual E2E check results into a single pass/fail flag. |
| `si32_e2e_crc8_init_f(data_id_low, data_id_high)` | `si32_t` | Compute the AUTOSAR E2E CRC-8 seed from two Data ID bytes (Profile 4/5). |
| `si32_e2e_crc8_byte_step_f(crc, byte)` | `si32_t` | Advance an AUTOSAR E2E CRC-8/SAE-J1850 accumulator over one byte. |
| `si32_e2e_max_delta_ok_f(delta, max_delta)` | `si32_bool_t` | Validate that an observed counter delta does not exceed the configured MaxDelta. |
| `si32_e2e_state_reset_f(result)` | `si32_error_t` | Reset an E2E receiver state variable to the INIT state. |
| `si32_e2e_p2_crc16_step_f(crc, byte)` | `si32_t` | Advance an AUTOSAR E2E Profile 2 CRC-16/CCITT-FALSE accumulator over one byte. |

---

## Embedded Computing -- `si32/si32_embedded.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_dsp_fixed_div_q16_f(a, b, result)` | `si32_error_t` | Q16 fixed-point division. |
| `si32_dsp_fixed_from_int_q16_f(a)` | `si32_t` | Convert integer to Q16 (`a << 16`). |
| `si32_dsp_fixed_to_int_q16_f(a)` | `si32_t` | Convert Q16 to integer (truncate). |
| `si32_dsp_fixed_round_q16_f(a)` | `si32_t` | Round Q16 to nearest integer. |
| `si32_dsp_scale_q_f(a, b, q, result)` | `si32_error_t` | Scale `value` by `scale / 2^q`. |
| `si32_dsp_crc8_step_f(crc, byte)` | `si32_t` | Single-byte CRC-8 update step. |
| `si32_dsp_crc16_step_f(crc, byte)` | `si32_t` | Single-byte CRC-16 update step. |
| `si32_dsp_fletcher16_step_f(state, byte)` | `si32_t` | Fletcher-16 checksum update step. |
| `si32_dsp_pack_16x2_f(hi, lo)` | `si32_t` | Pack two 16-bit values into one 32-bit word. |
| `si32_dsp_unpack_16_lo_f(a)` | `si32_t` | Extract low 16-bit half, sign-extended. |
| `si32_dsp_unpack_16_hi_f(a)` | `si32_t` | Extract high 16-bit half, sign-extended. |
| `si32_dsp_pack_8x4_f(b3, b2, b1, b0)` | `si32_t` | Pack four bytes into one 32-bit word. |
| `si32_dsp_unpack_8_f(value, index)` | `si32_u8_t` | Extract one of 4 byte lanes. |
| `si32_dsp_sat_add_16x2_f(a, b)` | `si32_t` | SIMD saturating add of two packed 16-bit pairs. |
| `si32_dsp_sat_sub_16x2_f(a, b)` | `si32_t` | SIMD saturating subtract of two packed 16-bit pairs. |
| `si32_dsp_clz_to_shift_f(a)` | `si32_t` | Convert CLZ to normalization shift amount. |
| `si32_dsp_from_q16_to_q31_f(a, result)` | `si32_error_t` | Convert Q16 to Q1.31 format. |
| `si32_dsp_from_q31_to_q16_f(a, result)` | `si32_error_t` | Convert Q1.31 to Q16 format. |
| `si32_dsp_fixed_add_q16_f(a, b, result)` | `si32_error_t` | Q16 addition with overflow check. |
| `si32_dsp_fixed_sub_q16_f(a, b, result)` | `si32_error_t` | Q16 subtraction with overflow check. |
| `si32_dsp_fixed_abs_q16_f(a, result)` | `si32_error_t` | Q16 absolute value with overflow check. |
| `si32_dsp_fixed_floor_q16_f(a)` | `si32_t` | Floor of Q16 value (round toward -INF). |
| `si32_dsp_fixed_ceil_q16_f(a)` | `si32_t` | Ceiling of Q16 value (round toward +INF). |
| `si32_dsp_fixed_frac_q16_f(a)` | `si32_t` | Fractional part of Q16 value (low 16 bits). |
| `si32_dsp_fixed_from_frac_q16_f(num, den, result)` | `si32_error_t` | Convert fraction `num/den` to Q16. |
| `si32_dsp_fixed_mul_q8_f(a, b, result)` | `si32_error_t` | Q23.8 multiplication. |
| `si32_dsp_fixed_div_q8_f(a, b, result)` | `si32_error_t` | Q23.8 division. |
| `si32_dsp_fixed_from_int_q8_f(a)` | `si32_t` | Convert integer to Q23.8. |
| `si32_dsp_fixed_to_int_q8_f(a)` | `si32_t` | Convert Q23.8 to integer (truncate). |
| `si32_dsp_add_16x2_f(a, b)` | `si32_t` | Parallel wrapping add of 2 packed 16-bit values. |
| `si32_dsp_sub_16x2_f(a, b)` | `si32_t` | Parallel wrapping subtract of 2 packed 16-bit values. |
| `si32_dsp_add_8x4_f(a, b)` | `si32_t` | Parallel wrapping add of 4 packed unsigned bytes. |
| `si32_dsp_sub_8x4_f(a, b)` | `si32_t` | Parallel wrapping subtract of 4 packed unsigned bytes. |
| `si32_dsp_sat_add_8x4_f(a, b)` | `si32_t` | Saturating parallel add of 4 packed bytes. |
| `si32_dsp_sat_sub_8x4_f(a, b)` | `si32_t` | Saturating parallel subtract of 4 packed bytes. |
| `si32_dsp_avg_8x4_f(a, b)` | `si32_t` | Byte-wise rounded average of 4 packed bytes. |
| `si32_dsp_max_8x4_f(a, b)` | `si32_t` | Byte-wise unsigned maximum of 4 packed bytes. |
| `si32_dsp_min_8x4_f(a, b)` | `si32_t` | Byte-wise unsigned minimum of 4 packed bytes. |
| `si32_dsp_dead_zone_f(value, threshold)` | `si32_t` | Dead-zone filter: output 0 when `\|value\| < threshold`. |
| `si32_dsp_rate_limit_f(current, target, max_delta)` | `si32_t` | Rate limiter: move toward target by at most `max_delta`. |
| `si32_dsp_iir_step_q16_f(prev_out, input, alpha, result)` | `si32_error_t` | First-order IIR filter step in Q16. |
| `si32_dsp_debounce_shift_f(history, new_bit)` | `si32_t` | Shift new bit into history register for debouncing. |
| `si32_dsp_priority_encode_f(mask)` | `si32_t` | Priority encoder: position of highest set bit, -1 if zero. |
| `si32_dsp_thermometer_to_binary_f(therm)` | `si32_t` | Convert thermometer code to binary count. |
| `si32_dsp_binary_to_thermometer_f(n)` | `si32_t` | Convert binary count to thermometer code. |
| `si32_dsp_onehot_to_binary_f(onehot)` | `si32_t` | Convert one-hot encoding to bit position; -1 if not one-hot. |
| `si32_dsp_binary_to_onehot_f(pos, result)` | `si32_error_t` | Convert bit position to one-hot encoding. |
| `si32_dsp_is_onehot_f(a)` | `si32_bool_t` | Check if exactly one bit is set. |
| `si32_dsp_mul_16x2_f(a, b)` | `si32_t` | SIMD-in-register: packed 16-bit multiply (low 16 bits of each product). |
| `si32_dsp_abs_16x2_f(a)` | `si32_t` | SIMD-in-register: packed 16-bit absolute value (saturating). |
| `si32_dsp_abs_8x4_f(a)` | `si32_t` | SIMD-in-register: packed 8-bit absolute value. |
| `si32_dsp_hadd_16x2_f(a)` | `si32_t` | Horizontal add: sum of two packed 16-bit halves. |
| `si32_dsp_hadd_8x4_f(a)` | `si32_t` | Horizontal add: sum of four packed bytes. |
| `si32_dsp_sad_8x4_f(a, b)` | `si32_t` | Sum of absolute differences of 4 packed byte pairs. |
| `si32_dsp_pwm_duty_f(period, duty_percent, result)` | `si32_error_t` | PWM compare value: `period * duty_percent / 100`. |
| `si32_dsp_timer_prescaler_f(clk_hz, target_hz, result)` | `si32_error_t` | Nearest prescaler value: `round(clk_hz / target_hz)`. |
| `si32_dsp_moving_avg_step_f(avg, sample, n, result)` | `si32_error_t` | Simple moving average update: `avg + (sample - avg) / n`. |
| `si32_dsp_signed_saturate_16_f(a)` | `si32_t` | Saturate to signed 16-bit range `[-32768, 32767]`. |
| `si32_dsp_signed_saturate_8_f(a)` | `si32_t` | Saturate to signed 8-bit range `[-128, 127]`. |

---

## Endianness and Byte-Order Conversion -- `si32/si32_endian.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_end_bswap16_f(value, result)` | `si32_error_t` | Swap the byte order of a 16-bit unsigned value. |
| `si32_end_bswap32_f(value, result)` | `si32_error_t` | Swap the byte order of a 32-bit unsigned value. |
| `si32_end_u16_to_le_f(value, out)` | `si32_error_t` | Encode a 16-bit value into two little-endian bytes. |
| `si32_end_u16_to_be_f(value, out)` | `si32_error_t` | Encode a 16-bit value into two big-endian bytes. |
| `si32_end_le_to_u16_f(in, result)` | `si32_error_t` | Decode a 16-bit little-endian value from two bytes. |
| `si32_end_be_to_u16_f(in, result)` | `si32_error_t` | Decode a 16-bit big-endian value from two bytes. |
| `si32_end_u32_to_le_f(value, out)` | `si32_error_t` | Encode a 32-bit value into four little-endian bytes. |
| `si32_end_u32_to_be_f(value, out)` | `si32_error_t` | Encode a 32-bit value into four big-endian bytes. |
| `si32_end_le_to_u32_f(in, result)` | `si32_error_t` | Decode a 32-bit little-endian value from four bytes. |
| `si32_end_be_to_u32_f(in, result)` | `si32_error_t` | Decode a 32-bit big-endian value from four bytes. |
| `si32_end_host_is_le_f()` | `si32_t` | Return 1 if the host is little-endian, 0 if big-endian. |
| `si32_end_ntoh32_f(net, result)` | `si32_error_t` | Convert a 32-bit network-byte-order value to host order. |
| `si32_end_hton32_f(host, result)` | `si32_error_t` | Convert a 32-bit host-order value to network byte order. |

---

## Error Detection and Coding -- `si32/si32_error_coding.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_cod_crc32_finalize_f(crc)` | `si32_t` | Finalize a CRC-32 accumulator. |
| `si32_cod_crc32_combine_f(crc_left, crc_right, right_length, result)` | `si32_error_t` | Combine two CRC-32 accumulators as if buffers were concatenated. |
| `si32_cod_crc32c_finalize_f(crc)` | `si32_t` | Finalize a CRC-32C accumulator. |
| `si32_cod_adler32_step_f(state, byte)` | `si32_t` | Single-byte Adler-32 update step. |
| `si32_cod_fletcher32_step_f(state, word)` | `si32_t` | Single-word Fletcher-32 update step. |
| `si32_cod_hamming_syndrome_7_4_f(code, result)` | `si32_error_t` | Compute the Hamming(7,4) syndrome for a codeword. |
| `si32_cod_interleave_bytes_f(input, input_length, stride, output)` | `si32_error_t` | Byte interleaving helper for coded streams. |
| `si32_cod_deinterleave_bytes_f(input, input_length, stride, output)` | `si32_error_t` | Reverse byte interleaving for coded streams. |
| `si32_cod_rs_gf256_mul_f(left, right, result)` | `si32_error_t` | Reed-Solomon style GF(2^8) multiplication helper. |
| `si32_cod_rs_poly_eval_f(coefficients, count, point, result)` | `si32_error_t` | Evaluate a GF-style polynomial for coding workflows. |
| `si32_cod_crc16_step_f(crc, byte)` | `si32_t` | Update a running CRC-16/CCITT state with one byte. |
| `si32_cod_crc16_finalize_f(crc)` | `si32_t` | Finalize a CRC-16 accumulator. |
| `si32_cod_crc16_combine_f(crc_left, crc_right, right_length, result)` | `si32_error_t` | Combine two CRC-16 values as if the input buffers were concatenated. |
| `si32_cod_crc32_residue_ok_f(crc, residue)` | `si32_bool_t` | Test whether a CRC-32 value matches a required residue. |
| `si32_cod_fletcher32_finalize_f(state)` | `si32_t` | Finalize a Fletcher-32 accumulator. |
| `si32_cod_adler32_finalize_f(state)` | `si32_t` | Finalize an Adler-32 accumulator. |
| `si32_cod_interleave_block_index_f(index, rows, cols, result)` | `si32_error_t` | Map linear index to interleaved block index. |
| `si32_cod_deinterleave_block_index_f(index, rows, cols, result)` | `si32_error_t` | Map interleaved block index back to linear order. |
| `si32_cod_golay24_syndrome_f(word, result)` | `si32_error_t` | Compute Golay(24,12)-style syndrome for a packed word. |
| `si32_cod_golay24_parity_f(data, result)` | `si32_error_t` | Compute parity bits for Golay(24,12)-style encoding. |
| `si32_cod_crc32_step_f(crc, byte)` | `si32_t` | Single-byte CRC-32 update step (IEEE 802.3 / Ethernet polynomial 0xEDB88320). |
| `si32_cod_crc32c_step_f(crc, byte)` | `si32_t` | Single-byte CRC-32C (Castagnoli) update step (polynomial 0x82F63B78). |
| `si32_cod_inverted_copy_check_f(value, inv_copy)` | `si32_bool_t` | Constant-time verify that a value equals the bitwise complement of its stored inverse. |
| `si32_cod_longitudinal_parity_f(words, count, result)` | `si32_error_t` | Compute XOR longitudinal parity over a word array. |

---

## Event Logging and Traceability -- `si32/si32_eventlog.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_evl_push_f(buf, capacity, head, event)` | `si32_error_t` | Push an event word into a circular log buffer. |
| `si32_evl_read_f(buf, capacity, head, age, result)` | `si32_error_t` | Read an event from a circular log by age (0 = most recent). |
| `si32_evl_count_f(head, capacity, count)` | `si32_error_t` | Return the number of valid entries in a circular log. |
| `si32_evl_push_filtered_f(buf, capacity, head, event, severity, min_severity)` | `si32_error_t` | Severity-filtered push: append only when severity >= threshold. |
| `si32_evl_wrapped_f(head, capacity)` | `si32_bool_t` | Test whether the circular log has wrapped and overwritten old entries. |
| `si32_evl_hwm_update_f(hwm, current)` | `si32_error_t` | Update the event-log overflow high-water-mark. |
| `si32_evl_freeze_gate_f(head, capacity)` | `si32_bool_t` | Gate a freeze-frame capture: return true only when log has free space. |
| `si32_evl_window_hash_f(buf, capacity, head, window_size, hash)` | `si32_error_t` | XOR-fold a window of recent log entries for tamper detection. |

---

## Fault Classification and Recovery Helpers -- `si32/si32_fault.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_flt_severity_f(error, result)` | `si32_error_t` | Map a library error/status code to a fault severity level. |
| `si32_flt_is_retryable_f(error)` | `si32_bool_t` | Test whether an error is suitable for retry/recovery handling. |
| `si32_flt_is_fatal_f(error)` | `si32_bool_t` | Test whether an error should be treated as fatal. |
| `si32_flt_counter_step_f(counter, asserted, increment, decrement, result)` | `si32_error_t` | Update a saturating fault counter with configurable increment/decrement. |
| `si32_flt_latch_step_f(latched, asserted, clear_request, result)` | `si32_error_t` | Update a latched-fault state with optional clear request. |
| `si32_flt_trip_step_f(counter, threshold, asserted, tripped)` | `si32_error_t` | Test whether a fault should trip based on counter, threshold, and assertion. |
| `si32_flt_backoff_step_f(retries, base_delay, cap_delay, result)` | `si32_error_t` | Compute a capped retry backoff delay. |
| `si32_flt_code_pack_f(domain, code, severity, result)` | `si32_error_t` | Pack domain, code, and severity into a single diagnostic word. |
| `si32_flt_code_unpack_f(word, domain, code, severity)` | `si32_error_t` | Unpack domain, code, and severity from a diagnostic word. |
| `si32_flt_escalate_f(current_severity, repeat_count, limit, result)` | `si32_error_t` | Escalate fault severity after repeated occurrences. |
| `si32_flt_recovery_window_ok_f(since_fault, minimum_quiet_time)` | `si32_bool_t` | Check whether enough quiet time has passed to allow recovery. |
| `si32_flt_domain_classify_f(fault_code, context, result)` | `si32_error_t` | Classify a fault into a domain category (hardware / software / transient / external). |
| `si32_flt_inhibit_guard_f(fault_is_real, test_mode_active)` | `si32_bool_t` | Guard that inhibits fault recording during deliberate test mode. |
| `si32_flt_freeze_frame_priority_f(severity, age, max_age, max_priority, result)` | `si32_error_t` | Compute the priority for capturing a fault freeze-frame record. |
| `si32_flt_age_step_f(age, expired)` | `si32_error_t` | Age a fault entry by one tick and signal when it has expired. |
| `si32_flt_isolation_mask_f(failed_mask, dep_mask)` | `si32_t` | Compute a fault isolation mask given a set of failed component bits. |

---

## Fixed-Point Math -- `si32/si32_fixed.h`

Q-format notation: Q16 = Q15.16 (15 integer bits, 16 fractional bits).

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_fix_q16_to_q8_f(a, result)` | `si32_error_t` | Convert Q16 to Q8 (Q23.8) format. |
| `si32_fix_q8_to_q16_f(a)` | `si32_t` | Convert Q8 to Q16 format. |
| `si32_fix_q16_to_q24_f(a, result)` | `si32_error_t` | Convert Q16 to Q24 (Q7.24) format. |
| `si32_fix_q24_to_q16_f(a)` | `si32_t` | Convert Q24 to Q16 format. |
| `si32_fix_qconv_f(a, q_in, q_out, result)` | `si32_error_t` | Generic Q-format conversion. |
| `si32_fix_sincos_q16_f(angle_q16, sin_q16, cos_q16)` | `si32_error_t` | Simultaneous sine and cosine in Q16. |
| `si32_fix_atan2_full_q16_f(y, x, result)` | `si32_error_t` | Full-circle `atan2` result in Q16 (0 = 0deg, 65536 = 360deg). |
| `si32_fix_deg_to_q16rad_f(degrees)` | `si32_t` | Convert integer degrees to Q16 radians. |
| `si32_fix_q16rad_to_deg_f(rad_q16)` | `si32_t` | Convert Q16 radians to integer degrees. |
| `si32_fix_exp2_q16_f(x_q16, result)` | `si32_error_t` | `2^x` in Q16. |
| `si32_fix_ln_q16_f(x_q16, result)` | `si32_error_t` | Natural logarithm in Q16. |
| `si32_fix_log2_q16_f(x_q16, result)` | `si32_error_t` | Base-2 logarithm in Q16. |
| `si32_fix_exp_q16_f(x_q16, result)` | `si32_error_t` | `e^x` in Q16. |
| `si32_fix_sqrt_q16_f(x_q16, result)` | `si32_error_t` | Square root in Q16. |
| `si32_fix_recip_q16_f(x_q16, result)` | `si32_error_t` | Reciprocal `1/x` in Q16. |
| `si32_fix_rsqrt_q16_f(x_q16, result)` | `si32_error_t` | Reciprocal square root `1/sqrt(x)` in Q16. |
| `si32_fix_mul_q15_f(a, b)` | `si32_t` | Q1.31 multiply returning Q15 result. |
| `si32_fix_mac_q15_f(acc, a, b)` | `si32_t` | Q15 multiply-accumulate. |
| `si32_fix_normalize_q15_f(value, normalized, exponent)` | `si32_error_t` | Normalize a Q15 value to full scale. |
| `si32_fix_pid_step_q16_f(setpoint, measured, kp_q16, ki_q16, kd_q16, integral, prev_error, output)` | `si32_error_t` | Single PID controller step in Q16. |
| `si32_fix_slope_q16_f(dy, dx, result)` | `si32_error_t` | Compute slope `(y2 - y1) / (x2 - x1)` in Q16. |
| `si32_fix_hysteresis_q16_f(state, value, lo_q16, hi_q16)` | `si32_t` | Hysteresis comparator step in Q16. |
| `si32_fix_tan_q16_f(angle_q16, result)` | `si32_error_t` | Tangent in Q16 via `sin/cos`. |
| `si32_fix_asin_q16_f(x_q16, result)` | `si32_error_t` | Arcsine in Q16 (CORDIC or polynomial). |
| `si32_fix_acos_q16_f(x_q16, result)` | `si32_error_t` | Arccosine in Q16. |
| `si32_fix_pow_q16_f(base_q16, exp_q16, result)` | `si32_error_t` | General power `base^exp` in Q16 via `exp(exp * ln(base))`. |
| `si32_fix_clamp_q16_f(value, lo, hi, result)` | `si32_error_t` | Clamp a Q16 value to `[lo, hi]`. |
| `si32_fix_sinh_q16_f(x_q16, result)` | `si32_error_t` | Hyperbolic sine in Q16. |
| `si32_fix_cosh_q16_f(x_q16, result)` | `si32_error_t` | Hyperbolic cosine in Q16. |
| `si32_fix_tanh_q16_f(x_q16, result)` | `si32_error_t` | Hyperbolic tangent in Q16. |
| `si32_fix_log10_q16_f(x_q16, result)` | `si32_error_t` | Base-10 logarithm in Q16. |
| `si32_fix_lerp_q16_f(a_q16, b_q16, t_q16, result)` | `si32_error_t` | Linear interpolation of two Q16 values with clamped parameter t. |
| `si32_fix_smooth_step_q16_f(t_q16, result)` | `si32_error_t` | Cubic smoothstep (3t^2-2t^3) in Q16 -- C^1 at both endpoints. |
| `si32_fix_clamp_mag_q16_f(x_q16, mag_q16, result)` | `si32_error_t` | Clamp a Q16 value to a symmetric magnitude bound [-mag, +mag]. |
| `si32_fix_bilinear_q16_f(v00, v10, v01, v11, tx_q16, ty_q16, result)` | `si32_error_t` | Bilinear interpolation of four Q16 corner values on a unit square. |
| `si32_fix_wrap_unit_q16_f(x_q16, result)` | `si32_error_t` | Wrap a Q16 value to the half-open symmetric unit range [-65536, +65536). |

---

## Table-Driven Finite State Machine -- `si32/si32_fsm.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_fsm_transition_f(table, count, current, event, next_state, action_id)` | `si32_error_t` | Look up the next state and action for a (state, event) pair. |
| `si32_fsm_is_valid_event_f(table, count, current, event)` | `si32_bool_t` | Test whether a (state, event) pair has a defined transition. |
| `si32_fsm_outgoing_count_f(table, count, state, result)` | `si32_error_t` | Count the number of defined transitions from a given state. |
| `si32_fsm_max_dwell_step_f(current_state, previous_state, ticks, max_ticks, tripped)` | `si32_error_t` | Tick-based maximum-dwell monitor -- trip a flag if over time. |
| `si32_fsm_force_safe_state_f(current, safe_state, trigger, result)` | `si32_error_t` | Forced transition to a known-safe state. |
| `si32_fsm_audit_step_f(hash, from_state, event, to_state, result)` | `si32_error_t` | Update an FSM audit-trail hash with one (state, event, next) triple. |
| `si32_fsm_entry_debounce_step_f(current, pending, counter, hold_ticks, result)` | `si32_error_t` | Entry-guard debounce -- require N consecutive ticks before committing. |
| `si32_fsm_state_timeout_step_f(state, tracked_state, ticks, max_ticks, tripped)` | `si32_error_t` | Tick-based maximum-time-in-state monitor -- trips a flag at threshold. |
| `si32_fsm_event_count_step_f(event, target_event, count, threshold, tripped)` | `si32_error_t` | Count occurrences of a specific event and trip at a threshold. |
| `si32_fsm_safe_entry_allowed_f(condition_flags, required_mask)` | `si32_bool_t` | Guard that checks all precondition flags before allowing state entry. |
| `si32_fsm_entry_id_f(state, entry_count)` | `si32_t` | Compute a packed monotonic entry ID for certification traceability. |
| `si32_fsm_reachable_f(table, state_count, from_state, to_state)` | `si32_bool_t` | Test whether a target state is directly reachable from a source state in the table. |
| `si32_fsm_history_save_f(new_state, history, depth, head)` | `si32_error_t` | Push the current state onto a circular history log. |
| `si32_fsm_history_restore_f(history, depth, head, steps_back, result)` | `si32_error_t` | Retrieve a historical state from the circular log at a given depth. |
| `si32_fsm_concurrent_count_f(active_mask)` | `si32_t` | Count the number of active parallel regions (set bits in region mask). |
| `si32_fsm_cyclomatic_bound_f(state_count, event_count, result)` | `si32_error_t` | Compute the McCabe cyclomatic complexity bound (E - N + 2) for the FSM. |

---

## Computational Geometry -- `si32/si32_geometry.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_geo_segment_intersect_f(a0, a1, b0, b1, result)` | `si32_error_t` | Test whether two line segments intersect. |
| `si32_geo_segment_intersection_point_q16_f(a0, a1, b0, b1, result_q16)` | `si32_error_t` | Compute Q16 intersection point of two segments when defined. |
| `si32_geo_point_in_polygon_f(vertices, count, point, result)` | `si32_error_t` | Point-in-polygon classification. |
| `si32_geo_polygon_area2_f(vertices, count, result)` | `si32_error_t` | Signed doubled polygon area via shoelace formula. |
| `si32_geo_rect_intersect_f(ax, ay, aw, ah, bx, by, bw, bh, rx, ry, rw, rh)` | `si32_error_t` | Axis-aligned rectangle intersection rectangle. |
| `si32_geo_aabb_union_f(ax, ay, aw, ah, bx, by, bw, bh, rx, ry, rw, rh)` | `si32_error_t` | Axis-aligned rectangle union bounds. |
| `si32_geo_project_point_segment_q16_f(point, seg0, seg1, result_q16)` | `si32_error_t` | Project a point onto a segment in Q16 coordinates. |
| `si32_geo_distance_point_segment_sq_f(point, seg0, seg1, result)` | `si32_error_t` | Squared distance from point to segment. |
| `si32_geo_is_convex_polygon_f(vertices, count, result)` | `si32_error_t` | Check whether a polygon is convex. |
| `si32_geo_polygon_winding_f(vertices, count, result)` | `si32_error_t` | Determine polygon winding orientation. |
| `si32_geo_polygon_centroid_q16_f(vertices, count, result_q16)` | `si32_error_t` | Compute polygon centroid in Q16 coordinates. |
| `si32_geo_polygon_bbox_f(vertices, count, min_x, min_y, max_x, max_y)` | `si32_error_t` | Compute axis-aligned bounding box of a polygon. |
| `si32_geo_line_intersection_q16_f(a0, a1, b0, b1, result_q16)` | `si32_error_t` | Compute intersection point of two infinite lines in Q16. |
| `si32_geo_convex_polygon_contains_f(vertices, count, point, result)` | `si32_error_t` | Test whether a point lies inside a convex polygon. |
| `si32_geo_project_point_line_q16_f(point, line0, line1, result_q16)` | `si32_error_t` | Project a point onto an infinite line in Q16 coordinates. |
| `si32_geo_polyline_length_q16_f(vertices, count, result_q16)` | `si32_error_t` | Compute polyline length in Q16. |
| `si32_geo_rect_contains_f(x, y, w, h, px, py)` | `si32_bool_t` | Test whether a point lies inside an axis-aligned rectangle. |
| `si32_geo_clip_segment_cohen_sutherland_f(p0, p1, xmin, ymin, xmax, ymax, out0, out1)` | `si32_error_t` | Clip a segment to an axis-aligned rectangle using Cohen-Sutherland. |
| `si32_geo_triangle_area2_f(a, b, c, result)` | `si32_error_t` | Compute twice the signed area of a triangle using the cross-product formula. |
| `si32_geo_point_on_segment_f(a, b, p)` | `si32_bool_t` | Test whether a point lies on a line segment (collinearity + bounding box). |
| `si32_geo_ellipse_contains_q16_f(px, py, cx, cy, rx_q16, ry_q16)` | `si32_bool_t` | Test whether a point lies inside an axis-aligned ellipse in Q16. |
| `si32_geo_rect_area_f(xmin, ymin, xmax, ymax, result)` | `si32_error_t` | Compute the area of an axis-aligned rectangle with overflow detection. |
| `si32_geo_circumradius_sq_f(a, b, c, result)` | `si32_error_t` | Compute the squared circumradius of a triangle (4*R^2 without sqrt). |

---

## Graphics -- `si32/si32_graphics.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_gfx_argb_pack_f(a, r, g, b)` | `si32_t` | Pack ARGB channels into a 32-bit color word. |
| `si32_gfx_argb_channel_f(argb, channel, result)` | `si32_error_t` | Extract one ARGB channel (0=A, 1=R, 2=G, 3=B). |
| `si32_gfx_rgb565_pack_f(r5, g6, b5)` | `si32_t` | Pack R5G6B5 into a 16-bit color word. |
| `si32_gfx_rgb565_unpack_f(rgb565, r, g, b)` | `si32_error_t` | Unpack R5G6B5 color into R, G, B components. |
| `si32_gfx_alpha_blend_f(src, dst)` | `si32_t` | Alpha blend: `dst*(255-alpha)/255 + src*alpha/255`. |
| `si32_gfx_premultiply_alpha_f(argb)` | `si32_t` | Pre-multiply RGB channels by alpha. |
| `si32_gfx_color_lerp_f(a, b, t)` | `si32_t` | Per-channel linear interpolation between two ARGB colors. |
| `si32_gfx_argb_to_luma_f(argb)` | `si32_t` | Convert ARGB to luminance (Y): `0.299R + 0.587G + 0.114B`. |
| `si32_gfx_color_dist_sq_f(a, b)` | `si32_t` | Squared Euclidean distance between two ARGB colors. |
| `si32_gfx_gamma_encode_f(linear)` | `si32_t` | Linear to sRGB gamma encode (integer approximation). |
| `si32_gfx_gamma_decode_f(encoded)` | `si32_t` | sRGB gamma to linear decode (integer approximation). |
| `si32_gfx_bresenham_step_f(err, dx, dy, new_err, step_y)` | `si32_error_t` | Single step of Bresenham's line algorithm. |
| `si32_gfx_midpoint_circle_step_f(x, y, d, xo, yo, d_next)` | `si32_error_t` | Single step of the midpoint circle algorithm. |
| `si32_gfx_edge_function_f(ax, ay, bx, by, px, py)` | `si32_t` | Edge function for triangle rasterization. |
| `si32_gfx_barycentric_f(ax, ay, bx, by, cx, cy, px, py, u, v, w)` | `si32_error_t` | Compute barycentric coordinates of point P in triangle ABC. |
| `si32_gfx_point_in_triangle_f(ax, ay, bx, by, cx, cy, px, py)` | `si32_bool_t` | Test if a point lies inside a triangle. |
| `si32_gfx_rotate2d_q16_f(x, y, sin_q16, cos_q16, xo, yo)` | `si32_error_t` | 2D rotation by a Q16 angle. |
| `si32_gfx_persp_divide_q16_f(x, w, result)` | `si32_error_t` | Perspective divide: `(xw/w, yw/w)` in Q16. |
| `si32_gfx_fog_linear_q16_f(z, near, far_, result)` | `si32_error_t` | Linear fog factor in Q16: 0 at `z_near`, 65536 at `z_far`. |
| `si32_gfx_viewport_transform_f(ndc_q16, size, pixel)` | `si32_error_t` | Transform NDC coordinates to viewport pixel coordinates. |
| `si32_gfx_bayer4_threshold_f(x, y)` | `si32_t` | Bayer 4*4 ordered dither threshold at pixel `(x, y)`. |
| `si32_gfx_dither_quantize_f(value, levels, quantized, error)` | `si32_error_t` | Dithered quantization: quantize `value` to `levels` using `threshold`. |
| `si32_gfx_scanline_interp_step_f(start, end, width, step_q16)` | `si32_error_t` | Scanline interpolation step: advance an attribute by its delta. |
| `si32_gfx_zbuffer_test_update_f(zbuf, new_depth)` | `si32_t` | Z-buffer test and update: return 1 if passes, 0 otherwise. |
| `si32_gfx_rgb565_to_argb_f(color)` | `si32_t` | Expand RGB565 to full ARGB8888 (alpha=255). |
| `si32_gfx_argb_to_rgb565_f(argb)` | `si32_t` | Compress ARGB8888 to RGB565 (drop alpha). |
| `si32_gfx_color_multiply_f(a, b)` | `si32_t` | Per-channel 8-bit multiply: `(a_ch * b_ch) / 255`. |
| `si32_gfx_midpoint_ellipse_step_f(x, y, rx, ry, region, err, result_x, result_y, result_err)` | `si32_error_t` | Single step of the midpoint ellipse algorithm. |
| `si32_gfx_cohen_sutherland_code_f(x, y, xmin, ymin, xmax, ymax)` | `si32_t` | Compute Cohen-Sutherland outcode for line clipping. |
| `si32_gfx_color_invert_f(argb)` | `si32_t` | Invert RGB channels: `255 - ch` (preserve alpha). |
| `si32_gfx_color_grayscale_f(argb)` | `si32_t` | Convert ARGB to grayscale ARGB (all channels = luma). |
| `si32_gfx_additive_blend_f(a, b)` | `si32_t` | Additive color blend: per-channel `min(a_ch + b_ch, 255)`. |

---

## System Health Aggregation and SIL Tracking -- `si32/si32_health.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_hlt_min_score_f(scores, count, result)` | `si32_error_t` | Compute the minimum health score across N channels. |
| `si32_hlt_weighted_score_f(scores, weights, count, result)` | `si32_error_t` | Compute a confidence-weighted composite health score. |
| `si32_hlt_sil_level_f(score, thresholds, count, result)` | `si32_error_t` | Map a health score to an effective SIL/ASIL level. |
| `si32_hlt_trend_f(prev, curr, dead_band, result)` | `si32_error_t` | Detect the health trend over a short window (+1 rising, 0 stable, -1 falling). |
| `si32_hlt_channel_online_step_f(score, online, online_threshold, offline_threshold, result)` | `si32_error_t` | Determine whether a channel is sufficiently healthy to remain online. |
| `si32_hlt_decay_step_f(prev_score, target, alpha_q16, result)` | `si32_error_t` | Step an exponential health decay toward a target score. |
| `si32_hlt_penalize_f(score, penalty, result)` | `si32_error_t` | Apply a penalty to a health score and clamp to [0, 1000]. |
| `si32_hlt_credit_f(score, credit, result)` | `si32_error_t` | Apply a recovery credit to a health score and clamp to [0, 1000]. |
| `si32_hlt_all_above_f(scores, count, minimum)` | `si32_bool_t` | Test whether all channels meet a minimum health requirement. |
| `si32_hlt_degraded_count_f(scores, count, threshold, result)` | `si32_error_t` | Count how many channels are below a health threshold. |
| `si32_hlt_all_below_f(scores, count, threshold)` | `si32_bool_t` | Test whether all channel health scores fall below a threshold. |
| `si32_hlt_recovery_gate_f(score, recovery_threshold, quiet_ticks, min_quiet, result)` | `si32_error_t` | Gate health recovery: require minimum score AND minimum quiet time. |
| `si32_hlt_score_floor_f(score, floor_penalty, result)` | `si32_error_t` | Apply a permanent floor penalty that clamps the score ceiling. |
| `si32_hlt_audit_fail_step_f(fail_count, event, threshold, tripped)` | `si32_error_t` | Accumulate audit failures and trip when a threshold is reached. |
| `si32_hlt_component_isolate_mask_f(health_scores, count, threshold)` | `si32_t` | Bitmask of components whose health score is below threshold. |

---

## Software Self-Integrity and Control-Flow Checking -- `si32/si32_integrity.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_int_checkpoint_step_f(signature, checkpoint_id)` | `si32_error_t` | Record a control-flow checkpoint into a running XOR signature. |
| `si32_int_signature_ok_f(signature, golden)` | `si32_bool_t` | Verify a control-flow signature matches a golden reference. |
| `si32_int_signature_reset_f(signature)` | `si32_error_t` | Reset a control-flow signature accumulator to zero. |
| `si32_int_sequence_step_f(expected_id, observed_id)` | `si32_error_t` | Advance a strictly-ordered checkpoint counter; fails on violation. |
| `si32_int_wcet_consume_f(remaining_budget, cost, overrun)` | `si32_error_t` | Consume a WCET execution budget and signal overrun when exhausted. |
| `si32_int_wcet_replenish_f(remaining_budget, capacity)` | `si32_error_t` | Replenish a WCET budget at the start of a new period. |
| `si32_int_assert_f(condition, severity_level)` | `si32_error_t` | Runtime assertion with severity-tagged error return. |
| `si32_int_unreachable_f()` | `si32_error_t` | Mark a code path as unreachable; always returns SI32_ERROR_DOMAIN. |
| `si32_int_golden_compute_f(ids, count, golden)` | `si32_error_t` | Pre-compute the expected golden signature for a checkpoint ID sequence. |

---

## Interval Arithmetic -- `si32/si32_interval.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_ivl_make_f(minimum, maximum, result)` | `si32_error_t` | Construct a closed interval. |
| `si32_ivl_normalize_f(interval, result)` | `si32_error_t` | Sort interval endpoints into canonical order. |
| `si32_ivl_contains_f(interval, value)` | `si32_bool_t` | Check whether a value lies inside an interval. |
| `si32_ivl_overlaps_f(left, right)` | `si32_bool_t` | Check whether two intervals overlap. |
| `si32_ivl_width_f(interval, result)` | `si32_error_t` | Compute interval width. |
| `si32_ivl_midpoint_f(interval, result)` | `si32_error_t` | Compute the interval midpoint. |
| `si32_ivl_intersect_f(left, right, result)` | `si32_error_t` | Compute the intersection of two intervals. |
| `si32_ivl_hull_f(left, right, result)` | `si32_error_t` | Compute the convex hull / covering interval. |
| `si32_ivl_expand_f(interval, amount, result)` | `si32_error_t` | Expand an interval by a symmetric radius. |
| `si32_ivl_add_f(left, right, result)` | `si32_error_t` | Interval addition. |
| `si32_ivl_sub_f(left, right, result)` | `si32_error_t` | Interval subtraction. |
| `si32_ivl_mul_f(left, right, result)` | `si32_error_t` | Interval multiplication. |
| `si32_ivl_div_f(left, right, result)` | `si32_error_t` | Interval division with divisor interval validation. |
| `si32_ivl_clamp_f(value, interval, result)` | `si32_error_t` | Clamp a value to the closed interval [lo, hi]. |
| `si32_ivl_equal_f(a, b)` | `si32_bool_t` | Test two intervals for equality (after normalization). |
| `si32_ivl_dist_to_edge_f(value, ivl, result)` | `si32_error_t` | Compute the distance from a value to the nearest interval edge. |
| `si32_ivl_shift_f(ivl, offset, result)` | `si32_error_t` | Shift an interval by a constant offset with overflow detection. |
| `si32_ivl_scale_q16_f(ivl, scale_q16, result)` | `si32_error_t` | Scale an interval by a Q16 factor. |

---

## Scalar Kalman Filter (Q16) -- `si32/si32_kalman.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_kf_predict_state_q16_f(x_q16, u_q16, a_q16, b_q16, result_q16)` | `si32_error_t` | Kalman predict step -- propagate the state estimate forward. |
| `si32_kf_predict_cov_q16_f(p_q16, a_q16, q_q16, result_q16)` | `si32_error_t` | Kalman predict step -- propagate the error covariance. |
| `si32_kf_gain_q16_f(p_q16, h_q16, r_q16, result_q16)` | `si32_error_t` | Kalman gain calculation -- compute the optimal Kalman gain. |
| `si32_kf_innovation_q16_f(z_q16, x_q16, h_q16, result_q16)` | `si32_error_t` | Kalman measurement residual (innovation) computation. |
| `si32_kf_update_state_q16_f(x_q16, k_q16, innov_q16, result_q16)` | `si32_error_t` | Kalman update step -- fuse measurement into state estimate. |
| `si32_kf_update_cov_q16_f(p_q16, k_q16, h_q16, result_q16)` | `si32_error_t` | Kalman update step -- update the error covariance. |
| `si32_kf_gate_test_q16_f(innov_sq_q16, inno_cov_q16, gate_q16)` | `si32_bool_t` | Mahalanobis-distance-squared gate test for outlier rejection. |
| `si32_kf_innov_cov_q16_f(p_q16, h_q16, r_q16, result_q16)` | `si32_error_t` | Compute the innovation covariance S = H^2*P^- + R. |
| `si32_kf_adapt_cov_q16_f(cov_q16, nis_q16, expected_q16, min_q16, max_q16, result_q16)` | `si32_error_t` | Adaptive noise covariance scaling for adaptive Kalman filtering. |
| `si32_kf_complementary_step_q16_f(high_rate_q16, low_rate_q16, alpha_q16, result_q16)` | `si32_error_t` | Complementary filter step (first-order alternative to full Kalman). |
| `si32_kf_outlier_reject_q16_f(innov_sq_q16, gate_sq_q16)` | `si32_bool_t` | Chi-squared innovation gate: return SI32_TRUE if measurement is an outlier. |
| `si32_kf_smoother_step_q16_f(x_fwd_q16, p_fwd_q16, x_next_q16, p_next_q16, a_q16, gain_s_q16, result_q16)` | `si32_error_t` | Single step of the Rauch-Tung-Striebel (RTS) backward smoother in Q16. |
| `si32_kf_nis_accumulate_f(nis_sum, innovation_q16, innov_cov_q16)` | `si32_error_t` | Accumulate a Normalised Innovation Squared (NIS) term for filter consistency. |
| `si32_kf_steady_state_ok_q16_f(p_q16, p_prev_q16, tol_q16)` | `si32_bool_t` | Test whether the Riccati error covariance has converged to steady state. |
| `si32_kf_nll_q16_f(innovation_q16, innov_cov_q16, result_q16)` | `si32_error_t` | Compute a negative-log-likelihood proxy (innovation^2/covariance) for sensor selection. |

---

## LIN Bus PID Parity and Checksums -- `si32/si32_lin.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_lin_pid_pack_f(id, result)` | `si32_error_t` | Compute and pack the LIN Protected Identifier (PID) byte. |
| `si32_lin_pid_check_f(pid)` | `si32_bool_t` | Validate the parity of a received LIN PID byte. |
| `si32_lin_pid_to_id_f(pid)` | `si32_t` | Extract the 6-bit frame ID from a LIN PID byte. |
| `si32_lin_checksum_classic_step_f(acc, byte, result)` | `si32_error_t` | Accumulate one data byte into a classic LIN checksum. |
| `si32_lin_checksum_enhanced_step_f(acc, byte, result)` | `si32_error_t` | Accumulate one byte into an enhanced LIN checksum. |
| `si32_lin_checksum_finalize_f(acc, result)` | `si32_error_t` | Finalize a LIN checksum accumulator. |
| `si32_lin_break_valid_f(dominant_count, threshold)` | `si32_bool_t` | Test whether a received bit-sample sequence represents a valid LIN break field. |
| `si32_lin_sync_valid_f(byte)` | `si32_bool_t` | Test whether a received byte is the valid LIN sync byte (0x55). |
| `si32_lin_frame_length_f(pid, result)` | `si32_error_t` | Derive the implied data byte count (2, 4, or 8) from a LIN 2.x PID. |
| `si32_lin_checksum_verify_f(acc, received_checksum)` | `si32_bool_t` | Verify a received LIN checksum byte against a finalized accumulator. |
| `si32_lin_wakeup_valid_f(pulse_us)` | `si32_bool_t` | Validate a LIN wakeup pulse duration (250-5000 mus). |

---

## Linear Algebra -- `si32/si32_linalg.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_lin_vec2_add_f(left, right, result)` | `si32_error_t` | Add two 2D vectors. |
| `si32_lin_vec2_sub_f(left, right, result)` | `si32_error_t` | Subtract two 2D vectors. |
| `si32_lin_vec2_dot_f(left, right, result)` | `si32_error_t` | Dot product of two 2D vectors. |
| `si32_lin_vec2_norm_sq_f(value, result)` | `si32_error_t` | Squared norm of a 2D vector. |
| `si32_lin_vec3_add_f(left, right, result)` | `si32_error_t` | Add two 3D vectors. |
| `si32_lin_vec3_dot_f(left, right, result)` | `si32_error_t` | Dot product of two 3D vectors. |
| `si32_lin_vec3_cross_f(left, right, result)` | `si32_error_t` | Cross product of two 3D vectors. |
| `si32_lin_mat2_mul_f(left, right, result)` | `si32_error_t` | Multiply two 2*2 matrices. |
| `si32_lin_mat2_det_f(value, result)` | `si32_error_t` | Determinant of a 2*2 matrix. |
| `si32_lin_mat2_mul_vec_f(matrix, value, result)` | `si32_error_t` | Multiply a 2*2 matrix by a 2D vector. |
| `si32_lin_mat3_mul_vec_f(matrix, value, result)` | `si32_error_t` | Multiply a 3*3 matrix by a 3D vector. |
| `si32_lin_solve2x2_f(matrix, rhs, result_q16)` | `si32_error_t` | Solve a 2*2 linear system, returning Q16 result. |
| `si32_lin_affine2d_apply_q16_f(linear_q16, translation_q16, point_q16, result_q16)` | `si32_error_t` | Apply a 2D affine transform in Q16 form. |
| `si32_lin_vec2_scale_q16_f(value, scale_q16, result)` | `si32_error_t` | Scale a 2D vector by a Q16 scalar. |
| `si32_lin_vec3_scale_q16_f(value, scale_q16, result)` | `si32_error_t` | Scale a 3D vector by a Q16 scalar. |
| `si32_lin_vec3_norm_sq_f(value, result)` | `si32_error_t` | Compute squared Euclidean norm of a 3D vector. |
| `si32_lin_mat2_transpose_f(value, result)` | `si32_error_t` | Transpose a 2*2 matrix. |
| `si32_lin_mat3_mul_f(left, right, result)` | `si32_error_t` | Multiply two 3*3 matrices. |
| `si32_lin_mat3_det_f(value, result)` | `si32_error_t` | Compute determinant of a 3*3 matrix. |
| `si32_lin_mat3_transpose_f(value, result)` | `si32_error_t` | Transpose a 3*3 matrix. |
| `si32_lin_mat3_trace_f(value, result)` | `si32_error_t` | Compute trace of a 3*3 matrix. |
| `si32_lin_solve3x3_q16_f(matrix, rhs, result_q16)` | `si32_error_t` | Solve a 3*3 linear system with Q16 result. |
| `si32_lin_affine2d_compose_q16_f(left_linear, left_translation, right_linear, right_translation, out_linear, out_translation)` | `si32_error_t` | Compose two 2D affine transforms in Q16 form. |
| `si32_lin_mat2_inv_q16_f(m, result)` | `si32_error_t` | Compute the inverse of a 2*2 matrix in Q16. |
| `si32_lin_vec2_perp_f(v, result)` | `si32_error_t` | Compute the perpendicular (90deg CCW rotation) of a 2D vector: (-v.y, v.x). |
| `si32_lin_vec3_normalize_q16_f(v, result)` | `si32_error_t` | Normalize a 3D vector to unit length in Q16. |
| `si32_lin_vec2_lerp_q16_f(a, b, t_q16, result)` | `si32_error_t` | Linear interpolation of two 2D vectors in Q16 with clamped parameter. |

---

## Math -- `si32/si32_math.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_mth_sqrt_f(a, result)` | `si32_error_t` | Integer square root: `floor(sqrt(a))`. |
| `si32_mth_isqrt_rem_f(a, root, rem)` | `si32_error_t` | Integer square root with remainder: `root^2 + rem == a`. |
| `si32_mth_is_perfect_square_f(a)` | `si32_bool_t` | Check if `a` is a perfect square. |
| `si32_mth_cbrt_f(a, result)` | `si32_error_t` | Integer cube root: `floor(cbrt(a))`. |
| `si32_mth_is_perfect_cube_f(a)` | `si32_bool_t` | Check if `a` is a perfect cube. |
| `si32_mth_log2_f(a, result)` | `si32_error_t` | Integer log_2: `floor(log2(a))`. |
| `si32_mth_log10_f(a, result)` | `si32_error_t` | Integer log_1_0: `floor(log10(a))`. |
| `si32_mth_digits10_f(value, result)` | `si32_error_t` | Number of decimal digits needed to represent `value`. |
| `si32_mth_abs_diff_f(a, b, result)` | `si32_error_t` | `\|a - b\|` without overflow. |
| `si32_mth_midpoint_f(a, b, result)` | `si32_error_t` | Overflow-safe midpoint: `floor((a + b) / 2)`. |
| `si32_mth_avg_f(a, b, result)` | `si32_error_t` | Overflow-safe average: `floor((a + b) / 2)` rounded toward zero. |
| `si32_mth_median3_f(a, b, c)` | `si32_t` | Median of three values (branchless). |
| `si32_mth_digsum_f(n, result)` | `si32_error_t` | Sum of decimal digits of `\|n\|`. |
| `si32_mth_sum_of_squares_f(a, b, result)` | `si32_error_t` | `a*a + b*b` with overflow check. |
| `si32_mth_hypot_f(a, b, result)` | `si32_error_t` | Integer hypotenuse: `floor(sqrt(a*a + b*b))`. |
| `si32_mth_copysign_f(magnitude, sign_source)` | `si32_t` | `\|magnitude\|` with the sign of `sign_source`. |
| `si32_mth_log_f(a, base, result)` | `si32_error_t` | Integer log in arbitrary base: `floor(log_base(a))`. |
| `si32_mth_nth_root_f(a, n, result)` | `si32_error_t` | Integer n-th root (floor). |
| `si32_mth_triangular_f(n, result)` | `si32_error_t` | Triangular number: `T(n) = n*(n+1)/2`. |
| `si32_mth_lerp_f(a, b, t, t_max, result)` | `si32_error_t` | Integer linear interpolation: `a + (b - a) * t / t_max`. |
| `si32_mth_digital_root_f(n, result)` | `si32_error_t` | Digital root: iterative digit sum until a single digit (0-9). |
| `si32_mth_fixed_mul_q16_f(a, b)` | `si32_t` | Q15.16 fixed-point multiplication. |
| `si32_mth_fixed_mul_q31_f(a, b)` | `si32_t` | Q1.31 fixed-point multiplication. |
| `si32_mth_ilog2_ceil_f(a, result)` | `si32_error_t` | Ceiling log_2: `ceil(log2(a))`. |
| `si32_mth_sum_range_f(a, b, result)` | `si32_error_t` | Sum of integers from `a` to `b` inclusive (Gauss formula). |
| `si32_mth_is_perfect_power_f(a, result)` | `si32_error_t` | Check if `a = b^k` for some `k >= 2`. |
| `si32_mth_max3_f(a, b, c)` | `si32_t` | Maximum of three values. |
| `si32_mth_min3_f(a, b, c)` | `si32_t` | Minimum of three values. |
| `si32_mth_clamp_symmetric_f(value, limit, result)` | `si32_error_t` | Clamp to `[-limit, +limit]` symmetrically. |
| `si32_mth_sign_of_product_f(a, b)` | `si32_sign_t` | Sign of `a * b` without computing the product. |
| `si32_mth_manhattan2d_f(dx, dy, result)` | `si32_error_t` | Manhattan distance: `\|dx\| + \|dy\|`. |
| `si32_mth_chebyshev2d_f(dx, dy, result)` | `si32_error_t` | Chebyshev distance: `max(\|dx\|, \|dy\|)`. |
| `si32_mth_weighted_avg_f(a, wa, b, wb, result)` | `si32_error_t` | Weighted average: `(a*wa + b*wb) / (wa + wb)`. |
| `si32_mth_arithmetic_mean3_f(a, b, c, result)` | `si32_error_t` | Overflow-safe arithmetic mean of three values. |
| `si32_mth_geometric_mean_sq_f(a, b, result)` | `si32_error_t` | Square of the geometric mean: `a * b`. |
| `si32_mth_next_fibonacci_f(n, result)` | `si32_error_t` | Smallest Fibonacci number >= `n`. |
| `si32_mth_catalan_f(n, result)` | `si32_error_t` | n-th Catalan number. |
| `si32_mth_permutation_f(n, k, result)` | `si32_error_t` | Permutation `P(n, k) = n! / (n-k)!`. |
| `si32_mth_percent_f(value, percent, result)` | `si32_error_t` | `(value * percent) / 100`. |
| `si32_mth_permille_f(value, permille, result)` | `si32_error_t` | `(value * permille) / 1000`. |
| `si32_mth_proportion_f(a, b, c, d)` | `si32_bool_t` | Check if `a/b == c/d` via cross-multiply. |
| `si32_mth_cross2d_f(ax, ay, bx, by, result)` | `si32_error_t` | 2D cross product: `ax*by - ay*bx`. |
| `si32_mth_dot2d_f(ax, ay, bx, by, result)` | `si32_error_t` | 2D dot product: `ax*bx + ay*by`. |
| `si32_mth_orientation2d_f(px, py, qx, qy, rx, ry, result)` | `si32_error_t` | Orientation of triangle PQR: -1 (CW), 0 (collinear), +1 (CCW). |
| `si32_mth_hypot3_f(a, b, c, result)` | `si32_error_t` | 3D integer hypotenuse: `floor(sqrt(a^2 + b^2 + c^2))`. |
| `si32_mth_dot3d_f(ax, ay, az, bx, by, bz, result)` | `si32_error_t` | 3D dot product: `ax*bx + ay*by + az*bz` with overflow check. |
| `si32_mth_cross3d_x_f(ay, az, by, bz, result)` | `si32_error_t` | X component of 3D cross product: `ay*bz - az*by`. |
| `si32_mth_cross3d_y_f(az, ax, bz, bx, result)` | `si32_error_t` | Y component of 3D cross product: `az*bx - ax*bz`. |
| `si32_mth_cross3d_z_f(ax, ay, bx, by, result)` | `si32_error_t` | Z component of 3D cross product: `ax*by - ay*bx`. |
| `si32_mth_ilog10_ceil_f(a, result)` | `si32_error_t` | Ceiling log_1_0: `ceil(log10(a))`. |
| `si32_mth_harmonic_mean_f(a, b, result)` | `si32_error_t` | Integer harmonic mean: `2*a*b / (a + b)` via 64-bit intermediate. |
| `si32_mth_manhattan3d_f(dx, dy, dz, result)` | `si32_error_t` | 3D Manhattan distance: `\|dx\| + \|dy\| + \|dz\|`. |
| `si32_mth_chebyshev3d_f(dx, dy, dz, result)` | `si32_error_t` | 3D Chebyshev distance: `max(\|dx\|, \|dy\|, \|dz\|)`. |
| `si32_mth_same_sign_f(a, b)` | `si32_bool_t` | Check if two values have the same sign (zero matches both). |

---

## MISRA C:2012 Support Primitives -- `si32/si32_misra.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_msr_to_bool_f(value)` | `si32_bool_t` | Convert an integer predicate to a MISRA-compliant boolean (0 or 1). |
| `si32_msr_narrow_u8_f(value, result)` | `si32_error_t` | Safe narrowing conversion si32_t -> si32_u8_t with range check. |
| `si32_msr_narrow_u16_f(value, result)` | `si32_error_t` | Safe narrowing conversion si32_t -> si32_u16_t with range check. |
| `si32_msr_mul_add_f(a, b, c, result)` | `si32_error_t` | Decompose (a * b) + c via explicit 64-bit intermediate (MISRA Rule 12.1). |
| `si32_msr_index_ok_f(index, length)` | `si32_bool_t` | Validate an array index is in bounds before use (MISRA Rule 18.1). |
| `si32_msr_ptr_ok_f(ptr)` | `si32_bool_t` | Verify a pointer is non-NULL before dereferencing (MISRA Rule 22.1). |
| `si32_msr_default_branch_f()` | `si32_error_t` | Named default-branch annotation for switch statements (MISRA Rule 16.4). |
| `si32_msr_same_width_f(a, b)` | `si32_bool_t` | Check that two values share the same essential-type bit width (MISRA Rule 10.7). |

---

## Machine Learning -- `si32/si32_ml.h`

All Q16 values use Q15.16 fixed-point format (65536 = 1.0).

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_ml_relu_f(x)` | `si32_t` | ReLU activation: `max(0, x)`. |
| `si32_ml_leaky_relu_q16_f(x, alpha_q16)` | `si32_t` | Leaky ReLU in Q16. |
| `si32_ml_clipped_relu_f(x, cap)` | `si32_t` | Clipped ReLU: `clamp(x, 0, clip)`. |
| `si32_ml_hard_sigmoid_q16_f(x_q16)` | `si32_t` | Hard sigmoid approximation in Q16. |
| `si32_ml_hard_tanh_q16_f(x_q16)` | `si32_t` | Hard tanh approximation in Q16. |
| `si32_ml_sigmoid_approx_q16_f(x_q16)` | `si32_t` | Sigmoid approximation in Q16. |
| `si32_ml_tanh_approx_q16_f(x_q16)` | `si32_t` | Tanh approximation in Q16. |
| `si32_ml_softplus_approx_q16_f(x_q16)` | `si32_t` | Softplus approximation in Q16. |
| `si32_ml_elu_approx_q16_f(x_q16, alpha_q16)` | `si32_t` | ELU approximation in Q16. |
| `si32_ml_swish_approx_q16_f(x_q16)` | `si32_t` | Swish approximation in Q16. |
| `si32_ml_quantize_f(value, scale_q16, zero_point, result)` | `si32_error_t` | Uniform quantize: `round(value / scale) + zero_point`. |
| `si32_ml_dequantize_f(q, scale_q16, zero_point, result)` | `si32_error_t` | Dequantize: `(q - zero_point) * scale`. |
| `si32_ml_requantize_f(q, in_scale_q16, in_zp, out_scale_q16, out_zp, result)` | `si32_error_t` | Requantize between two (scale, zero_point) pairs in a single step. |
| `si32_ml_int8_mac_f(acc, a, b, result)` | `si32_error_t` | INT8 saturating multiply-accumulate: `acc + a * b`. |
| `si32_ml_int8_dot4_f(a_packed, b_packed)` | `si32_t` | INT8 4-element dot product from two packed 32-bit words. |
| `si32_ml_argmax2_f(a, b)` | `si32_t` | Argmax of two values: 0 if `a >= b`, else 1. |
| `si32_ml_pool_max_step_f(current_max, value)` | `si32_t` | Running maximum update (global max pooling step). |
| `si32_ml_pool_avg_step_f(acc, value, count, result)` | `si32_error_t` | Running average update (global average pooling step). |
| `si32_ml_l1_step_f(acc, x, result)` | `si32_error_t` | L1 norm accumulation: `acc + \|x\|`. |
| `si32_ml_l2_sq_step_f(acc, x, result)` | `si32_error_t` | L2 norm squared accumulation: `acc + x^2`. |
| `si32_ml_cosine_dot_step_q16_f(acc, a, b, result)` | `si32_error_t` | Cosine similarity dot-product accumulation step in Q16. |
| `si32_ml_batchnorm_q16_f(x, mean, inv_std_q16, gamma_q16, beta_q16, result)` | `si32_error_t` | Batch normalization step in Q16. |
| `si32_ml_layernorm_var_step_f(acc, x, mean, result)` | `si32_error_t` | Layer norm variance accumulation: `acc + (x - mean)^2`. |
| `si32_ml_logsumexp_step_f(current_max, new_val)` | `si32_t` | Log-sum-exp max-tracking step (numerically stable softmax). |
| `si32_ml_manhattan_step_f(acc, a, b, result)` | `si32_error_t` | Manhattan distance accumulation: `acc + \|a - b\|`. |
| `si32_ml_hamming_embed_step_f(acc, a, b)` | `si32_t` | Hamming distance step for binary embeddings: `acc += popcount(a ^ b)`. |
| `si32_ml_attention_dot_step_f(acc, q, k, inv_sqrt_d_q16, result)` | `si32_error_t` | Scaled dot-product attention accumulation step in Q16. |
| `si32_ml_pos_encoding_q16_f(pos, dim, d_model, result)` | `si32_error_t` | Sinusoidal positional encoding value in Q16. |
| `si32_ml_gelu_approx_q16_f(x_q16)` | `si32_t` | GELU activation approximation in Q16. |
| `si32_ml_mish_approx_q16_f(x_q16)` | `si32_t` | Mish activation approximation in Q16: `x * tanh(softplus(x))`. |
| `si32_ml_selu_approx_q16_f(x_q16)` | `si32_t` | SELU activation in Q16 (self-normalizing networks). |
| `si32_ml_prelu_q16_f(x_q16, slope_q16)` | `si32_t` | PReLU with per-channel learnable slope in Q16. |
| `si32_ml_huber_loss_step_f(acc, pred, target, delta, result)` | `si32_error_t` | Huber loss accumulation step (robust regression). |
| `si32_ml_mse_loss_step_f(acc, pred, target, result)` | `si32_error_t` | Mean squared error loss accumulation step. |
| `si32_ml_mae_loss_step_f(acc, pred, target, result)` | `si32_error_t` | Mean absolute error loss accumulation step. |
| `si32_ml_topk_insert_f(arr, k, value)` | `si32_error_t` | Insert into a sorted top-k buffer (for beam search / top-k selection). |
| `si32_ml_minmax_normalize_q16_f(value, min, max, result)` | `si32_error_t` | Min-max normalization to Q16 range `[0, 65536]`. |
| `si32_ml_argmax3_f(a, b, c)` | `si32_t` | Argmax of three values: 0, 1, or 2. |
| `si32_ml_argmax4_f(a, b, c, d)` | `si32_t` | Argmax of four values: 0, 1, 2, or 3. |
| `si32_ml_gradient_clip_f(grad, max_norm, result)` | `si32_error_t` | Clip gradient to `[-max_norm, max_norm]`. |
| `si32_ml_requantize_mul_shift_f(value, multiplier_q31, shift, zero_point, result)` | `si32_error_t` | Requantize with integer multiply-shift and zero-point addition. |
| `si32_ml_binary_xnor_popcount_f(a, b)` | `si32_t` | Compute popcount of XNOR(a, b) for binary neural-network kernels. |
| `si32_ml_softmax_den_step_f(acc_q16, value_q16, max_q16, result_q16)` | `si32_error_t` | Accumulate softmax denominator term in Q16. |
| `si32_ml_softmax_prob_q16_f(value_q16, max_q16, denom_q16, result_q16)` | `si32_error_t` | Compute one softmax probability in Q16. |
| `si32_ml_layernorm_mean_step_f(acc, x, result)` | `si32_error_t` | Accumulate mean numerator for layer normalization. |
| `si32_ml_conv1d_mac_step_f(acc, input, weight, bias, result)` | `si32_error_t` | Convolution MAC step with explicit bias add. |
| `si32_ml_depthwise_dot_step_f(acc, input, weight, result)` | `si32_error_t` | Depthwise dot-product accumulation step. |
| `si32_ml_attention_mask_apply_f(score_q16, mask, negative_inf_q16)` | `si32_t` | Apply an attention mask to a score. |
| `si32_ml_quant_bounds_from_minmax_f(min, max, bit_count, scale_q16, zero_point)` | `si32_error_t` | Derive quantization scale and zero-point from min/max bounds. |
| `si32_ml_topk_threshold_f(kth_value, candidate)` | `si32_bool_t` | Test whether a candidate reaches or exceeds the current top-k threshold. |

---

## Multiprecision -- `si32/si32_multiprecision.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_mp_is_zero_f(limbs, count)` | `si32_bool_t` | Check whether all limbs are zero. |
| `si32_mp_cmp_f(left, left_count, right, right_count, result)` | `si32_error_t` | Compare two multiword integers. |
| `si32_mp_effective_len_f(limbs, count, result)` | `si32_error_t` | Determine the effective non-zero limb length. |
| `si32_mp_add_f(left, left_count, right, right_count, result, result_count, carry_out)` | `si32_error_t` | Add two multiword integers. |
| `si32_mp_sub_f(left, left_count, right, right_count, result, result_count, borrow_out)` | `si32_error_t` | Subtract two multiword integers. |
| `si32_mp_mul_schoolbook_f(left, left_count, right, right_count, result, result_count)` | `si32_error_t` | Schoolbook multiplication over limb arrays. |
| `si32_mp_divrem_word_f(numerator, numerator_count, divisor, quotient, quotient_count, remainder)` | `si32_error_t` | Divide a multiword numerator by one word. |
| `si32_mp_mod_word_f(numerator, numerator_count, divisor, remainder)` | `si32_error_t` | Compute remainder of a multiword numerator by one word. |
| `si32_mp_from_be_bytes_f(bytes, byte_count, limbs, limb_count)` | `si32_error_t` | Import a big-endian byte string into limbs. |
| `si32_mp_to_le_bytes_f(limbs, limb_count, bytes, byte_count)` | `si32_error_t` | Export limbs to little-endian bytes. |
| `si32_mp_ct_eq_f(left, right, count)` | `si32_bool_t` | Constant-time equality of limb arrays. |
| `si32_mp_ct_swap_f(left, right, count, swap)` | `si32_error_t` | Constant-time conditional swap of limb arrays. |
| `si32_mp_ct_select_f(left, right, count, take_left, result)` | `si32_error_t` | Constant-time selection between two limb arrays. |
| `si32_mp_zero_f(limbs, count)` | `si32_error_t` | Zero a limb array. |
| `si32_mp_copy_f(src, dst, count)` | `si32_error_t` | Copy one limb array to another. |
| `si32_mp_shift_left_bits_f(limbs, count, shift, result, carry_out)` | `si32_error_t` | Shift a multiprecision integer left by a bit count. |
| `si32_mp_shift_right_bits_f(limbs, count, shift, result)` | `si32_error_t` | Shift a multiprecision integer right by a bit count. |
| `si32_mp_square_schoolbook_f(limbs, count, result, result_count)` | `si32_error_t` | Square a multiprecision integer using schoolbook multiplication. |
| `si32_mp_add_mod_f(left, right, modulus, count, result)` | `si32_error_t` | Add two limb arrays modulo a common modulus. |
| `si32_mp_sub_mod_f(left, right, modulus, count, result)` | `si32_error_t` | Subtract two limb arrays modulo a common modulus. |
| `si32_mp_montgomery_reduce_f(temp, modulus, count, result)` | `si32_error_t` | Montgomery-reduce a temporary multiprecision value. |
| `si32_mp_barrett_reduce_f(temp, modulus, reciprocal, count, result)` | `si32_error_t` | Barrett-reduce a temporary multiprecision value. |
| `si32_mp_to_be_bytes_f(limbs, limb_count, bytes, byte_count)` | `si32_error_t` | Export a limb array to big-endian byte order. |
| `si32_mp_from_le_bytes_f(bytes, byte_count, limbs, limb_count)` | `si32_error_t` | Import little-endian bytes into a limb array. |
| `si32_mp_normalize_f(limbs, count, result_count)` | `si32_error_t` | Compute normalized effective length of a limb array. |
| `si32_mp_ct_is_zero_f(limbs, count)` | `si32_bool_t` | Constant-time test for zero limb array. |
| `si32_mp_gcd_f(a, b, count, result)` | `si32_error_t` | Greatest common divisor of two multi-limb integers (binary GCD). |
| `si32_mp_bit_len_f(limbs, count, result)` | `si32_error_t` | Compute the bit length (floor(log_2(x)) + 1) of a multi-limb integer. |
| `si32_mp_test_bit_f(limbs, count, bit_index)` | `si32_bool_t` | Test whether a specific bit is set in a multi-limb integer. |
| `si32_mp_powmod_word_f(base, exp, m, result)` | `si32_error_t` | Modular exponentiation for word-sized operands (base^exp mod m). |

---

## Dead Reckoning and Navigation -- `si32/si32_nav.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_nav_sin_q16_f(angle_deg100, result)` | `si32_error_t` | Compute an approximate integer sine in Q16 for an angle in 0.01deg. |
| `si32_nav_cos_q16_f(angle_deg100, result)` | `si32_error_t` | Compute an approximate integer cosine in Q16 for an angle in 0.01deg. |
| `si32_nav_bearing_approx_f(dlat, dlon, result)` | `si32_error_t` | Compute an approximate bearing from a North/East displacement. |
| `si32_nav_dead_reckon_step_f(x, y, speed, heading_deg100, dt, next_x, next_y)` | `si32_error_t` | Perform one dead-reckoning position update in 2D. |
| `si32_nav_flat_earth_dist_f(dlat_mas, dlon_mas, cos_lat_q16, result_mm)` | `si32_error_t` | Compute a flat-earth distance from lat/lon deltas in milliarcseconds. |
| `si32_nav_ned_to_body_2d_f(north, east, yaw_deg100, body_x, body_y)` | `si32_error_t` | Rotate a 2D NED vector into the body frame using a yaw angle. |
| `si32_nav_position_error_f(est_x, est_y, ref_x, ref_y, result)` | `si32_error_t` | Compute the Euclidean 2D position error between an estimate and a reference. |
| `si32_nav_course_deviation_f(actual_deg100, desired_deg100, result)` | `si32_error_t` | Compute signed course deviation between an actual and desired heading. |
| `si32_nav_cross_track_error_f(ax, ay, bx, by, px, py, result)` | `si32_error_t` | Compute the perpendicular cross-track error from a point to a line. |
| `si32_nav_geofence_circle_f(px, py, cx, cy, radius)` | `si32_bool_t` | Test whether a position is within a circular geofence. |
| `si32_nav_geofence_rect_f(px, py, x_min, x_max, y_min, y_max)` | `si32_bool_t` | Test whether a position is within an axis-aligned rectangular geofence. |
| `si32_nav_wp_reached_f(px, py, wx, wy, proximity_radius)` | `si32_bool_t` | Test whether a waypoint has been reached (within proximity radius). |
| `si32_nav_heading_rate_f(prev_deg100, curr_deg100, dt_ticks, result)` | `si32_error_t` | Compute instantaneous turn rate from two successive heading readings. |
| `si32_nav_trip_distance_step_f(trip_mm, speed_mmps, dt_ms, result)` | `si32_error_t` | Accumulate a trip-distance odometer from speed and time step. |
| `si32_nav_doppler_speed_f(x0, y0, x1, y1, dt_ms, result)` | `si32_error_t` | Estimate ground speed from two successive positions and a time step. |

---

## Networking -- `si32/si32_network.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_net_ipv4_pack_f(a, b, c, d)` | `si32_t` | Pack four octets into an IPv4 address word. |
| `si32_net_ipv4_octet_f(addr, index, result)` | `si32_error_t` | Extract one octet (0-3) from an IPv4 address. |
| `si32_net_ipv4_prefix_to_mask_f(prefix_len, mask)` | `si32_error_t` | Convert prefix length (0-32) to subnet mask. |
| `si32_net_ipv4_mask_to_prefix_f(mask, prefix_len)` | `si32_error_t` | Convert subnet mask to prefix length. |
| `si32_net_ipv4_network_f(addr, mask)` | `si32_t` | Network address: `addr & mask`. |
| `si32_net_ipv4_broadcast_f(addr, mask)` | `si32_t` | Broadcast address: `addr \| ~mask`. |
| `si32_net_ipv4_in_subnet_f(addr, network, prefix)` | `si32_bool_t` | Test if IPv4 address is in a subnet. |
| `si32_net_ipv4_is_unicast_f(addr)` | `si32_bool_t` | Test if IPv4 address is a valid unicast address. |
| `si32_net_ipv4_is_private_f(addr)` | `si32_bool_t` | Test if IPv4 address is in an RFC 1918 private range. |
| `si32_net_ipv4_ttl_decrement_f(ttl, result)` | `si32_error_t` | Decrement IPv4 TTL with underflow detection. |
| `si32_net_ones_complement_add_f(acc, word)` | `si32_t` | One's complement addition step (Internet checksum). |
| `si32_net_ones_complement_fold_f(acc)` | `si32_t` | Fold a 32-bit accumulator to 16 bits (one's complement). |
| `si32_net_inet_checksum_final_f(acc)` | `si32_t` | Finalize Internet checksum: `~fold(acc) & 0xFFFF`. |
| `si32_net_crc32c_step_f(crc, byte)` | `si32_t` | CRC-32C (Castagnoli) single-byte update step. |
| `si32_net_tcp_seq_cmp_f(a, b)` | `si32_comparison_t` | TCP sequence number three-way comparison (32-bit wraparound). |
| `si32_net_tcp_in_window_f(seq, start, window)` | `si32_bool_t` | Test if a TCP sequence number falls within a receive window. |
| `si32_net_port_valid_f(port)` | `si32_bool_t` | Validate a port number (1-65535). |
| `si32_net_port_class_f(port)` | `si32_t` | Classify a port: 0=well-known, 1=registered, 2=dynamic, -1=invalid. |
| `si32_net_vlan_vid_f(tag, result)` | `si32_error_t` | Extract the 12-bit VLAN ID (VID) from an 802.1Q tag. |
| `si32_net_vlan_pcp_f(tag)` | `si32_t` | Extract the 3-bit Priority Code Point (PCP) from an 802.1Q tag. |
| `si32_net_vlan_tag_pack_f(vid, pcp, result)` | `si32_error_t` | Pack an 802.1Q VLAN tag from VID and PCP. |
| `si32_net_toeplitz_step_f(hash, key_word, input_bit)` | `si32_t` | Toeplitz hash step for RSS/ECMP flow hashing. |
| `si32_net_joaat_step_f(hash, byte)` | `si32_t` | Jenkins one-at-a-time hash step. |
| `si32_net_bloom_index_f(hash, filter_bits, result)` | `si32_error_t` | Bloom filter: compute bit index for a given hash. |
| `si32_net_leaky_bucket_consume_f(tokens, max_tokens, refill, cost)` | `si32_error_t` | Leaky bucket rate limiter: refill then consume tokens. |
| `si32_net_token_bucket_refill_f(tokens, max, add)` | `si32_t` | Token bucket refill: `min(tokens + add, max)`. |
| `si32_net_ipv4_is_multicast_f(addr)` | `si32_bool_t` | Test if address is multicast (224.0.0.0/4). |
| `si32_net_ipv4_is_loopback_f(addr)` | `si32_bool_t` | Test if address is loopback (127.0.0.0/8). |
| `si32_net_ipv4_is_link_local_f(addr)` | `si32_bool_t` | Test if address is link-local (169.254.0.0/16). |
| `si32_net_ipv4_host_count_f(prefix, result)` | `si32_error_t` | Number of usable host addresses in a subnet: `2^(32-prefix) - 2`. |
| `si32_net_dscp_class_f(tos_byte)` | `si32_t` | Extract DSCP value from a TOS/traffic class byte. |
| `si32_net_ecn_field_f(tos_byte)` | `si32_t` | Extract ECN field (2 bits) from a TOS/traffic class byte. |
| `si32_net_rtt_ewma_step_f(srtt, rtt_sample, alpha_shift)` | `si32_t` | Smoothed RTT update: `srtt + (rtt - srtt) >> alpha_shift` (RFC 6298); alpha_shift < 0 defaults to 3, alpha_shift > 30 clamped to 30. |
| `si32_net_tcp_window_scale_f(window, shift)` | `si32_t` | Apply TCP window scale: `window << shift`. |
| `si32_net_ipv4_is_reserved_f(addr)` | `si32_bool_t` | Test if address is in any reserved/special-use range (RFC 5735). |
| `si32_net_ipv4_class_f(addr)` | `si32_t` | Classify an IPv4 address by legacy classful network rules. |
| `si32_net_ipv4_fragment_offset_f(flags_fragment, result)` | `si32_error_t` | Extract IPv4 fragment offset from the flags/fragment field. |
| `si32_net_ipv4_more_fragments_f(flags_fragment)` | `si32_bool_t` | Test whether IPv4 More Fragments (MF) flag is set. |
| `si32_net_udp_length_ok_f(total_length, payload_length)` | `si32_bool_t` | Validate UDP length field against payload length. |
| `si32_net_tcp_ack_in_window_f(ack, snd_una, snd_nxt)` | `si32_bool_t` | Test whether an ACK lies in the TCP sender window [snd_una, snd_nxt]. |
| `si32_net_rto_step_f(srtt, rttvar, sample, result)` | `si32_error_t` | Compute retransmission timeout (RTO) from RTT estimators and a sample. |
| `si32_net_rfc1982_serial_cmp_f(a, b, serial_bits, result)` | `si32_error_t` | Compare modular serial numbers using RFC 1982 arithmetic. |
| `si32_net_flow_hash_5tuple_step_f(hash, word)` | `si32_t` | Update a simple 5-tuple flow hash by mixing in another word. |

---

## Number Theory -- `si32/si32_number_theory.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_nth_gcd_f(a, b, result)` | `si32_error_t` | Greatest common divisor via Euclidean algorithm. |
| `si32_nth_gcd_ext_f(a, b, g, x, y)` | `si32_error_t` | Extended GCD: also finds Bezout coefficients `x`, `y`. |
| `si32_nth_lcm_f(a, b, result)` | `si32_error_t` | Least common multiple. |
| `si32_nth_modinv_f(a, m, result)` | `si32_error_t` | Modular multiplicative inverse: find `x` such that `a*x == 1 (mod m)`. |
| `si32_nth_powmod_f(base, exp, mod, result)` | `si32_error_t` | Modular exponentiation: `base^exp mod m`. |
| `si32_nth_mulmod_f(a, b, mod, result)` | `si32_error_t` | Modular multiplication: `(a * b) mod m`. |
| `si32_nth_factorial_f(n, result)` | `si32_error_t` | `n!` (factorial). |
| `si32_nth_fibonacci_f(n, result)` | `si32_error_t` | n-th Fibonacci number `F(n)`. |
| `si32_nth_is_prime_f(n, result)` | `si32_error_t` | Primality test. |
| `si32_nth_next_prime_f(n, result)` | `si32_error_t` | Smallest prime strictly greater than `n`. |
| `si32_nth_prev_prime_f(n, result)` | `si32_error_t` | Largest prime strictly less than `n`. |
| `si32_nth_binomial_f(n, k, result)` | `si32_error_t` | Binomial coefficient `C(n, k)`. |
| `si32_nth_is_coprime_f(a, b)` | `si32_bool_t` | Check if `gcd(a, b) == 1`. |
| `si32_nth_euler_totient_f(n, result)` | `si32_error_t` | Euler's totient phi(n). |
| `si32_nth_addmod_f(a, b, mod, result)` | `si32_error_t` | Modular addition: `(a + b) mod m`. |
| `si32_nth_submod_f(a, b, mod, result)` | `si32_error_t` | Modular subtraction: `(a - b) mod m`. |
| `si32_nth_prime_count_approx_f(n, result)` | `si32_error_t` | Approximate prime-counting: `pi(n) ~= n/ln(n)`. |
| `si32_nth_count_factors_f(n, result)` | `si32_error_t` | Count the number of positive divisors of `\|n\|`. |
| `si32_nth_gf256_mul_f(a, b, result)` | `si32_error_t` | GF(2^8) multiplication using the AES irreducible polynomial. |
| `si32_nth_jacobi_symbol_f(a, n, result)` | `si32_error_t` | Jacobi symbol `(a/n)`. |
| `si32_nth_isqrt_exact_f(a, result)` | `si32_error_t` | Integer square root; errors if `a` is not a perfect square. |
| `si32_nth_mobius_f(n, result)` | `si32_error_t` | Mobius function mu(n). |
| `si32_nth_sum_of_divisors_f(n, result)` | `si32_error_t` | Sum of positive divisors sigma(n). |
| `si32_nth_is_squarefree_f(n)` | `si32_bool_t` | Check if `n` has no repeated prime factors. |
| `si32_nth_modpow_ct_f(base, exp, mod, result)` | `si32_error_t` | Constant-time modular exponentiation. |
| `si32_nth_chinese_remainder_f(a1, m1, a2, m2, result, mod)` | `si32_error_t` | Chinese Remainder Theorem for two congruences. |
| `si32_nth_discrete_log_f(base, target, mod, result)` | `si32_error_t` | Discrete logarithm via baby-step giant-step. |
| `si32_nth_legendre_symbol_f(a, p, result)` | `si32_error_t` | Legendre symbol `(a/p)` for odd prime `p`. |
| `si32_nth_tonelli_shanks_f(n, p, result)` | `si32_error_t` | Modular square root via Tonelli-Shanks. |
| `si32_nth_lucas_f(n, result)` | `si32_error_t` | n-th Lucas number `L(n)`. |
| `si32_nth_stirling2_f(n, k, result)` | `si32_error_t` | Stirling number of the second kind `S(n, k)`. |
| `si32_nth_integer_partition_count_f(n, result)` | `si32_error_t` | Number of integer partitions of `n`. |
| `si32_nth_falling_factorial_f(n, k, result)` | `si32_error_t` | Falling factorial: `n * (n-1) * ... * (n-k+1)`. |
| `si32_nth_rising_factorial_f(n, k, result)` | `si32_error_t` | Rising factorial: `n * (n+1) * ... * (n+k-1)`. |
| `si32_nth_derangement_f(n, result)` | `si32_error_t` | Number of derangements `D(n)`. |
| `si32_nth_bell_number_f(n, result)` | `si32_error_t` | Bell number `B(n)`. |
| `si32_nth_pentagonal_f(n, result)` | `si32_error_t` | n-th pentagonal number: `n*(3n-1)/2`. |
| `si32_nth_tetrahedral_f(n, result)` | `si32_error_t` | n-th tetrahedral number: `n*(n+1)*(n+2)/6`. |
| `si32_nth_fibonacci_mod_f(n, m, result)` | `si32_error_t` | Fibonacci number `F(n) mod m` without overflow. |
| `si32_nth_gcd3_f(a, b, c)` | `si32_t` | GCD of three values. |
| `si32_nth_lcm3_f(a, b, c, result)` | `si32_error_t` | LCM of three values. |
| `si32_nth_is_perfect_number_f(n)` | `si32_bool_t` | Check if `sigma(n) == 2n`. |
| `si32_nth_is_abundant_f(n)` | `si32_bool_t` | Check if `sigma(n) > 2n`. |
| `si32_nth_is_deficient_f(n)` | `si32_bool_t` | Check if `sigma(n) < 2n`. |
| `si32_nth_tribonacci_f(n, result)` | `si32_error_t` | n-th Tribonacci number. |
| `si32_nth_omega_f(n, result)` | `si32_error_t` | Number of distinct prime factors omega(n). |
| `si32_nth_negmod_f(a, m, result)` | `si32_error_t` | Modular negation: `(-a) mod m` (always non-negative). |
| `si32_nth_crt3_f(a1, m1, a2, m2, a3, m3, result, mod)` | `si32_error_t` | Chinese Remainder Theorem for three congruences. |
| `si32_nth_smallest_factor_f(n, result)` | `si32_error_t` | Smallest prime factor of `\|n\|`. |
| `si32_nth_order_mod_f(a, m, result)` | `si32_error_t` | Multiplicative order of `a` modulo `m`. |

---

## Numerical Methods -- `si32/si32_numerics.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_num_poly_eval_f(coefficients, count, x, result)` | `si32_error_t` | Evaluate an integer polynomial with Horner's rule. |
| `si32_num_poly_eval_q16_f(coefficients_q16, count, x_q16, result_q16)` | `si32_error_t` | Evaluate a Q16 polynomial. |
| `si32_num_piecewise_linear_f(xs, ys, count, x, result)` | `si32_error_t` | Piecewise linear interpolation over tabulated points. |
| `si32_num_lookup_interp_q16_f(table, count, x_q16, result)` | `si32_error_t` | Lookup-table interpolation in Q16. |
| `si32_num_bisect_step_f(lower, upper, midpoint)` | `si32_error_t` | One bisection-method interval split step. |
| `si32_num_newton_step_q16_f(x_q16, fx_q16, dfx_q16, result_q16)` | `si32_error_t` | One Newton iteration in Q16. |
| `si32_num_secant_step_q16_f(x0_q16, f0_q16, x1_q16, f1_q16, result_q16)` | `si32_error_t` | One secant-method iteration in Q16. |
| `si32_num_finite_diff_forward_q16_f(f_x_q16, f_xh_q16, h_q16, result_q16)` | `si32_error_t` | Forward finite-difference derivative approximation. |
| `si32_num_abs_error_f(expected, observed, result)` | `si32_error_t` | Absolute error between expected and observed values. |
| `si32_num_rel_error_q16_f(expected, observed, result_q16)` | `si32_error_t` | Relative error in Q16 form. |
| `si32_num_poly_derivative_eval_f(coefficients, count, x, result)` | `si32_error_t` | Evaluate the derivative of a polynomial at a point. |
| `si32_num_newton_clamped_step_q16_f(x_q16, fx_q16, dfx_q16, lo_q16, hi_q16, result_q16)` | `si32_error_t` | Perform one clamped Newton step in Q16. |
| `si32_num_trapezoid_step_q16_f(prev_q16, curr_q16, h_q16, result_q16)` | `si32_error_t` | Compute one trapezoidal-rule integration increment in Q16. |
| `si32_num_simpson_step_q16_f(f0_q16, f1_q16, f2_q16, h_q16, result_q16)` | `si32_error_t` | Compute one Simpson-rule integration increment in Q16. |
| `si32_num_chebyshev_eval_q16_f(coeffs_q16, count, x_q16, result_q16)` | `si32_error_t` | Evaluate a Chebyshev-series expansion in Q16. |
| `si32_num_root_sign_change_f(f_lo, f_hi)` | `si32_bool_t` | Test whether function values on an interval have opposite signs. |

---

## Physics & Simulation -- `si32/si32_physics.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_phy_displacement_q16_f(v0, a, t, result)` | `si32_error_t` | Displacement: `s = v0*t + 0.5*a*t^2` in Q16. |
| `si32_phy_velocity_q16_f(v0, a, t, result)` | `si32_error_t` | Velocity: `v = v0 + a*t` in Q16. |
| `si32_phy_projectile_height_f(v0y, g, t, result)` | `si32_error_t` | Projectile height at time `t`. |
| `si32_phy_projectile_peak_time_f(v0y, g, result)` | `si32_error_t` | Time to reach peak height of a projectile. |
| `si32_phy_verlet_step_q16_f(x_curr, x_prev, a, dt_sq_q16, x_next)` | `si32_error_t` | Verlet integration step in Q16. |
| `si32_phy_euler_step_q16_f(x, v, dt_q16, result)` | `si32_error_t` | Euler integration step in Q16. |
| `si32_phy_momentum_q16_f(m, v, result)` | `si32_error_t` | Momentum: `p = m * v` in Q16. |
| `si32_phy_kinetic_energy_q16_f(m, v, result)` | `si32_error_t` | Kinetic energy: `KE = m*v^2 / 2` in Q16. |
| `si32_phy_spring_force_f(k, x, result)` | `si32_error_t` | Spring (Hooke's law) restoring force: `F = -k * x`. |
| `si32_phy_elastic_collision_1d_f(m1, v1, m2, v2, v1_out, v2_out)` | `si32_error_t` | 1D elastic collision: post-collision velocities. |
| `si32_phy_center_of_mass_1d_f(m1, x1, m2, x2, result)` | `si32_error_t` | 1D center of mass. |
| `si32_phy_impulse_q16_f(f, dt_q16, result)` | `si32_error_t` | Impulse: `J = F * dt` in Q16. |
| `si32_phy_newton_cooling_step_q16_f(t, t_amb, alpha_q16)` | `si32_t` | Newton's law of cooling step in Q16. |
| `si32_phy_ohms_law_f(i_ma, r_ohm, v_mv)` | `si32_error_t` | Ohm's law: `V_mV = I_mA * R_ohm / 1000`. |
| `si32_phy_electric_power_f(v_mv, i_ma, p_uw)` | `si32_error_t` | Electrical power: `P_uW = V_mV * I_mA`. |
| `si32_phy_aabb_overlap_f(ax, ay, aw, ah, bx, by, bw, bh)` | `si32_bool_t` | 2D axis-aligned bounding box overlap test. |
| `si32_phy_circle_overlap_f(x1, y1, r1, x2, y2, r2)` | `si32_bool_t` | 2D circle-circle overlap test. |
| `si32_phy_point_in_aabb_f(px, py, ax, ay, aw, ah)` | `si32_bool_t` | Point-in-AABB test. |
| `si32_phy_angle_approx_q16_f(dx, dy, result)` | `si32_error_t` | Approximate angle of a 2D vector in Q16 (2^16 = 360deg). |
| `si32_phy_gravity_scaled_f(m1, m2, dist_sq, result)` | `si32_error_t` | Scaled gravitational force: `F ~ m1*m2 / dist_sq`. |
| `si32_phy_state_encode_f(flags, state_id, max_states)` | `si32_t` | Encode a state ID and flags into a single packed word. |
| `si32_phy_state_decode_f(word, max_states, flags, state_id)` | `si32_error_t` | Decode a packed state word into flags and state ID. |
| `si32_phy_friction_force_f(normal, mu_q16, result)` | `si32_error_t` | Friction force: `F = -mu * N` in Q16. |
| `si32_phy_damped_spring_force_f(k, x, c, v, result)` | `si32_error_t` | Damped spring: `F = -k*x - c*v`. |
| `si32_phy_centripetal_accel_f(v, r, result)` | `si32_error_t` | Centripetal acceleration: `a = v^2 / r`. |
| `si32_phy_point_in_circle_f(px, py, cx, cy, r)` | `si32_bool_t` | Point-in-circle test: `(px-cx)^2 + (py-cy)^2 <= r^2`. |
| `si32_phy_line_segment_side_f(ax, ay, bx, by, px, py)` | `si32_t` | Which side of line AB is point P: -1, 0, or +1. |
| `si32_phy_symplectic_euler_step_q16_f(x, v, a, dt_q16, x_out, v_out)` | `si32_error_t` | Symplectic Euler step (energy-conserving). |
| `si32_phy_distance_point_line_sq_f(ax, ay, bx, by, px, py, result)` | `si32_error_t` | Squared distance from point P to line segment AB. |
| `si32_phy_gravitational_pe_f(m, g, h, result)` | `si32_error_t` | Gravitational potential energy: `PE = m * g * h`. |
| `si32_phy_drag_force_scaled_f(speed_q16, coeff_q16, result)` | `si32_error_t` | Compute scaled aerodynamic drag force proportional to speed^2. |
| `si32_phy_braking_distance_f(v0, decel, result)` | `si32_error_t` | Compute stopping distance under constant deceleration. |
| `si32_phy_time_to_stop_f(v0, decel, result)` | `si32_error_t` | Compute time required to stop under constant deceleration. |
| `si32_phy_headway_time_q16_f(distance, speed, result_q16)` | `si32_error_t` | Compute headway time as distance / speed in Q16. |
| `si32_phy_wheel_slip_ratio_q16_f(vehicle_speed, wheel_speed, result_q16)` | `si32_error_t` | Compute wheel-slip ratio in Q16. |
| `si32_phy_thermal_rc_step_q16_f(temp_q16, ambient_q16, power_q16, rth_q16, cth_q16, dt_q16, result_q16)` | `si32_error_t` | Thermal RC network update step in Q16. |
| `si32_phy_pressure_force_f(area, pressure, result)` | `si32_error_t` | Compute force from pressure and area. |
| `si32_phy_torque_from_force_f(force, arm, result)` | `si32_error_t` | Compute torque from force and moment arm. |
| `si32_phy_power_from_torque_speed_f(torque, omega_q16, result)` | `si32_error_t` | Compute power from torque and angular speed. |
| `si32_phy_brake_margin_ok_f(stopping_distance, available_distance)` | `si32_bool_t` | Test whether available braking distance exceeds required stopping distance. |
| `si32_phy_rc_charge_time_f(fraction_q16, result_mtau)` | `si32_error_t` | Compute RC time to reach a target voltage fraction (in milli-time-constants). |
| `si32_phy_gyro_drift_integrate_f(angle_deg100, rate_deg100, drift_q16, dt_ms, result)` | `si32_error_t` | Integrate a gyroscope rate with first-order drift bias compensation. |
| `si32_phy_air_mass_flow_f(delta_p_pa, k_q16, result)` | `si32_error_t` | Estimate mass air flow from pressure differential and orifice constant. |
| `si32_phy_slip_angle_approx_f(vy_mmps, vx_mmps, result)` | `si32_error_t` | Approximate vehicle tire slip angle from lateral and longitudinal velocity. |
| `si32_phy_load_transfer_q16_f(mass_g, ay_mg, hcg_mm, track_mm, result_mg)` | `si32_error_t` | Compute quasi-static lateral load transfer in cornering. |

---

## Power Management and Coulomb Counting -- `si32/si32_power.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_pwr_coulomb_step_f(charge_uah, current_ma, dt_ms, result)` | `si32_error_t` | Accumulate charge from a current sample over a time interval. |
| `si32_pwr_soc_permille_f(charge_uah, capacity_uah, result)` | `si32_error_t` | Compute battery state-of-charge in per-mille (0-1000). |
| `si32_pwr_cell_voltage_ok_f(mv, min_mv, max_mv)` | `si32_bool_t` | Check whether a cell voltage is within the safe operating window. |
| `si32_pwr_budget_consume_f(budget_uw, cost_uw, result)` | `si32_error_t` | Consume from a power budget; return error on underflow. |
| `si32_pwr_budget_replenish_f(budget_uw, refill_uw, cap_uw, result)` | `si32_error_t` | Replenish a power budget up to a fixed capacity. |
| `si32_pwr_energy_step_f(energy_uj, power_mw, dt_ms, result)` | `si32_error_t` | Accumulate energy from a power reading over a time interval. |
| `si32_pwr_thermal_derate_f(capacity, temp_mc, ref_temp_mc, derate_q16, result)` | `si32_error_t` | Compute a temperature-derated capacity. |
| `si32_pwr_inrush_ok_f(current_ma, limit_ma, duration_ms, max_ms)` | `si32_bool_t` | Check whether an inrush current event is within the allowed duration. |
| `si32_pwr_vi_to_mw_f(voltage_mv, current_ma, result)` | `si32_error_t` | Compute power in milliwatts from voltage (mV) and current (mA). |
| `si32_pwr_cell_balance_ok_f(voltages, count, max_deviation_mv)` | `si32_bool_t` | Test whether all cell voltages lie within max_deviation_mv of the pack mean. |
| `si32_pwr_pack_temperature_ok_f(temp_x10, min_x10, max_x10)` | `si32_bool_t` | Validate pack temperature in 0.1 degC units within [min, max]. |
| `si32_pwr_soh_estimate_f(measured_mah, rated_mah, result)` | `si32_error_t` | Estimate State of Health as permille of rated capacity. |
| `si32_pwr_low_soc_warning_f(soc_permille, warn_threshold, crit_threshold, result)` | `si32_error_t` | Classify SoC as NORMAL (0), WARNING (1), or CRITICAL (2). |
| `si32_pwr_cutoff_holdoff_f(voltage_mv, cutoff_mv, counter, hysteresis_ticks, tripped)` | `si32_error_t` | Delayed low-voltage cutoff with hysteresis counter. |

---

## Primitives -- `si32/si32_primitives.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_low_carry_add_f(a, b, carry_in, result, carry_out)` | `si32_error_t` | Add with carry in/out for multi-word arithmetic. |
| `si32_low_borrow_sub_f(a, b, borrow_in, result, borrow_out)` | `si32_error_t` | Subtract with borrow in/out for multi-word arithmetic. |
| `si32_low_mix_hash_f(a)` | `si32_t` | Invertible integer hash mixing (avalanche). |
| `si32_low_unmix_hash_f(a)` | `si32_t` | Inverse of `si32_low_mix_hash_f`. |
| `si32_low_hash_combine_f(h1, h2)` | `si32_t` | Combine two hash values (Boost-style). |
| `si32_low_splat_byte_f(byte)` | `si32_t` | Replicate a byte value to all 4 bytes of a 32-bit word. |
| `si32_low_ternary_logic_f(a, b, c, truth_table)` | `si32_t` | Evaluate a 3-input bitwise function defined by an 8-bit LUT. |
| `si32_low_bit_interleave3_f(x, y, z, result)` | `si32_error_t` | Interleave bits of three 10-bit values (3D Morton code). |
| `si32_low_funnel_shl_f(hi, lo, shift)` | `si32_t` | Funnel shift left across two words. |
| `si32_low_funnel_shr_f(hi, lo, shift)` | `si32_t` | Funnel shift right across two words. |
| `si32_low_fnv1a_step_f(hash, byte)` | `si32_t` | FNV-1a hash step. |
| `si32_low_murmur3_fmix_f(a)` | `si32_t` | MurmurHash3 finalizer mixing step. |
| `si32_low_wang_hash_f(a)` | `si32_t` | Wang/Jenkins integer hash. |
| `si32_low_xorshift32_f(state)` | `si32_t` | Xorshift32 pseudo-random number generator step. |
| `si32_low_bit_permute_f(value, perm_table, n, result)` | `si32_error_t` | Delta-swap bit permutation step. |
| `si32_low_sbox_lookup_ct_f(sbox, sbox_len, index)` | `si32_t` | Constant-time S-box lookup. |
| `si32_low_feistel_round_f(left, right, key, new_left, new_right)` | `si32_error_t` | Generic Feistel round. |
| `si32_low_galois_lfsr_step_f(state, polynomial)` | `si32_t` | Galois LFSR step. |
| `si32_low_carrying_mul_f(a, b, carry, lo, hi)` | `si32_error_t` | Multiply with carry in/out for multi-word arithmetic. |
| `si32_low_shift_left_array_f(arr, len, shift)` | `si32_error_t` | Left-shift an array of `n` si32 words by `shift` bits. |
| `si32_low_shift_right_array_f(arr, len, shift)` | `si32_error_t` | Right-shift an array of `n` si32 words by `shift` bits. |
| `si32_low_lcg_step_f(state, a, c)` | `si32_t` | Linear congruential generator: `state * a + c`. |
| `si32_low_pcg_step_f(state, inc)` | `si32_t` | PCG-XSH-RR step (higher quality than xorshift32). |
| `si32_low_add_array_f(a, b, result, n)` | `si32_error_t` | Element-wise checked array add. |
| `si32_low_sub_array_f(a, b, result, n)` | `si32_error_t` | Element-wise checked array subtract. |
| `si32_low_dot_product_f(a, b, n, result)` | `si32_error_t` | Dot product of two arrays with overflow check via 64-bit accumulator. |
| `si32_low_hash_finalize_f(hash)` | `si32_t` | Generic hash finalization (avalanche mixing). |
| `si32_low_carrying_add_chain_f(a, b, n, result, carry_out)` | `si32_error_t` | Multi-word addition of two `n`-element arrays with carry propagation. |
| `si32_low_borrow_sub_chain_f(a, b, n, result, borrow_out)` | `si32_error_t` | Multi-word subtraction of two `n`-element arrays with borrow propagation. |
| `si32_low_div_word_rem_f(hi, lo, divisor, quotient, rem)` | `si32_error_t` | Divide a double-word numerator `(hi:lo)` by a single-word divisor. |
| `si32_low_mul_word_add_word_f(a, b, add, lo, hi)` | `si32_error_t` | Multiply two words, add a third, and return the widened result. |
| `si32_low_load_u24_le_f(bytes, result)` | `si32_error_t` | Load an unsigned 24-bit little-endian value. |
| `si32_low_store_u24_le_f(value, bytes)` | `si32_error_t` | Store the low 24 bits of a value in little-endian order. |
| `si32_low_memxor_bytes_f(dst, src, len)` | `si32_error_t` | XOR one byte buffer into another. |
| `si32_low_fill_array_f(values, count, value)` | `si32_error_t` | Fill an si32 array with a single value. |
| `si32_low_memxor_window_f(dst, dst_offset, src, src_offset, count)` | `si32_error_t` | XOR a window from source bytes into a destination window. |
| `si32_low_compare_array_f(left, right, count, result)` | `si32_error_t` | Lexicographically compare two arrays. |
| `si32_low_reverse_array_f(values, count)` | `si32_error_t` | Reverse an array in place. |
| `si32_low_swap_array_words_f(values, i, j)` | `si32_error_t` | Swap two words in an array. |

---

## Encoded and Protected Variable Primitives -- `si32/si32_protected.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_prot_pair_write_f(value, value_out, complement_out)` | `si32_error_t` | Write a complemented-pair protected variable (primary + bitwise complement). |
| `si32_prot_pair_read_f(value_stored, complement, result)` | `si32_error_t` | Verify and read a complemented-pair variable; fails on corruption. |
| `si32_prot_pair_ok_f(value_stored, complement)` | `si32_bool_t` | Test complemented-pair integrity without reading the value. |
| `si32_prot_triple_write_f(value, copy0, copy1, copy2)` | `si32_error_t` | Write a triple-copy protected variable for 2oo3 majority read. |
| `si32_prot_triple_read_f(copy0, copy1, copy2, result)` | `si32_error_t` | 2-out-of-3 majority read of a triple-copy protected variable. |
| `si32_prot_checksum_f(value)` | `si32_t` | Compute a one's-complement checksum for an encoded variable word. |
| `si32_prot_checksum_ok_f(value, stored_checksum)` | `si32_bool_t` | Verify a value against a stored one's-complement checksum. |
| `si32_prot_encode_f(value, data_id, result)` | `si32_error_t` | Encode a variable with a data-ID XOR mask for address-independent storage. |
| `si32_prot_decode_f(encoded, data_id, result)` | `si32_error_t` | Decode and verify a data-ID-encoded protected variable. |
| `si32_prot_triple_consistent_f(copy0, copy1, copy2)` | `si32_bool_t` | Check that all three copies of a triple-copy variable are identical. |

---

## Framing and Transport-Field Helpers -- `si32/si32_protocol.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_prt_cobs_encoded_size_f(payload_length, result)` | `si32_error_t` | Compute encoded size for a COBS-framed payload. |
| `si32_prt_cobs_code_step_f(run_length, byte, code, flush)` | `si32_error_t` | Update a COBS run-length/code-byte state for one payload byte. |
| `si32_prt_slip_escape_size_f(byte)` | `si32_t` | Compute how many bytes are emitted when SLIP-encoding one byte. |
| `si32_prt_slip_encode_byte_f(byte, out0, out1, out_count)` | `si32_error_t` | Encode one byte using SLIP escaping rules. |
| `si32_prt_slip_decode_step_f(escape_state, byte, out_byte, emitted)` | `si32_error_t` | Decode one SLIP byte with explicit escape-state tracking. |
| `si32_prt_hdlc_bitstuff_step_f(run_ones, bit, out_bits, out_count, next_run_ones)` | `si32_error_t` | Apply HDLC bit-stuffing rules to one input bit. |
| `si32_prt_uart_even_parity_f(byte)` | `si32_t` | Compute even UART parity bit for a byte. |
| `si32_prt_uart_odd_parity_f(byte)` | `si32_t` | Compute odd UART parity bit for a byte. |
| `si32_prt_can_dlc_to_len_f(dlc, result)` | `si32_error_t` | Convert CAN/CAN-FD DLC field to payload length. |
| `si32_prt_can_len_to_dlc_f(length, result)` | `si32_error_t` | Convert payload length to CAN/CAN-FD DLC field. |
| `si32_prt_can_id11_pack_f(base_id, rtr, ide, result)` | `si32_error_t` | Pack an 11-bit CAN identifier with RTR/IDE control bits. |
| `si32_prt_can_id29_pack_f(priority, pgn, source_address, result)` | `si32_error_t` | Pack a 29-bit CAN/J1939 extended identifier. |
| `si32_prt_j1939_pgn_from_id_f(can_id, result)` | `si32_error_t` | Extract J1939 parameter-group number from a packed CAN identifier. |
| `si32_prt_j1939_source_from_id_f(can_id, result)` | `si32_error_t` | Extract J1939 source address from a packed CAN identifier. |
| `si32_prt_arinc429_word_pack_f(label, sdi, data, ssm, odd_parity, result)` | `si32_error_t` | Pack an ARINC 429 word from label, SDI, data, SSM, and parity choice. |
| `si32_prt_arinc429_parity_ok_f(word)` | `si32_bool_t` | Validate ARINC 429 odd parity. |
| `si32_prt_arinc429_label_reverse_f(label)` | `si32_t` | Reverse ARINC 429 label bit order. |
| `si32_prt_mil1553_word_parity_ok_f(word)` | `si32_bool_t` | Validate odd parity of a MIL-STD-1553 word. |
| `si32_prt_modbus_crc16_finalize_f(crc)` | `si32_t` | Finalize a Modbus CRC-16 accumulator. |
| `si32_prt_crc_guard_ok_f(crc_computed, crc_received)` | `si32_bool_t` | Test whether a received CRC matches the computed guard value. |
| `si32_prt_manchester_encode_f(byte, result)` | `si32_error_t` | Encode one byte as 16 Manchester-encoded bit-cells. |
| `si32_prt_manchester_decode_f(encoded, result)` | `si32_error_t` | Decode 16 Manchester-encoded bit-cells to one byte. |
| `si32_prt_nmea_checksum_step_f(acc, byte)` | `si32_t` | Accumulate one byte into an NMEA 0183 XOR checksum. |
| `si32_prt_nmea_checksum_ok_f(computed, received)` | `si32_bool_t` | Verify an NMEA 0183 checksum field against a computed value. |
| `si32_prt_clock_divider_f(bus_hz, target_hz, result)` | `si32_error_t` | Compute the integer clock divider nearest to a target baud/frequency. |
| `si32_prt_i2c_addr_valid_f(addr)` | `si32_bool_t` | Validate a 7-bit I2C address against reserved ranges. |
| `si32_prt_slip_escape_count_f(data, length, result)` | `si32_error_t` | Count the number of extra bytes SLIP escaping would add to a payload. |

---

## PWM and BLDC Commutation -- `si32/si32_pwm.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_pwm_duty_from_fraction_q16_f(period, fraction_q16, result)` | `si32_error_t` | Convert a Q16 fraction to timer compare ticks (duty cycle). |
| `si32_pwm_fraction_from_duty_q16_f(period, duty, result)` | `si32_error_t` | Convert timer compare ticks to a Q16 duty fraction. |
| `si32_pwm_deadtime_guard_ok_f(duty_high, duty_low, period, deadtime)` | `si32_bool_t` | Verify that complementary PWM duties do not produce shoot-through. |
| `si32_pwm_complementary_low_f(duty_high, period, deadtime, result)` | `si32_error_t` | Compute the complementary (low-side) duty with dead-time subtraction. |
| `si32_pwm_servo_pulse_us_f(angle_q16, min_us, max_us, full_scale_q16, result)` | `si32_error_t` | Map an angle to a servo PWM pulse width in microseconds. |
| `si32_pwm_prescaler_f(clock_hz, desired_hz, max_arr, max_prescaler, prescaler, arr)` | `si32_error_t` | Compute optimal timer prescaler and auto-reload register for a PWM frequency. |
| `si32_pwm_bldc_sector_f(electrical_angle, period)` | `si32_t` | Determine the 6-step BLDC commutation sector from the electrical angle. |
| `si32_pwm_duty_clamp_f(duty, period, min_duty, max_duty, result)` | `si32_error_t` | Clamp a duty-cycle count to a valid range with range validity check. |
| `si32_pwm_phase_shift_f(duty, period, phase_shift, result)` | `si32_error_t` | Apply a phase offset to a duty value for three-phase interleaved PWM. |
| `si32_pwm_frequency_hz_f(clock_hz, prescaler, arr, result)` | `si32_error_t` | Compute actual PWM frequency from timer register values (f = clk / ((psc+1)*(arr+1))). |
| `si32_pwm_duty_percent_x100_f(duty, period, result)` | `si32_error_t` | Express duty as integer hundredths of a percent (0-10000). |
| `si32_pwm_soft_start_step_f(current_duty, target_duty, step, result)` | `si32_error_t` | Advance a duty cycle one step toward a target for soft-start ramps. |
| `si32_pwm_bldc_hall_sector_f(hall_a, hall_b, hall_c, result)` | `si32_error_t` | Decode a 3-bit Hall sensor pattern to a BLDC commutation sector (0-5). |

---

## Lock-Free Ring Queue and Binary-Heap Helpers -- `si32/si32_queue.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_q_occupancy_f(head, tail, capacity, result)` | `si32_error_t` | Compute the number of items currently in a ring queue. |
| `si32_q_free_slots_f(head, tail, capacity, result)` | `si32_error_t` | Compute the number of free slots in a ring queue. |
| `si32_q_is_empty_f(head, tail)` | `si32_bool_t` | Test whether a ring queue is empty. |
| `si32_q_is_full_f(head, tail, capacity)` | `si32_bool_t` | Test whether a ring queue is full. |
| `si32_q_enqueue_slot_f(tail, capacity, result)` | `si32_error_t` | Compute the storage array index for a ring-queue enqueue operation. |
| `si32_q_enqueue_commit_f(tail, capacity, result)` | `si32_error_t` | Advance the tail counter after a successful enqueue. |
| `si32_q_dequeue_slot_f(head, capacity, result)` | `si32_error_t` | Compute the storage array index for a ring-queue dequeue operation. |
| `si32_q_dequeue_commit_f(head, capacity, result)` | `si32_error_t` | Advance the head counter after a successful dequeue. |
| `si32_q_peek_slot_f(head, n, capacity, result)` | `si32_error_t` | Peek at the Nth item in the queue without dequeuing. |
| `si32_q_heap_parent_f(i, result)` | `si32_error_t` | Compute the parent index of a node in a binary heap. |
| `si32_q_heap_left_f(i, result)` | `si32_error_t` | Compute the left-child index of a node in a binary heap. |
| `si32_q_heap_right_f(i, result)` | `si32_error_t` | Compute the right-child index of a node in a binary heap. |
| `si32_q_heap_sift_down_index_f(i, size, values, result)` | `si32_error_t` | Determine which child a node should swap with during sift-down. |
| `si32_q_heap_bubble_up_needed_f(i, values)` | `si32_bool_t` | Determine whether a node should bubble up during heap insertion. |

---

## Randomness and Sampling -- `si32/si32_random.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_rnd_seed_mix_f(seed)` | `si32_t` | Mix a seed into a better-distributed initial PRNG state. |
| `si32_rnd_splitmix32_step_f(state)` | `si32_t` | SplitMix-style 32-bit state advance. |
| `si32_rnd_pcg_jump_f(state, delta)` | `si32_t` | Jump ahead in a PCG-style stream. |
| `si32_rnd_rand_bounded_f(state, bound, next_state, result)` | `si32_error_t` | Draw a bounded random integer without modulo bias. |
| `si32_rnd_rand_range_f(state, minimum, maximum, next_state, result)` | `si32_error_t` | Draw a random integer from an inclusive range. |
| `si32_rnd_rand_bool_f(state, next_state, result)` | `si32_error_t` | Draw a random boolean. |
| `si32_rnd_rand_mask_f(state, width, next_state, result)` | `si32_error_t` | Draw a random bitmask with bounded width. |
| `si32_rnd_shuffle_step_f(values, count, index, state, next_state)` | `si32_error_t` | Single explicit-state shuffle step. |
| `si32_rnd_sample_discrete_q16_f(cumulative_q16, count, ticket_q16, result)` | `si32_error_t` | Sample from a cumulative discrete distribution in Q16. |
| `si32_rnd_choose_index_from_hash_f(hash, count, result)` | `si32_error_t` | Map a hash value into an index range. |
| `si32_rnd_xorshift32_step_f(state)` | `si32_error_t` | Single step of the XORshift32 PRNG (Marsaglia 13/17/5 shift triple). |
| `si32_rnd_whitening_step_f(raw_bits, bit_a, bit_b, out_bit)` | `si32_error_t` | von Neumann whitening step; bit_a and bit_b must be in [0, 31]; returns `SI32_ERROR_OUT_OF_RANGE` for out-of-range indices. |
| `si32_rnd_bernoulli_q16_f(ticket, prob_q16)` | `si32_bool_t` | Bernoulli trial -- returns SI32_TRUE with probability prob_q16/65536. |
| `si32_rnd_reservoir_step_f(reservoir, candidate, n, ticket)` | `si32_error_t` | Reservoir sampling step (Algorithm R, k=1) for random stream sampling. |

---

## Range & Interpolation -- `si32/si32_range.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_rng_clamp_f(value, min, max, result)` | `si32_error_t` | Clamp `value` to `[lo, hi]`. |
| `si32_rng_round_down_to_multiple_f(value, multiple, result)` | `si32_error_t` | Largest multiple <= `value`. |
| `si32_rng_round_up_to_multiple_f(value, multiple, result)` | `si32_error_t` | Smallest multiple >= `value`. |
| `si32_rng_align_down_pow2_f(value, align, result)` | `si32_error_t` | Align `value` down to a power-of-2 boundary. |
| `si32_rng_align_up_pow2_f(value, align, result)` | `si32_error_t` | Align `value` up to a power-of-2 boundary. |
| `si32_rng_is_aligned_pow2_f(value, align)` | `si32_bool_t` | Check if `value` is aligned to a power-of-2 boundary. |
| `si32_rng_max_f(a, b)` | `si32_t` | Larger of two values. |
| `si32_rng_min_f(a, b)` | `si32_t` | Smaller of two values. |
| `si32_rng_map_range_f(value, in_min, in_max, out_min, out_max, result)` | `si32_error_t` | Map a value from one range to another. |
| `si32_rng_wrap_range_f(value, lo, hi, result)` | `si32_error_t` | Wrap a value into `[lo, hi)` with modular arithmetic. |
| `si32_rng_distance_wrapped_f(a, b, period, result)` | `si32_error_t` | Shortest distance between two values on a circular number line. |
| `si32_rng_next_multiple_f(value, multiple, result)` | `si32_error_t` | Smallest multiple of `multiple` >= `value`. |
| `si32_rng_step_f(edge, x)` | `si32_t` | Step function: 0 if `x < edge`, else 1. |
| `si32_rng_smoothstep_i_f(edge0, edge1, x, scale, result)` | `si32_error_t` | Integer smoothstep approximation in `[0, scale]`. |
| `si32_rng_inverse_lerp_f(a, b, value, result)` | `si32_error_t` | Inverse linear interpolation: find `t*1000` such that `lerp(a, b, t) ~= value`. |
| `si32_rng_bezier2_f(p0, p1, p2, t_q16, result)` | `si32_error_t` | Quadratic Bezier interpolation at parameter `t` (Q15.16). |
| `si32_rng_within_tolerance_f(a, b, tolerance)` | `si32_bool_t` | Check if `\|a - b\| <= tolerance`. |
| `si32_rng_map_range_clamp_f(value, in_min, in_max, out_min, out_max, result)` | `si32_error_t` | Map value between ranges with output clamped to `[out_min, out_max]`. |
| `si32_rng_lerp3_f(a, b, c, wa, wb, wc, w_total, result)` | `si32_error_t` | Weighted interpolation of three values (barycentric). |
| `si32_rng_cubic_interp_f(y0, y1, y2, y3, t_q16, result)` | `si32_error_t` | Cubic Hermite interpolation at parameter `t` (Q16). |
| `si32_rng_wrap_range_inc_f(value, lo, hi, result)` | `si32_error_t` | Wrap into `[lo, hi]` inclusive (vs existing `[lo, hi)` exclusive). |
| `si32_rng_ramp_f(value, slope, offset)` | `si32_t` | Linear ramp function: `max(0, slope * value + offset)`. |

---

## Rational Arithmetic -- `si32/si32_rational.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_rat_make_f(numerator, denominator, result)` | `si32_error_t` | Construct a rational value with explicit denominator validation. |
| `si32_rat_reduce_f(ratio, result)` | `si32_error_t` | Reduce a ratio to lowest terms. |
| `si32_rat_cmp_f(left, right, result)` | `si32_error_t` | Compare two rational values without lossy floating conversion. |
| `si32_rat_add_f(left, right, result)` | `si32_error_t` | Add two rational values. |
| `si32_rat_sub_f(left, right, result)` | `si32_error_t` | Subtract two rational values. |
| `si32_rat_mul_f(left, right, result)` | `si32_error_t` | Multiply two rational values. |
| `si32_rat_div_f(left, right, result)` | `si32_error_t` | Divide two rational values. |
| `si32_rat_rescale_floor_f(value, numerator, denominator, result)` | `si32_error_t` | Rescale `value * numerator / denominator` rounded toward negative infinity. |
| `si32_rat_rescale_ceil_f(value, numerator, denominator, result)` | `si32_error_t` | Rescale with rounding toward positive infinity. |
| `si32_rat_rescale_nearest_f(value, numerator, denominator, result)` | `si32_error_t` | Rescale with nearest-integer rounding. |
| `si32_rat_rescale_bankers_f(value, numerator, denominator, result)` | `si32_error_t` | Rescale with bankers rounding (ties-to-even). |
| `si32_rat_mediant_f(left, right, result)` | `si32_error_t` | Compute the mediant of two rational values. |
| `si32_rat_best_rational_approx_q16_f(value_q16, max_denominator, result)` | `si32_error_t` | Approximate a Q16 value with a bounded rational. |

---

## Redundancy Voting and Sensor Cross-Checking -- `si32/si32_redundancy.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_red_pair_consistent_f(left, right, tolerance)` | `si32_bool_t` | Test whether two channels agree within a tolerance. |
| `si32_red_vote_2oo2_f(left, right, tolerance, result)` | `si32_error_t` | Two-out-of-two vote: accept only if both channels agree. |
| `si32_red_vote_1oo2_f(left, right, preferred_index, result)` | `si32_error_t` | One-out-of-two vote with caller-selected preferred channel. |
| `si32_red_vote_2oo3_f(a, b, c, tolerance, result)` | `si32_error_t` | Two-out-of-three majority vote with tolerance-based agreement. |
| `si32_red_outlier_index3_f(a, b, c, tolerance, result)` | `si32_error_t` | Detect the outlier index of a three-channel redundant set. |
| `si32_red_channel_disagreement_span_f(values, count, result)` | `si32_error_t` | Compute max(values) - min(values) across redundant channels. |
| `si32_red_confidence_weighted_mean_q16_f(values, weights_q16, count, result)` | `si32_error_t` | Compute a confidence-weighted mean in Q16. |
| `si32_red_confidence_update_q16_f(confidence_q16, innovation_q16, gain_q16, result)` | `si32_error_t` | Update a confidence score from innovation magnitude and gain. |
| `si32_red_crosscheck_rate_f(left_prev, left_curr, right_prev, right_curr, tolerance, result)` | `si32_error_t` | Cross-check rate-of-change consistency between two channels. |
| `si32_red_sensor_fuse_dual_q16_f(primary_q16, secondary_q16, weight_primary_q16, tolerance_q16, result_q16)` | `si32_error_t` | Fuse two Q16 sensor values with primary weighting and tolerance gating. |
| `si32_red_sensor_fuse_triple_median_f(a, b, c, result)` | `si32_error_t` | Fuse three sensors by taking the median value. |
| `si32_red_vote_2oo4_f(a, b, c, d, tolerance, result)` | `si32_error_t` | 2-out-of-4 (2oo4) majority vote with tolerance-based agreement. |
| `si32_red_vote_masked_f(values, count, valid_mask, tolerance, result)` | `si32_error_t` | Vote from an N-channel array with a per-channel validity mask. |
| `si32_red_disagreement_matrix_f(values, count, tolerance, matrix)` | `si32_error_t` | Compute a pairwise disagreement matrix for N channels. |
| `si32_red_agreement_count_f(reference, values, count, tolerance, result)` | `si32_error_t` | Count the number of channels that agree with a reference value. |

---

## Safe-State Enforcement and Dwell-Time Primitives -- `si32/si32_safestate.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_ss_transition_allowed_f(table, state_count, from_state, to_state)` | `si32_bool_t` | Test whether a state transition is permitted by an allowed-transition bitmask table. |
| `si32_ss_state_forbidden_f(state, forbidden_mask)` | `si32_bool_t` | Test whether a state index is in the forbidden-state bitmask. |
| `si32_ss_dwell_ok_f(ticks_in_state, min_dwell_ticks)` | `si32_bool_t` | Check whether the minimum dwell time before a transition is satisfied. |
| `si32_ss_dwell_step_f(dwell_ticks, state_changed)` | `si32_error_t` | Step the dwell-time counter: increment or reset on state change. |
| `si32_ss_is_safe_f(current_state, safe_state_mask)` | `si32_bool_t` | Assert the system is in a safe state against a permitted-state bitmask. |
| `si32_ss_guard_and_f(conditions_mask, required_mask)` | `si32_bool_t` | AND-combined transition guard: all required conditions must be set. |
| `si32_ss_guard_or_f(conditions_mask, required_mask)` | `si32_bool_t` | OR-combined transition guard: at least one required condition must be set. |
| `si32_ss_recheck_budget_f(ticks_in_state, max_dwell_ticks, remaining)` | `si32_error_t` | Compute remaining safe-state dwell time before mandatory re-validation. |

---

## Scheduling, Jitter, and Budget Helpers -- `si32/si32_schedule.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_sch_deadline_margin_f(now, deadline, result)` | `si32_error_t` | Compute the signed deadline margin relative to @p now. |
| `si32_sch_jitter_from_period_f(actual_delta, nominal_period, result)` | `si32_error_t` | Compute jitter as actual period minus nominal period. |
| `si32_sch_jitter_bounds_step_f(jitter, min_jitter, max_jitter)` | `si32_error_t` | Update running minimum and maximum jitter bounds. |
| `si32_sch_release_time_next_f(release_time, period, phase, result)` | `si32_error_t` | Compute the next release time from release, period, and phase. |
| `si32_sch_slot_index_f(now, epoch, slot_period, slot_count, result)` | `si32_error_t` | Compute the current slot index of a repeating slot table. |
| `si32_sch_budget_consume_f(remaining_budget, cost, result)` | `si32_error_t` | Consume execution budget if enough budget remains. |
| `si32_sch_budget_replenish_f(remaining_budget, refill, capacity, result)` | `si32_error_t` | Replenish execution budget up to a fixed capacity. |
| `si32_sch_age_of_information_f(now, sample_time, result)` | `si32_error_t` | Compute the non-negative age of information: `0` when `now < sample_time`, `now - sample_time` otherwise. |
| `si32_sch_timestamp_fresh_f(now, sample_time, max_age)` | `si32_bool_t` | Test whether a timestamp is still fresh relative to @p now. |
| `si32_sch_hyperperiod_lcm_f(periods, count, result)` | `si32_error_t` | Compute the hyperperiod (LCM) of a period table. |
| `si32_sch_period_miss_count_f(now, last_trigger, period, result)` | `si32_error_t` | Count how many periodic deadlines have been missed by @p now. |
| `si32_sch_backoff_exp2_f(base_delay, exponent, cap_delay, result)` | `si32_error_t` | Compute an exponentially increasing backoff delay capped at @p cap_delay. |
| `si32_sch_phase_error_mod_f(now, phase, period, result)` | `si32_error_t` | Compute signed phase error on a modular period. |
| `si32_sch_schedule_slack_f(now, finish_by, worst_case_cost, result)` | `si32_error_t` | Compute scheduling slack as finish_by - now - worst_case_cost. |
| `si32_sch_tdm_slot_f(tick, num_slots, slot_duration, result)` | `si32_error_t` | Map a real-time tick to a TDM slot index within a frame. |
| `si32_sch_utilization_sum_q16_f(util_q16, count, result)` | `si32_error_t` | Sum N task utilizations in Q16; returns `SI32_ERROR_OVERFLOW` when total exceeds 100% (65536 Q16) or sum underflows INT32_MIN. |
| `si32_sch_overrun_step_f(overrun_count, overran, threshold, tripped)` | `si32_error_t` | Count consecutive deadline overruns and assert flag at threshold. |
| `si32_sch_earliest_deadline_f(deadlines, count, result)` | `si32_error_t` | Select the index of the task with the earliest absolute deadline (EDF). |

---

## SECDED (39,32) ECC -- `si32/si32_secd.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_sec_encode_32_f(data, ecc)` | `si32_error_t` | Encode a 32-bit data word with (39,32) Hamming ECC. |
| `si32_sec_syndrome_32_f(data, ecc, syndrome)` | `si32_error_t` | Compute the error syndrome for a stored (data, ECC) pair. |
| `si32_sec_correct_32_f(data, syndrome, overall_parity, corrected, is_double_error)` | `si32_error_t` | Correct a single-bit error in a 32-bit data word; signals uncorrectable double-bit error via `*is_double_error == SI32_TRUE` with `*corrected` set to input `data` unchanged. |
| `si32_sec_parity_word_f(data)` | `si32_t` | Compute the overall parity bit across a 32-bit word. |
| `si32_sec_is_double_error_f(syndrome, overall_parity)` | `si32_bool_t` | Test whether a syndrome and overall parity indicate a double-bit error. |
| `si32_sec_is_single_error_f(syndrome, overall_parity)` | `si32_bool_t` | Test whether a syndrome and overall parity indicate a single-bit error. |
| `si32_sec_ecc_only_error_f(syndrome, overall_parity)` | `si32_bool_t` | Test whether an error is confined to an ECC bit (data word intact). |
| `si32_sec_count_errors_f(syndrome, overall_parity, result)` | `si32_error_t` | Return the error count implied by syndrome and overall parity (0, 1, or 2). |
| `si32_sec_encode_16_f(data, ecc)` | `si32_error_t` | Encode a 16-bit data word with (22,16) Hamming ECC. |
| `si32_sec_flip_bit_f(data, bit_pos, result)` | `si32_error_t` | Flip a single bit for fault-injection testing. |

---

## Serialization -- `si32/si32_serialization.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_ser_zigzag_encode_f(value)` | `si32_t` | ZigZag-encode a signed integer for varint transport. |
| `si32_ser_zigzag_decode_f(value)` | `si32_t` | Decode a ZigZag-encoded signed integer. |
| `si32_ser_varint_size_u32_f(value)` | `si32_t` | Number of bytes needed to encode a non-negative value as varint. |
| `si32_ser_varint_encode_u32_f(value, buffer, buffer_size, bytes_written)` | `si32_error_t` | Encode an unsigned varint. |
| `si32_ser_varint_encode_si32_f(value, buffer, buffer_size, bytes_written)` | `si32_error_t` | Encode a signed varint using ZigZag. |
| `si32_ser_varint_decode_u32_f(buffer, buffer_size, value, bytes_read)` | `si32_error_t` | Decode an unsigned varint. |
| `si32_ser_varint_decode_si32_f(buffer, buffer_size, value, bytes_read)` | `si32_error_t` | Decode a signed ZigZag varint. |
| `si32_ser_bitstream_get_f(data, bit_count, bit_offset, width, result)` | `si32_error_t` | Extract an arbitrary-width packed field from a bitstream. |
| `si32_ser_bitstream_put_f(data, bit_count, bit_offset, width, value)` | `si32_error_t` | Write an arbitrary-width packed field into a bitstream. |
| `si32_ser_packed_u32_get_be_f(data, offset, result)` | `si32_error_t` | Read a big-endian packed 32-bit field from a buffer. |
| `si32_ser_packed_u32_put_be_f(data, offset, value)` | `si32_error_t` | Write a big-endian packed 32-bit field into a buffer. |
| `si32_ser_tlv_next_f(buffer, buffer_size, offset, type, length, value_offset, next_offset)` | `si32_error_t` | Parse the next TLV entry from a buffer. |
| `si32_ser_tlv_skip_f(buffer, buffer_size, offset, next_offset)` | `si32_error_t` | Skip a TLV entry without decoding its payload. |
| `si32_ser_bitstream_align_up_f(bit_offset, align_bits, result)` | `si32_error_t` | Align a bit offset upward to the next multiple of @p align_bits. |
| `si32_ser_packed_field_get_f(data, bit_count, bit_offset, width, is_signed, result)` | `si32_error_t` | Extract a packed field with optional sign extension. |
| `si32_ser_packed_field_put_f(data, bit_count, bit_offset, width, value)` | `si32_error_t` | Write a packed field into a bitstream. |
| `si32_ser_varint_decode_bounded_f(buffer, buffer_size, max_value, value, bytes_read)` | `si32_error_t` | Decode a varint and enforce an application-specific upper bound. |
| `si32_ser_checksum_window_update_f(old_checksum, old_byte, new_byte, result)` | `si32_error_t` | Update a rolling checksum when one byte leaves and one byte enters. |
| `si32_ser_le32_encode_f(value, buf)` | `si32_error_t` | Encode a 32-bit value into 4 bytes, little-endian. |
| `si32_ser_le32_decode_f(buf, result)` | `si32_error_t` | Decode a 32-bit value from 4 bytes, little-endian. |
| `si32_ser_le16_encode_f(value, buf)` | `si32_error_t` | Encode a 16-bit value into 2 bytes, little-endian. |
| `si32_ser_le16_decode_f(buf, result)` | `si32_error_t` | Decode a 16-bit value from 2 bytes, little-endian. |
| `si32_ser_additive_checksum_f(buf, length, result)` | `si32_error_t` | Compute a simple additive byte checksum (mod 256) over a buffer. |

---

## Signal Processing -- `si32/si32_signal.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_sig_biquad_step_q16_f(x, b0, b1, b2, a1, a2, w1, w2, y)` | `si32_error_t` | Biquad IIR filter step in Q16 (Direct Form II transposed). |
| `si32_sig_fir_tap_q16_f(acc, coeff, sample)` | `si32_t` | Single FIR tap computation in Q16. |
| `si32_sig_ema_step_q16_f(prev, x, alpha_q16)` | `si32_t` | Exponential moving average step in Q16. |
| `si32_sig_moving_sum_step_f(sum, add, remove, result)` | `si32_error_t` | Sliding window sum step. |
| `si32_sig_peak_hold_step_f(peak, sample, decay_q16)` | `si32_t` | Leaky peak-hold step. |
| `si32_sig_envelope_step_q16_f(input, envelope, decay_q16, result)` | `si32_error_t` | Envelope follower step with attack/release smoothing. |
| `si32_sig_zero_crossing_f(a, b)` | `si32_bool_t` | Detect zero crossing between samples `a` and `b`. |
| `si32_sig_zc_count_step_f(count, prev, curr)` | `si32_t` | Zero-crossing count step. |
| `si32_sig_schmitt_trigger_f(state, value, threshold_low, threshold_high)` | `si32_t` | Schmitt trigger (hysteretic comparator). |
| `si32_sig_cordic_rotate_step_f(x, y, z, i, xo, yo, zo)` | `si32_error_t` | CORDIC vectoring/rotation single iteration step in Q16. |
| `si32_sig_goertzel_step_f(s_prev2, s_prev1, x, coeff_q16, s_next)` | `si32_error_t` | Goertzel algorithm state update step in Q16. |
| `si32_sig_goertzel_mag_sq_q16_f(s1, s2, coeff_q16, mag_sq)` | `si32_error_t` | Goertzel final magnitude squared in Q16. |
| `si32_sig_fft_butterfly_q16_f(ar, ai, br, bi, wr, wi, or_, oi, pr, pi)` | `si32_error_t` | DIF FFT butterfly in Q16. |
| `si32_sig_bit_rev_index_f(i, log2n, result)` | `si32_error_t` | Bit-reversal permutation index for FFT; returns `SI32_ERROR_OUT_OF_RANGE` when i is outside [0, 2^log2n-1] or log2n is outside [1, 30]. |
| `si32_sig_wht_butterfly_f(a, b, p, q)` | `si32_error_t` | Walsh-Hadamard transform butterfly: computes `(a+b, a-b)`. |
| `si32_sig_nco_step_f(phase, freq_word)` | `si32_t` | NCO/DDS phase accumulator step. |
| `si32_sig_sin_lut8_f(phase)` | `si32_t` | Sine approximation from a 256-entry Q15 LUT. |
| `si32_sig_cos_lut8_f(phase)` | `si32_t` | Cosine approximation from a 256-entry Q15 LUT. |
| `si32_sig_atan2_q16_f(y, x, result)` | `si32_error_t` | Integer `atan2` approximation in Q16. |
| `si32_sig_rms_accumulate_f(acc, sample, result)` | `si32_error_t` | RMS accumulator step: `acc + sample * sample`. |
| `si32_sig_dtmf_decode_f(row_bin_energy, col_bin_energy, row, col)` | `si32_error_t` | DTMF row/column tone detection. |
| `si32_sig_median_filter3_f(a, b, c)` | `si32_t` | 3-sample running median filter. |
| `si32_sig_dc_block_step_q16_f(prev_in, prev_out, input, alpha_q16, result)` | `si32_error_t` | DC blocking filter step in Q16: `y[n] = x[n] - x[n-1] + alpha*y[n-1]`. |
| `si32_sig_agc_step_q16_f(signal, gain_q16, target_q16, attack_q16, result)` | `si32_error_t` | Automatic gain control step in Q16. |
| `si32_sig_slew_rate_limit_f(prev, input, max_rise, max_fall)` | `si32_t` | Asymmetric slew rate limiter (different rise/fall limits). |
| `si32_sig_resonator_step_q16_f(s0, s1, coeff_q16, x, next_s0, next_s1)` | `si32_error_t` | Second-order resonator (Goertzel variant) for tone generation. |
| `si32_sig_window_hann_q16_f(i, n, result)` | `si32_error_t` | Hann window coefficient at index `i` of `n` in Q16. |
| `si32_sig_window_hamming_q16_f(i, n, result)` | `si32_error_t` | Hamming window coefficient at index `i` of `n` in Q16. |
| `si32_sig_crest_factor_sq_f(peak, rms_sq)` | `si32_t` | Crest factor squared: `peak^2 / rms^2` (avoids sqrt). |
| `si32_sig_energy_accumulate_f(acc, sample, result)` | `si32_error_t` | Signal energy step: `acc + \|sample\|` (L1 energy). |
| `si32_sig_corr_step_f(acc, left, right, result)` | `si32_error_t` | Cross-correlation accumulation step: acc + left * right. |
| `si32_sig_resample_linear_step_f(prev, next, frac_q16, result)` | `si32_error_t` | Linearly resample between two samples using a Q16 fraction. |
| `si32_sig_pll_step_q16_f(phase_error_q16, kp_q16, ki_q16, integrator_q16, freq_q16, phase_q16)` | `si32_error_t` | Phase-locked-loop update step in Q16. |
| `si32_sig_iq_magnitude_sq_f(i, q, result)` | `si32_error_t` | Compute I/Q magnitude squared. |
| `si32_sig_iq_phase_q16_f(i, q, result)` | `si32_error_t` | Compute I/Q phase in Q16 angular units. |
| `si32_sig_window_blackman_q16_f(i, n, result)` | `si32_error_t` | Blackman window coefficient at index @p i of length @p n in Q16. |
| `si32_sig_dc_estimator_step_q16_f(dc_q16, sample_q16, alpha_q16, result_q16)` | `si32_error_t` | Update a DC estimator in Q16 using exponential smoothing. |
| `si32_sig_rms_finalize_q16_f(sum_sq, count, result_q16)` | `si32_error_t` | Finalize RMS from accumulated sum-of-squares and sample count. |
| `si32_sig_notch_step_q16_f(x_q16, s1_q16, s2_q16, cos_q16, r_q16, result_q16)` | `si32_error_t` | Second-order IIR notch filter step in Q16. |
| `si32_sig_median5_f(a, b, c, d, e)` | `si32_t` | Sorted median of exactly five values (branchless network). |
| `si32_sig_variance_welford_step_f(count, prev_mean, prev_m2, sample, new_mean, new_m2)` | `si32_error_t` | Welford online variance update step in Q16. |
| `si32_sig_quantize_dither_f(value, dither_state, bits, result)` | `si32_error_t` | Quantize a value with added dither noise to reduce harmonic distortion. |

---

## Rate Limiting and Slew Control -- `si32/si32_slew.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_slw_limit_step_f(current, target, max_rise, max_fall, result)` | `si32_error_t` | Asymmetric slew-rate limiter with separate rise and fall rate limits. |
| `si32_slw_symmetric_step_f(current, target, max_rate, result)` | `si32_error_t` | Symmetric slew-rate limiter (equal rise and fall rate). |
| `si32_slw_rate_exceeded_f(previous, current, max_rate)` | `si32_bool_t` | Test whether the observed change from previous to current exceeded a limit. |
| `si32_slw_rate_monitor_step_f(previous, current, limit, count, threshold, tripped)` | `si32_error_t` | Count consecutive rate-limit violations and trip a flag at threshold. |
| `si32_slw_ramp_finished_f(current, target, tolerance)` | `si32_bool_t` | Test whether a ramp has reached its target within a tolerance band. |
| `si32_slw_limit_step_q16_f(current, target, max_rise_q16, max_fall_q16, residual, result)` | `si32_error_t` | Q16 asymmetric slew-rate limiter for fractional rate limits. |
| `si32_slw_clamp_rate_f(previous, current, max_rate, result)` | `si32_error_t` | Clamp an observed value change to a symmetric per-step rate limit. |
| `si32_slw_delta_f(previous, current, result)` | `si32_error_t` | Compute the signed delta (current - previous) with overflow detection. |
| `si32_slw_steps_to_target_f(current, target, max_rate, result)` | `si32_error_t` | Compute the number of slew steps required to reach a target value. |
| `si32_slw_ramp_position_f(start, end, steps_total, step_now, result)` | `si32_error_t` | Compute the output at a specific step along a linear ramp. |

---

## Space and Aerospace Protocol Helpers -- `si32/si32_space.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_spc_ccsds_version_f(primary_header_word0, result)` | `si32_error_t` | Extract the CCSDS Space Packet version number (bits 15-13). |
| `si32_spc_ccsds_apid_f(primary_header_word0, result)` | `si32_error_t` | Extract the CCSDS Application Process Identifier (APID, bits 10-0). |
| `si32_spc_ccsds_seq_ok_f(prev_seq, current_seq, expected_delta)` | `si32_bool_t` | Validate a CCSDS packet sequence count for expected increment. |
| `si32_spc_ccsds_length_ok_f(data_length_field, max_payload_bytes)` | `si32_bool_t` | Validate a CCSDS packet data length field. |
| `si32_spc_spw_logical_addr_ok_f(logical_address)` | `si32_bool_t` | Validate a SpaceWire destination logical address [0, 254]. |
| `si32_spc_spw_rmap_crc8_step_f(crc, byte)` | `si32_t` | One-byte step of the SpaceWire RMAP CRC-8 algorithm. |
| `si32_spc_a653_window_ok_f(offset_ticks, duration_ticks, minor_frame_ticks)` | `si32_bool_t` | Validate an ARINC 653 partition time window against the minor frame. |
| `si32_spc_a653_budget_remaining_f(now_tick, window_end_tick, remaining)` | `si32_error_t` | Compute remaining budget for the current ARINC 653 partition window. |
| `si32_spc_tm_seq_gap_f(prev_seq, current_seq)` | `si32_bool_t` | Detect a telemetry packet sequence gap on a virtual channel. |

---

## Stack and Memory Region Protection -- `si32/si32_stack.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_stk_canary_init_f(pattern, canary_out)` | `si32_error_t` | Initialise a stack canary word with a known pattern. |
| `si32_stk_canary_ok_f(canary, expected_pattern)` | `si32_bool_t` | Verify a stack canary word has not been overwritten. |
| `si32_stk_regions_overlap_f(base_a, size_a, base_b, size_b)` | `si32_bool_t` | Test whether two memory regions overlap in a flat address space. |
| `si32_stk_region_contained_f(container_base, container_size, inner_base, inner_size)` | `si32_bool_t` | Check that a region lies strictly inside a container region. |
| `si32_stk_hwm_update_f(hwm, current_usage)` | `si32_error_t` | Update a stack usage high-water-mark. |
| `si32_stk_budget_exceeded_f(current_usage, budget)` | `si32_bool_t` | Check whether current stack usage exceeds a safety budget. |
| `si32_stk_fill_remaining_f(buf, capacity, fill_pattern, remaining_words)` | `si32_error_t` | Estimate remaining stack from a guard-fill count. |
| `si32_stk_frame_valid_f(frame_base, frame_size)` | `si32_bool_t` | Validate a stack-frame descriptor for in-range base and size. |
| `si32_stk_guard_intact_count_f(buf, length, guard_pattern, intact_count)` | `si32_error_t` | Count consecutive intact guard-pattern words from the start of a buffer. |

---

## Statistics -- `si32/si32_stats.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_sta_sum_array_f(values, count, result)` | `si32_error_t` | Sum an array with overflow checking. |
| `si32_sta_mean_array_f(values, count, result)` | `si32_error_t` | Compute the arithmetic mean of an array. |
| `si32_sta_minmax_array_f(values, count, minimum, maximum)` | `si32_error_t` | Find minimum and maximum of an array. |
| `si32_sta_welford_init_q16_f(state)` | `si32_error_t` | Initialize streaming Q16 mean/variance state. |
| `si32_sta_welford_update_q16_f(state, sample)` | `si32_error_t` | Update streaming mean/variance state with one sample. |
| `si32_sta_welford_variance_q16_f(state, result)` | `si32_error_t` | Read variance from a Welford state. |
| `si32_sta_stddev_q16_f(state, result)` | `si32_error_t` | Read standard deviation from a Welford state. |
| `si32_sta_median_sorted_f(values, count, result)` | `si32_error_t` | Median of a sorted array. |
| `si32_sta_percentile_sorted_q16_f(values, count, percentile_q16, result)` | `si32_error_t` | Percentile of a sorted array with Q16 percentile parameter. |
| `si32_sta_trimmed_mean_sorted_f(values, count, trim_each_side, result)` | `si32_error_t` | Trimmed mean of a sorted array. |
| `si32_sta_mad_sorted_f(values, count, result)` | `si32_error_t` | Median absolute deviation of sorted data. |
| `si32_sta_histogram_cdf_step_f(cumulative, bin_count, result)` | `si32_error_t` | Single-step histogram-to-CDF accumulation. |
| `si32_sta_covariance_q16_f(x_values, y_values, count, result)` | `si32_error_t` | Compute covariance of two paired series in Q16. |
| `si32_sta_correlation_q16_f(x_values, y_values, count, result)` | `si32_error_t` | Compute Pearson correlation coefficient in Q16. |
| `si32_sta_linear_regression_q16_f(x_values, y_values, count, slope_q16, intercept_q16)` | `si32_error_t` | Compute linear-regression slope and intercept in Q16. |
| `si32_sta_iqr_sorted_f(values, count, result)` | `si32_error_t` | Compute interquartile range from sorted data. |
| `si32_sta_quartile_sorted_f(values, count, quartile_index, result)` | `si32_error_t` | Compute a requested quartile from sorted data. |
| `si32_sta_percentile_rank_sorted_f(values, count, value, result_q16)` | `si32_error_t` | Compute percentile rank of a value within sorted data in Q16. |
| `si32_sta_zscore_q16_f(value, mean, stddev_q16, result_q16)` | `si32_error_t` | Compute z-score in Q16 from mean and standard deviation. |
| `si32_sta_ewma_step_q16_f(state_q16, sample_q16, alpha_q16, result_q16)` | `si32_error_t` | Exponentially weighted moving average update step in Q16. |
| `si32_sta_ewvar_step_q16_f(mean_q16, var_q16, sample_q16, alpha_q16, new_mean_q16, new_var_q16)` | `si32_error_t` | Exponentially weighted mean/variance update step in Q16. |
| `si32_sta_mode_from_histogram_f(hist, bin_count, result)` | `si32_error_t` | Find the modal bin index from a histogram. |
| `si32_sta_cusum_step_f(acc, sample, target, slack, result)` | `si32_error_t` | CUSUM (Cumulative Sum) change-detection step. |
| `si32_sta_threshold_crossed_f(prev, curr, threshold)` | `si32_bool_t` | Detect a level crossing (rising or falling through a threshold). |
| `si32_sta_histogram_bucket_f(value, min_val, bucket_width, bucket_count, result)` | `si32_error_t` | Map a value to a histogram bucket index. |

---

## Watchdog, Freshness, and Data Supervision -- `si32/si32_supervision.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_sup_watchdog_window_ok_f(elapsed, min_ticks, max_ticks)` | `si32_bool_t` | Test whether elapsed watchdog time lies within an allowed service window. |
| `si32_sup_watchdog_trigger_due_f(elapsed, max_ticks)` | `si32_bool_t` | Test whether a watchdog trigger is due. |
| `si32_sup_heartbeat_missed_f(now, last_seen, timeout)` | `si32_bool_t` | Test whether a heartbeat has been missed. |
| `si32_sup_heartbeat_window_ok_f(interval, min_interval, max_interval)` | `si32_bool_t` | Test whether a heartbeat interval falls inside an expected window. |
| `si32_sup_sequence_counter_next_f(counter, modulus, result)` | `si32_error_t` | Advance a modular sequence counter by one step. |
| `si32_sup_sequence_counter_delta_f(previous, current, modulus, result)` | `si32_error_t` | Compute forward modular delta between two sequence counters. |
| `si32_sup_sequence_counter_valid_f(previous, current, modulus, max_skip)` | `si32_bool_t` | Test whether a sequence-counter transition is valid under a skip limit. |
| `si32_sup_stale_data_f(now, sample_time, max_age)` | `si32_bool_t` | Test whether data has become stale relative to a timestamp. |
| `si32_sup_stuck_signal_step_f(previous, current, deadband, same_count, threshold, result)` | `si32_error_t` | Update a stuck-signal detector using deadband and persistence threshold. |
| `si32_sup_glitch_filter_step_f(sample, accepted, tolerance, stable_count, required_count, result)` | `si32_error_t` | Update a glitch filter with tolerance and stability counter. |
| `si32_sup_debounce_ticks_step_f(input_active, on_ticks, off_ticks, counter, state)` | `si32_error_t` | Time-based debounce step with separate on/off persistence windows. |
| `si32_sup_monoflop_step_f(trigger, hold_ticks, counter, output)` | `si32_error_t` | Monoflop / one-shot timer step. |
| `si32_sup_trip_counter_step_f(counter, event, clear, limit, result)` | `si32_error_t` | Update a trip counter with event and explicit clear control. |
| `si32_sup_data_loss_ratio_q16_f(received, expected, result_q16)` | `si32_error_t` | Compute data-loss ratio in Q16: (expected - received) * 65536 / expected, clamped to [INT32_MIN, INT32_MAX]; negative result when received > expected. |
| `si32_sup_hysteresis_step_f(input, state, lo, hi, result)` | `si32_error_t` | Dual-threshold hysteresis comparator step. |
| `si32_sup_window_comparator_f(value, lo, hi)` | `si32_bool_t` | Test whether a value lies within the inclusive [lo, hi] window; returns SI32_TRUE if lo <= value <= hi. |
| `si32_sup_rate_plausibility_f(prev, curr, max_change)` | `si32_bool_t` | Physical-model plausibility check -- reject a value that changed too fast. |
| `si32_sup_nmr_vote_f(values, count, tolerance, result)` | `si32_error_t` | Generalized N-Modular Redundancy majority vote with tolerance. |

---

## Time and Counters -- `si32/si32_time.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_tim_tick_after_f(left, right)` | `si32_bool_t` | Wrap-safe comparison for modular counters: `left` is after `right`. |
| `si32_tim_tick_before_f(left, right)` | `si32_bool_t` | Wrap-safe comparison for modular counters: `left` is before `right`. |
| `si32_tim_tick_elapsed_f(start, end, result)` | `si32_error_t` | Wrap-safe elapsed ticks from `start` to `end`. |
| `si32_tim_deadline_reached_f(now, deadline)` | `si32_bool_t` | Check whether a deadline has been reached under wraparound arithmetic. |
| `si32_tim_periodic_next_f(now, period, result)` | `si32_error_t` | Compute the next periodic deadline. |
| `si32_tim_align_period_floor_f(tick, period, result)` | `si32_error_t` | Align a tick down to the previous period boundary; returns `SI32_ERROR_OVERFLOW` when floor result is below INT32_MIN. |
| `si32_tim_align_period_ceil_f(tick, period, result)` | `si32_error_t` | Align a tick up to the next period boundary; returns `SI32_ERROR_OVERFLOW` when aligned result exceeds INT32_MAX. |
| `si32_tim_phase_accumulate_f(phase, increment, modulus, result)` | `si32_error_t` | Advance a modular phase accumulator. |
| `si32_tim_timer_remaining_f(now, deadline, result)` | `si32_error_t` | Remaining time until a deadline. |
| `si32_tim_monotonic_interval_valid_f(start, end, max_span)` | `si32_bool_t` | Validate that an interval length stays within an allowed span. |
| `si32_tim_tick_distance_signed_f(a, b, result)` | `si32_error_t` | Compute signed modular distance from @p a to @p b. |
| `si32_tim_tick_within_window_f(value, start, width)` | `si32_bool_t` | Test whether a modular tick value falls within a forward window. |
| `si32_tim_deadline_window_ok_f(now, earliest, latest)` | `si32_bool_t` | Test whether @p now lies inside an allowed deadline window. |
| `si32_tim_period_phase_f(now, period, result)` | `si32_error_t` | Compute current phase within a period. |
| `si32_tim_timeout_extend_f(deadline, extension, result)` | `si32_error_t` | Extend a timeout/deadline by a positive amount. |
| `si32_tim_timeout_shrink_f(deadline, reduction, result)` | `si32_error_t` | Shrink a timeout/deadline by a positive amount. |
| `si32_tim_rate_hz_q16_f(tick_freq_hz, period_ticks, result_q16)` | `si32_error_t` | Compute a frequency in Q16 Hz from a period measured in ticks; returns `SI32_ERROR_DIVIDE_BY_ZERO` for period_ticks == 0, `SI32_ERROR_DOMAIN` for period_ticks < 0 or tick_freq_hz <= 0. |
| `si32_tim_format_ms_f(total_ms, days, hours, minutes, seconds, millis)` | `si32_error_t` | Decompose elapsed milliseconds into wall-clock fields (d/h/m/s/ms). |
| `si32_tim_jitter_window_ok_f(actual_tick, expected, early_jitter, late_jitter)` | `si32_bool_t` | Test whether a tick falls within a jitter-bounded arrival window. |
| `si32_tim_elapsed_since_f(now, reference, result)` | `si32_error_t` | Compute the elapsed time since a reference timestamp clamped to [INT32_MIN, INT32_MAX] via 64-bit widening. |
| `si32_tim_next_aligned_f(now, period, phase, result)` | `si32_error_t` | Compute the next periodic tick aligned to a grid offset with phase. |

---

## Triple Modular Redundancy (SEU-Hardened Storage) -- `si32/si32_tmr.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_tmr_encode_bit_f(bit)` | `si32_t` | Encode a single bit value into a bit-packed TMR word. |
| `si32_tmr_decode_bit_f(word)` | `si32_bit_t` | Decode a TMR bit word by majority vote. |
| `si32_tmr_encode_nibble_f(nibble, result)` | `si32_error_t` | Encode a 4-bit nibble into a bit-packed TMR word. |
| `si32_tmr_decode_nibble_f(word, result)` | `si32_error_t` | Decode a TMR nibble word by bit-wise majority vote. |
| `si32_tmr_scrub_bit_f(word, result)` | `si32_error_t` | Scrub a TMR word by rewriting it from the majority-vote result. |
| `si32_tmr_scrub_nibble_f(word, result)` | `si32_error_t` | Scrub a TMR nibble word by rewriting it from the majority-vote result. |
| `si32_tmr_has_disagreement_f(word)` | `si32_bool_t` | Detect whether any copy disagreement exists in a TMR bit word. |
| `si32_tmr_upset_count_f(word)` | `si32_t` | Count the number of disagreeing bit positions in a TMR bit word. |
| `si32_tmr_nibble_disagreement_f(word)` | `si32_bool_t` | Detect any copy disagreement in a TMR nibble word. |
| `si32_tmr_compare_bits_f(word_a, word_b)` | `si32_bool_t` | Compare two TMR bit words by majority vote for equality. |
| `si32_tmr_encode_byte_f(byte, lo_result, hi_result)` | `si32_error_t` | Encode an 8-bit byte as two TMR nibble words. |
| `si32_tmr_decode_byte_f(lo_word, hi_word, result)` | `si32_error_t` | Decode an 8-bit byte from two TMR nibble words by majority vote. |

---

## Units and Calibration -- `si32/si32_units.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_uni_ppm_scale_f(value, ppm, result)` | `si32_error_t` | Scale a value by parts-per-million. |
| `si32_uni_ppb_scale_f(value, ppb, result)` | `si32_error_t` | Scale a value by parts-per-billion. |
| `si32_uni_bps_scale_f(value, bps, result)` | `si32_error_t` | Scale a value by basis points. |
| `si32_uni_scale_pow10_f(value, exponent, result)` | `si32_error_t` | Scale a value by a power of ten. |
| `si32_uni_scale_pow2_f(value, exponent, result)` | `si32_error_t` | Scale a value by a power of two. |
| `si32_uni_calibrate_linear_f(raw, gain_q16, offset, result)` | `si32_error_t` | Apply gain/offset linear calibration. |
| `si32_uni_calibrate_two_point_q16_f(raw, raw0, phys0_q16, raw1, phys1_q16, result_q16)` | `si32_error_t` | Two-point calibration in Q16. |
| `si32_uni_calibrate_piecewise_f(raw_points, phys_points, count, raw, result)` | `si32_error_t` | Piecewise calibration over tabulated breakpoints. |
| `si32_uni_rate_of_change_ok_f(previous, current, limit)` | `si32_bool_t` | Check a rate-of-change plausibility bound. |
| `si32_uni_plausibility_window_f(value, minimum, maximum, tolerance)` | `si32_bool_t` | Plausibility check with tolerance margin. |
| `si32_uni_percent_to_q16_f(percent, result_q16)` | `si32_error_t` | Convert integer percent to Q16 fractional form. |
| `si32_uni_q16_to_percent_f(value_q16, result)` | `si32_error_t` | Convert a Q16 fraction to integer percent. |
| `si32_uni_kmh_to_mmps_f(speed_kmh, result)` | `si32_error_t` | Convert kilometres per hour to millimetres per second. |
| `si32_uni_mmps_to_kmh_q16_f(speed_mmps, result_q16)` | `si32_error_t` | Convert millimetres per second to kilometres per hour in Q16. |
| `si32_uni_rpm_to_q16_rad_per_s_f(rpm, result_q16)` | `si32_error_t` | Convert revolutions per minute to radians per second in Q16. |
| `si32_uni_q16_rad_per_s_to_rpm_f(omega_q16, result)` | `si32_error_t` | Convert angular speed in Q16 rad/s to integer RPM. |
| `si32_uni_celsius_to_kelvin_checked_f(celsius, result)` | `si32_error_t` | Convert degrees Celsius to Kelvin with range checking. |
| `si32_uni_kelvin_to_celsius_checked_f(kelvin, result)` | `si32_error_t` | Convert Kelvin to degrees Celsius with range checking. |
| `si32_uni_ms_to_hz_q16_f(period_ms, result_q16)` | `si32_error_t` | Convert a period in milliseconds to frequency in Hz, Q16. |
| `si32_uni_hz_to_period_us_f(freq_hz, result)` | `si32_error_t` | Convert frequency in hertz to period in microseconds. |
| `si32_uni_mg_to_q16_ms2_f(mg, result_q16)` | `si32_error_t` | Convert acceleration in milli-g to m/s^2 in Q16. |
| `si32_uni_q16_ms2_to_mg_f(accel_q16, result)` | `si32_error_t` | Convert acceleration in Q16 m/s^2 to milli-g. |
| `si32_uni_pa_to_mbar_f(value_pa, result)` | `si32_error_t` | Convert Pascals to millibars (1 mbar = 100 Pa). |
| `si32_uni_mbar_to_pa_f(value_mbar, result)` | `si32_error_t` | Convert millibars to Pascals with overflow detection. |
| `si32_uni_mph_to_mmps_f(speed_mph, result)` | `si32_error_t` | Convert miles per hour to millimetres per second (~1609 mm/s per mph). |
| `si32_uni_celsius_to_fahrenheit_f(celsius_c100, result)` | `si32_error_t` | Convert temperature from 0.01 degC to 0.01 degF. |
| `si32_uni_fahrenheit_to_celsius_f(fahrenheit_f100, result)` | `si32_error_t` | Convert temperature from 0.01 degF to 0.01 degC. |

---

## Computer Vision -- `si32/si32_vision.h`

| Function | Returns | Description |
| ---------- | --------- | ------------- |
| `si32_vis_ycbcr_to_argb_f(y, cb, cr)` | `si32_t` | Convert YCbCr to ARGB packed color. |
| `si32_vis_argb_to_y_f(argb)` | `si32_t` | Extract luminance Y from packed ARGB. |
| `si32_vis_argb_to_sv_f(argb, saturation, value)` | `si32_error_t` | Extract HSV saturation and value from packed ARGB. |
| `si32_vis_sobel_x_f(tl, ml, bl, tr, mr, br)` | `si32_t` | Sobel horizontal gradient (3*3 kernel). |
| `si32_vis_sobel_y_f(tl, tc, tr, bl, bc, br)` | `si32_t` | Sobel vertical gradient (3*3 kernel). |
| `si32_vis_gradient_mag_sq_f(gx, gy)` | `si32_t` | Gradient magnitude squared: `Gx^2 + Gy^2`. |
| `si32_vis_laplacian_f(top, left, center, right, bottom)` | `si32_t` | Laplacian response for a 3*3 cross kernel. |
| `si32_vis_box_filter_step_f(sum, add_col, remove_col, result)` | `si32_error_t` | Box filter sliding-window step. |
| `si32_vis_bilinear_interp_f(tl, tr, bl, br, tx_q16, ty_q16, result)` | `si32_error_t` | Bilinear interpolation of four neighboring pixel values. |
| `si32_vis_census_bit_f(center, neighbor)` | `si32_bool_t` | Census transform comparison: 1 if `neighbor < center`. |
| `si32_vis_lbp_bit_f(center, neighbor)` | `si32_bool_t` | LBP bit: 1 if `neighbor >= center`. |
| `si32_vis_harris_measure_f(ixx, ixy, iyy, k_q16, result)` | `si32_error_t` | Harris corner measure: `R = det(M) - k * trace(M)^2`. |
| `si32_vis_fast_pixel_class_f(center, pixel, threshold)` | `si32_t` | FAST corner detector pixel classification (+1, -1, or 0). |
| `si32_vis_sad_step_f(acc, a, b, result)` | `si32_error_t` | Sum of Absolute Differences accumulation step. |
| `si32_vis_ssd_step_f(acc, a, b, result)` | `si32_error_t` | Sum of Squared Differences accumulation step. |
| `si32_vis_ncc_step_f(acc, a, b, result)` | `si32_error_t` | Normalized Cross-Correlation numerator accumulation step. |
| `si32_vis_histogram_increment_f(hist, index)` | `si32_error_t` | Increment a histogram bin (256-element flat array). |
| `si32_vis_otsu_step_f(t, hist_val, total_pixels, total_intensity, w0, w1, variance_q16)` | `si32_error_t` | Otsu inter-class variance step for threshold `t`. |
| `si32_vis_uf_find_f(parent, len, x, root)` | `si32_error_t` | Union-Find find with path compression (connected components). |
| `si32_vis_uf_union_f(parent, rank, len, x, y)` | `si32_error_t` | Union-Find union by rank. |
| `si32_vis_ssim_luminance_q16_f(mu_x, mu_y, c1_q16, result)` | `si32_error_t` | SSIM luminance component in Q16. |
| `si32_vis_ssim_contrast_q16_f(sig_x, sig_y, sig_xy, c2_q16, c3_q16, result)` | `si32_error_t` | SSIM contrast-structure component in Q16. |
| `si32_vis_scharr_x_f(tl, tc, tr, ml, mr, bl, bc, br)` | `si32_t` | Scharr horizontal gradient (3*3 kernel). |
| `si32_vis_scharr_y_f(tl, tc, tr, bl, bc, br)` | `si32_t` | Scharr vertical gradient. |
| `si32_vis_prewitt_x_f(tl, tc, tr, ml, mr, bl, bc, br)` | `si32_t` | Prewitt horizontal gradient. |
| `si32_vis_prewitt_y_f(tl, tc, tr, bl, bc, br)` | `si32_t` | Prewitt vertical gradient. |
| `si32_vis_erosion_step_f(center, n0, n1, n2, n3)` | `si32_t` | 4-connected morphological erosion: `min(center, n0..n3)`. |
| `si32_vis_dilation_step_f(center, n0, n1, n2, n3)` | `si32_t` | 4-connected morphological dilation: `max(center, n0..n3)`. |
| `si32_vis_integral_image_step_f(above, left, above_left, current, result)` | `si32_error_t` | Integral image (summed area table) update step. |
| `si32_vis_nms_1d_f(prev, curr, next)` | `si32_bool_t` | 1D non-maximum suppression: true if `curr > prev && curr > next`. |
| `si32_vis_argb_to_hsv_h_f(argb, result)` | `si32_error_t` | Extract HSV hue from ARGB (0-360 scaled). |
| `si32_vis_adaptive_threshold_step_f(pixel, local_mean, c)` | `si32_t` | Adaptive thresholding: 255 if `pixel > local_mean - c`, else 0. |
| `si32_vis_nms_3x3_f(window9, result)` | `si32_error_t` | 3*3 non-maximum suppression decision. |
| `si32_vis_edge_direction_bin_f(gx, gy, result)` | `si32_error_t` | Quantize an edge direction into a small orientation bin. |
| `si32_vis_canny_threshold_pair_f(magnitude, low, high, result)` | `si32_error_t` | Classify a Canny threshold state from magnitude and dual thresholds. |
| `si32_vis_hough_rho_q16_f(x, y, theta_q16, result_q16)` | `si32_error_t` | Compute Hough-transform rho coordinate in Q16. |
| `si32_vis_pyramid_down2_step_f(a, b, c, d, result)` | `si32_error_t` | 2x downsampling step over a 2x2 block. |
| `si32_vis_integral_box_sum_f(tl, tr, bl, br, result)` | `si32_error_t` | Compute integral-image box sum from corner samples. |
| `si32_vis_connected_component_bbox_step_f(x, y, min_x, min_y, max_x, max_y)` | `si32_error_t` | Expand a connected-component bounding box with one pixel coordinate. |
| `si32_vis_connected_component_area_step_f(area, pixel_on, result)` | `si32_error_t` | Increment connected-component area when a pixel is set. |
| `si32_vis_color_threshold_hsv_f(argb, h_min, h_max, s_min, v_min)` | `si32_bool_t` | Threshold an ARGB color directly in HSV space. |
| `si32_vis_lbp_code8_f(center, n0, n1, n2, n3, n4, n5, n6, n7)` | `si32_t` | Compute 8-neighbor LBP code from a center pixel. |

---

## Windowed Watchdog Arithmetic and Challenge-Response -- `si32/si32_watchdog.h`

| Function | Returns | Description |
| --- | --- | --- |
| `si32_wdg_window_open_f(last_service, period, open_fraction_q16, result)` | `si32_error_t` | Compute the tick at which the watchdog service window opens. |
| `si32_wdg_window_close_f(last_service, period, result)` | `si32_error_t` | Compute the tick at which the watchdog service window closes. |
| `si32_wdg_in_window_f(now, window_open, window_close)` | `si32_bool_t` | Test whether a proposed service tick is inside the valid window. |
| `si32_wdg_double_service_f(now, last_service, min_interval)` | `si32_bool_t` | Detect a double-service attempt (serviced too early after the last service). |
| `si32_wdg_missed_service_f(now, window_close)` | `si32_bool_t` | Detect a missed-service condition (window has already closed). |
| `si32_wdg_prescaler_f(timeout_ticks, clock_hz, max_reload, prescaler, reload)` | `si32_error_t` | Compute a hardware watchdog prescaler for a desired timeout. |
| `si32_wdg_token_f(seed, counter, result)` | `si32_error_t` | Generate a watchdog challenge-response token from seed and counter. |
| `si32_wdg_token_ok_f(seed, counter, received)` | `si32_bool_t` | Verify a received challenge-response token. |
| `si32_wdg_miss_step_f(serviced, miss_count, max_misses, tripped)` | `si32_error_t` | Count consecutive missed watchdog services and trip at threshold. |
| `si32_wdg_expiry_margin_f(now, deadline, result)` | `si32_error_t` | Compute remaining ticks before watchdog deadline expiry (may be negative). |
| `si32_wdg_jitter_ok_f(actual_period, nominal_period, tolerance)` | `si32_bool_t` | Test whether kick-period jitter lies within an allowed tolerance. |
| `si32_wdg_reset_cause_valid_f(cause_mask, expected_causes)` | `si32_bool_t` | Validate post-reset cause register: cause_mask must be a subset of expected_causes. |
| `si32_wdg_service_count_step_f(count, serviced, threshold, tripped)` | `si32_error_t` | Track consecutive serviced windows; trip when threshold is reached. |
| `si32_wdg_recovery_timeout_f(reset_count, base_timeout, max_timeout, result)` | `si32_error_t` | Compute a capped exponential reset-escalation timeout; returns `SI32_ERROR_INVALID_ARGUMENT` when `reset_count < 0`, `base_timeout <= 0`, or `max_timeout < base_timeout`. |

---

