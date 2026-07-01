@page ttm_page Test Traceability Matrix
# Test Traceability Matrix -- libsi32

## Purpose

Bidirectional traceability between requirements and test cases,
as required by DO-178C Sec.6.4.2 and ISO 26262-6 Sec.9.4.3.

## Requirement Categories

| ID Pattern | Category | Verification |
| ---------- | -------- | ------------ |
| XXX_001 | Correct computation | Nominal tests |
| XXX_002 | NULL pointer rejection | NULL pointer test per param |
| XXX_003 | Overflow/error detection | Overflow/error tests |
| XXX_004 | Boundary value correctness | Boundary value tests |

### Classification Keywords

Test functions are classified by naming keywords:

| Category | Keywords in test name |
| -------- | -------------------- |
| XXX_002 | `_null_`, `_neg_null` |
| XXX_003 | `_overflow_`, `_error_`, `_zero_`, `_invalid_`, `_domain_`, `_neg_`, `_divzero` |
| XXX_004 | `_boundary_`, `_min_`, `_max_`, `_edge_`, `_wrap_`, `_saturat`, `_clamp_`, `_limit_`, `_extreme` |
| XXX_001 | All remaining tests (nominal, computation, coverage) |

### Requirement ID -- Test Prefix Mapping

| Module | Req Prefix | Func Prefix |
| ------ | ---------- | ----------- |
| si32_access | ACC | ACC |
| si32_algorithm | ALG | ALG |
| si32_angle | ANG | ANG |
| si32_arithmetic_checked | CHK | CHK |
| si32_arithmetic_saturating | SAT | SAT |
| si32_arithmetic_wrapping | WRP | WRP |
| si32_array | ARR | ARR |
| si32_bist | BIST | BIST |
| si32_bit_operations | BIT | BIT |
| si32_bitmap | BMP | BMP |
| si32_bitwise | BW | BW |
| si32_buffer | BUF | BUF |
| si32_byte_encoding | BYT | BYT |
| si32_calibrate | CAL | CAL |
| si32_comparison | CMP | CMP |
| si32_comqueue | CQ | CQ |
| si32_constant_time | CT | CT |
| si32_constants | CON | CON |
| si32_control | CTL | CTL |
| si32_convert | CVT | CVT |
| si32_cryptography | CRY | CRY |
| si32_decimal | DEC | DEC |
| si32_diag | DIAG | DIAG |
| si32_dimunits | DU | DU |
| si32_division | DIV | DIV |
| si32_e2e | E2E | E2E |
| si32_embedded | DSP | DSP |
| si32_endian | END | END |
| si32_error_coding | COD | COD |
| si32_eventlog | EVL | EVL |
| si32_fault | FLT | FLT |
| si32_fixed | FIX | FIX |
| si32_fsm | FSM | FSM |
| si32_geometry | GEO | GEO |
| si32_graphics | GFX | GFX |
| si32_health | HLT | HLT |
| si32_integrity | INT | INT |
| si32_interval | IVL | IVL |
| si32_kalman | KF | KF |
| si32_lin | LIN | LIN |
| si32_linalg | LA | LIN |
| si32_math | MTH | MTH |
| si32_misra | MSR | MSR |
| si32_ml | ML | ML |
| si32_multiprecision | MP | MP |
| si32_nav | NAV | NAV |
| si32_network | NET | NET |
| si32_number_theory | NTH | NTH |
| si32_numerics | NUM | NUM |
| si32_physics | PHY | PHY |
| si32_power | PWR | PWR |
| si32_primitives | LOW | LOW |
| si32_protected | PROT | PROT |
| si32_protocol | PRT | PRT |
| si32_pwm | PWM | PWM |
| si32_queue | Q | Q |
| si32_random | RND | RND |
| si32_range | RNG | RNG |
| si32_rational | RAT | RAT |
| si32_redundancy | RED | RED |
| si32_safestate | SS | SS |
| si32_schedule | SCH | SCH |
| si32_secd | SEC | SEC |
| si32_serialization | SER | SER |
| si32_signal | SIG | SIG |
| si32_slew | SLW | SLW |
| si32_space | SPC | SPC |
| si32_stack | STK | STK |
| si32_stats | STA | STA |
| si32_supervision | SUP | SUP |
| si32_time | TIM | TIM |
| si32_tmr | TMR | TMR |
| si32_units | UNI | UNI |
| si32_vision | VIS | VIS |
| si32_watchdog | WDG | WDG |

## Module Traceability

### si32_access

**Test file:** `test_si32_access.c` -- **16 tests**

#### Requirement Coverage -- si32_access

- `ACC_001` -- Correct computation for valid inputs
  - `test_acc_capable`, `test_acc_escalation_allowed`, `test_acc_lockstep_check`
  - `test_acc_mode_allowed`, `test_acc_privilege_ok`, `test_acc_session_valid`
  - `test_acc_token_consume`, `test_acc_token_replenish`

- `ACC_002` -- NULL pointer rejection
  - `test_acc_token_consume_null`, `test_acc_token_replenish_null`

- `ACC_003` -- Overflow/error detection
  - `test_access_neg_params`

- `ACC_004` -- Boundary value correctness
  - `test_acc_escalation_allowed_edge_wrapped_index`, `test_acc_mode_allowed_edge_wrapped_indices`
  - `test_acc_token_consume_edge_negative_count_rejected`
  - `test_acc_token_replenish_edge_exact_limit_reached`
  - `test_acc_token_replenish_edge_refill_exceeds_capacity`

### si32_algorithm

**Test file:** `test_si32_algorithm.c` -- **89 tests**

#### Requirement Coverage -- si32_algorithm

- `ALG_001` -- Correct computation for valid inputs
  - `test_alg_binary_search_step`, `test_alg_binary_search_step_count_distinct_sorted_et_al_mixed`
  - `test_alg_count_distinct_sorted`, `test_alg_count_ones_range`, `test_alg_count_ones_range_bad`
  - `test_alg_count_ones_range_lo_gt_hi`, `test_alg_coverage`, `test_alg_heap_sift`
  - `test_alg_heap_sift_down_leaf`, `test_alg_heap_sift_down_right_larger`
  - `test_alg_heap_sift_down_swap`, `test_alg_heap_sift_up_index_too_high`
  - `test_alg_heap_sift_up_no_swap`, `test_alg_insertion_sort_step`
  - `test_alg_insertion_sort_step_bv2`, `test_alg_is_palindrome10`
  - `test_alg_is_palindrome10_merge_sorted_step_et_al_mixed`, `test_alg_merge_both_exhausted`
  - `test_alg_merge_left_exhausted`, `test_alg_merge_right_exhausted`
  - `test_alg_merge_right_smaller`, `test_alg_merge_sorted_left_exhausted`
  - `test_alg_merge_sorted_step_basic`, `test_alg_misc_errors`, `test_alg_partition_around_pivot`
  - `test_alg_partition_merge`, `test_alg_reduce_add_bytes`, `test_alg_reduce_xor_bytes`
  - `test_alg_reverse_digits10`, `test_alg_reverse_digits10_negative`
  - `test_alg_reverse_digits_negative`, `test_alg_rotate_left_array`, `test_alg_search_sort_ops`
  - `test_alg_sequence_arith`, `test_alg_sequence_errors`, `test_alg_sequence_geom`
  - `test_alg_signum`, `test_alg_sort3`, `test_alg_sort3_already_sorted`, `test_alg_sort3_bv2`
  - `test_alg_sort3_partial_order`, `test_alg_sort3_reverse`, `test_alg_sort3_swap`
  - `test_alg_sort3_unsorted`, `test_alg_sort4`, `test_alg_sort4_already_sorted`
  - `test_alg_sort4_reverse`, `test_alg_sort5`, `test_alg_sort5_bv2`, `test_alg_sort5_reverse`
  - `test_single_line_paths`

- `ALG_002` -- NULL pointer rejection
  - `test_alg_merge_sorted_step_null`, `test_alg_merge_sorted_step_null_bv2`
  - `test_alg_merge_sorted_step_null_ov`, `test_alg_merge_sorted_step_null_ri`
  - `test_alg_sort3_null_c`, `test_alg_sort4_null`, `test_alg_sort4_null_b`, `test_alg_sort4_null_c`
  - `test_alg_sort4_null_d`, `test_alg_sort5_null`, `test_alg_sort5_null_b`, `test_alg_sort5_null_c`
  - `test_alg_sort5_null_d`, `test_alg_sort5_null_e`, `test_alg_sort_null`

- `ALG_003` -- Overflow/error detection
  - `test_alg_binary_search_step_choose_min_bits_et_al_overflow`, `test_alg_choose_min_bits_zero`
  - `test_alg_count_distinct_zero`, `test_alg_error_paths`, `test_alg_heap_sift_down_invalid`
  - `test_alg_heap_sift_down_neg_index`, `test_alg_heap_sift_up_neg_index`
  - `test_alg_heap_sift_up_zero_length`, `test_alg_partition_zero`, `test_alg_reverse_digits10_neg`
  - `test_alg_reverse_digits_neg`, `test_alg_seq_arith_overflow`, `test_alg_seq_geom_overflow`
  - `test_alg_sequence_arith_neg_overflow`, `test_alg_sequence_arith_overflow`
  - `test_alg_sequence_geom_neg_overflow`, `test_alg_sequence_geom_overflow`

- `ALG_004` -- Boundary value correctness
  - `test_alg_binary_search_step_choose_min_bits_et_al_mixed`, `test_alg_choose_min_bits`
  - `test_alg_choose_min_bits_one`, `test_alg_reduce_min_max_bytes`
  - `test_alg_reduce_xor_bytes_edge_int_min_exact`, `test_algorithm_incremental_edge_wave`

### si32_angle

**Test file:** `test_si32_angle.c` -- **20 tests**

#### Requirement Coverage -- si32_angle

- `ANG_001` -- Correct computation for valid inputs
  - `test_ang_add`, `test_ang_diff_magnitude`, `test_ang_lerp`
  - `test_ang_lerp_normalize_sector_within_arc_mixed`, `test_ang_mean`, `test_ang_normalize`
  - `test_ang_normalize_positive`, `test_ang_sector`, `test_ang_shortest_distance`
  - `test_ang_velocity_step`, `test_ang_within_arc`, `test_ang_within_tolerance`

- `ANG_002` -- NULL pointer rejection
  - `test_ang_null_result`

- `ANG_003` -- Overflow/error detection
  - `test_ang_invalid_period`

- `ANG_004` -- Boundary value correctness
  - `test_ang_lerp_edge_wrap_midpoint_exact`, `test_ang_normalize_wrap`
  - `test_ang_sector_edge_negative_wrap_exact`, `test_ang_shortest_distance_wrap`
  - `test_ang_within_tolerance_wrap`, `test_angle_incremental_edge_wave`

### si32_arithmetic_checked

**Test file:** `test_si32_arithmetic_checked.c` -- **154 tests**

#### Requirement Coverage -- si32_arithmetic_checked

- `CHK_001` -- Correct computation for valid inputs
  - `test_chk_abs_negative`, `test_chk_abs_overflows_false`, `test_chk_abs_overflows_true`
  - `test_chk_abs_positive`, `test_chk_add3_nominal`, `test_chk_add3_overflows_basic`
  - `test_chk_add3_overflows_negative`, `test_chk_add3_overflows_positive`, `test_chk_add4_basic`
  - `test_chk_add4_cube_diff_of_squares_fma_overflows_mixed`, `test_chk_add_nominal_mixed`
  - `test_chk_add_nominal_negative`, `test_chk_add_nominal_positive`, `test_chk_add_overflows_false`
  - `test_chk_add_overflows_true`, `test_chk_cube_nominal`, `test_chk_decr_nominal`
  - `test_chk_decr_overflows_false`, `test_chk_decr_overflows_true`
  - `test_chk_diff_of_squares_basic`, `test_chk_div_by_one`, `test_chk_div_negative_dividend`
  - `test_chk_div_negative_divisor`, `test_chk_div_nominal`, `test_chk_div_overflows_false`
  - `test_chk_div_overflows_true`, `test_chk_fma_nominal`, `test_chk_fma_overflows_negative`
  - `test_chk_incr_nominal`, `test_chk_incr_overflows_false`, `test_chk_incr_overflows_true`
  - `test_chk_mac_nominal`, `test_chk_mod_exact_division`, `test_chk_mod_negative_dividend`
  - `test_chk_mod_nominal`, `test_chk_mul_both_negative`, `test_chk_mul_by_one`
  - `test_chk_mul_negative`, `test_chk_mul_nominal`, `test_chk_mul_overflows_64_basic`
  - `test_chk_mul_overflows_false`, `test_chk_mul_overflows_true`, `test_chk_mul_safe_large`
  - `test_chk_mulhi_large`, `test_chk_mulhi_small`, `test_chk_pow_base_one`
  - `test_chk_pow_negative_base_even_exp`, `test_chk_pow_negative_base_odd_exp`
  - `test_chk_pow_negative_exponent`, `test_chk_pow_nominal`, `test_chk_pow_one_exp`
  - `test_chk_pow_overflows_basic`, `test_chk_pow_overflows_negative`
  - `test_chk_pow_overflows_negative_first`, `test_chk_shl_overflows_basic`
  - `test_chk_square_nominal`, `test_chk_sub3_basic`, `test_chk_sub_nominal`
  - `test_chk_sub_nominal_negative_result`, `test_chk_sub_overflows_false`
  - `test_chk_sub_overflows_true`, `test_chk_sumsq3_basic`, `test_chk_widening_mul_large`
  - `test_chk_widening_mul_nominal`, `test_chkma_overflows_basic`

- `CHK_002` -- NULL pointer rejection
  - `test_chk_abs_null_result`, `test_chk_add3_null_result`, `test_chk_add4_null`
  - `test_chk_add_null_result`, `test_chk_cube_null_result`, `test_chk_decr_null_result`
  - `test_chk_diff_of_squares_null`, `test_chk_div_null_result`, `test_chk_fma_null_result`
  - `test_chk_incr_null_result`, `test_chk_mac_null_result`, `test_chk_mod_null_result`
  - `test_chk_mul_null_result`, `test_chk_neg_null_result`, `test_chk_pow_null_result`
  - `test_chk_square_null_result`, `test_chk_sub3_null`, `test_chk_sub_null_result`
  - `test_chk_sumsq3_null`, `test_chk_widening_mul_null_hi`, `test_chk_widening_mul_null_lo`

- `CHK_003` -- Overflow/error detection
  - `test_chk_abs_overflow_min`, `test_chk_abs_zero`, `test_chk_add3_negative_overflow`
  - `test_chk_add3_negative_overflow_all_negative`, `test_chk_add3_overflow`
  - `test_chk_add4_negative_overflow`, `test_chk_add_boundary_max_plus_zero`
  - `test_chk_add_boundary_min_plus_zero`, `test_chk_add_overflow_max_plus_max`
  - `test_chk_add_overflow_min_plus_min`, `test_chk_add_overflow_negative`
  - `test_chk_add_overflow_positive`, `test_chk_add_zero`, `test_chk_cube_negative_overflow`
  - `test_chk_cube_overflow`, `test_chk_decr_overflow`
  - `test_chk_diff_of_squares_edge_positive_overflow`, `test_chk_diff_of_squares_negative_overflow`
  - `test_chk_div_by_zero`, `test_chk_div_overflow_min_by_neg1`
  - `test_chk_div_truncates_toward_zero`, `test_chk_div_zero_dividend`
  - `test_chk_fma_negative_overflow`, `test_chk_fma_negative_overflow_via_c`
  - `test_chk_fma_overflow`, `test_chk_incr_overflow`, `test_chk_mac_overflow`
  - `test_chk_mod_by_zero`, `test_chk_mod_overflow_min_mod_neg1`, `test_chk_mul_by_zero`
  - `test_chk_mul_overflow_boundary`, `test_chk_mul_overflow_min_times_neg1`
  - `test_chk_mul_overflow_negative`, `test_chk_mul_overflow_positive`, `test_chk_neg_max`
  - `test_chk_neg_negative`, `test_chk_neg_nominal`, `test_chk_neg_overflow_min`
  - `test_chk_neg_overflows_false`, `test_chk_neg_overflows_true`, `test_chk_neg_zero`
  - `test_chk_pow_base_zero`, `test_chk_pow_overflow`, `test_chk_pow_zero_exp`
  - `test_chk_square_overflow`, `test_chk_sub3_negative_overflow`, `test_chk_sub3_positive_overflow`
  - `test_chk_sub_overflow_negative`, `test_chk_sub_overflow_positive`, `test_chk_sub_zero`
  - `test_chk_sumsq3_overflow_second_term`, `test_chk_sumsq3_overflow_third_term`

- `CHK_004` -- Boundary value correctness
  - `test_chk_add_boundary_min_plus_max`, `test_chk_diff_of_squares_edge_equal_magnitude`
  - `test_chk_div_edge_both_negative`, `test_chk_div_edge_min_by_min`, `test_chk_div_min_by_one`
  - `test_chk_mod_edge_both_negative`, `test_chk_mod_edge_negative_divisor`
  - `test_chk_mul_overflows_64_edge_extremes_false`, `test_chk_mulhi_edge_negative_product`
  - `test_chk_pow_edge_negative_two_pow_31`, `test_chk_pow_edge_two_pow_30`
  - `test_chk_pow_overflows_edge_negative_exponent_false`, `test_chk_shl_overflows_edge_boundaries`
  - `test_chk_sub_boundary_max_sub_min`, `test_chk_sub_boundary_min_sub_max`
  - `test_chk_widening_mul_edge_negative_sign_extension`

### si32_arithmetic_saturating

**Test file:** `test_si32_arithmetic_saturating.c` -- **69 tests**

#### Requirement Coverage -- si32_arithmetic_saturating

- `SAT_001` -- Correct computation for valid inputs
  - `test_sat_abs_nominal`, `test_sat_add3_nominal`, `test_sat_add_nominal`, `test_sat_avg_nominal`
  - `test_sat_decr_nominal`, `test_sat_div_fma_mul_shl_mixed`, `test_sat_div_mac_mul_shl_mixed`
  - `test_sat_div_nominal`, `test_sat_fma_nominal`, `test_sat_incr_nominal`, `test_sat_mac_nominal`
  - `test_sat_mod_nominal`, `test_sat_mul_nominal`, `test_sat_pow_neg1_even`
  - `test_sat_pow_neg1_odd`, `test_sat_pow_negative_exp`, `test_sat_pow_nominal`
  - `test_sat_shl_negative_shift`, `test_sat_shl_nominal`, `test_sat_shr_large_shift`
  - `test_sat_shr_large_shift_bv2`, `test_sat_shr_negative_shift`, `test_sat_shr_nominal`
  - `test_sat_square_nominal`, `test_sat_sub3_nominal`, `test_sat_sub_nominal`
  - `test_sat_weighted_add_nominal`

- `SAT_002` -- NULL pointer rejection
  - `test_sat_mod_null`

- `SAT_003` -- Overflow/error detection
  - `test_sat_abs_overflow`, `test_sat_div_by_zero`, `test_sat_div_overflow`
  - `test_sat_mod_div_by_zero`, `test_sat_neg_nominal`, `test_sat_neg_overflow`
  - `test_sat_pow_large_overflow`, `test_sat_pow_neg_exp`, `test_sat_shift_overflow`
  - `test_sat_shr_neg_shift`

- `SAT_004` -- Boundary value correctness
  - `test_sat_add3_saturate`, `test_sat_add_boundary`, `test_sat_add_saturate_max`
  - `test_sat_add_saturate_min`, `test_sat_avg_boundary`, `test_sat_avg_edge_mixed_extremes`
  - `test_sat_decr_saturate`, `test_sat_div_edge_min_by_min`
  - `test_sat_div_edge_negative_divisor_sign`, `test_sat_div_min_neg1`, `test_sat_div_min_pos`
  - `test_sat_fma_saturate`, `test_sat_incr_saturate`, `test_sat_mac_saturate`
  - `test_sat_mod_edge_negative_divisor_sign`, `test_sat_mod_min_neg1`, `test_sat_mod_min_neg1_bv2`
  - `test_sat_mod_min_pos`, `test_sat_mul_saturate_max`, `test_sat_mul_saturate_min`
  - `test_sat_pow_negative_clamp_min`, `test_sat_pow_saturate`, `test_sat_shl_saturate`
  - `test_sat_shr_edge_sign_fill_boundary`, `test_sat_shr_min_shift1`, `test_sat_square_saturate`
  - `test_sat_sub3_saturate`, `test_sat_sub_saturate_max`, `test_sat_sub_saturate_min`
  - `test_sat_weighted_add_edge_mixed_extremes`, `test_sat_weighted_add_saturate`

### si32_arithmetic_wrapping

**Test file:** `test_si32_arithmetic_wrapping.c` -- **69 tests**

#### Requirement Coverage -- si32_arithmetic_wrapping

- `WRP_001` -- Correct computation for valid inputs
  - `test_wrp_abs_nominal`, `test_wrp_abs_positive`, `test_wrp_add3_nominal`, `test_wrp_add_nominal`
  - `test_wrp_decr_nominal`, `test_wrp_div_both_negative`, `test_wrp_div_euclid_both_pos`
  - `test_wrp_div_euclid_nominal`, `test_wrp_div_euclid_positive_dividend_negative_divisor`
  - `test_wrp_div_euclid_rem_euclid_mixed`, `test_wrp_div_nominal`, `test_wrp_fma_nominal`
  - `test_wrp_incr_nominal`, `test_wrp_mac_nominal`, `test_wrp_mod_both_negative`
  - `test_wrp_mod_negative_divisor`, `test_wrp_mod_nominal`, `test_wrp_mul_nominal`
  - `test_wrp_pow_nominal`, `test_wrp_rem_euclid_nominal`, `test_wrp_rem_euclid_pos`
  - `test_wrp_rem_euclid_positive_dividend_negative_divisor`, `test_wrp_shl_nominal`
  - `test_wrp_shl_shift_masking_edges`, `test_wrp_square_nominal`, `test_wrp_sub3_nominal`
  - `test_wrp_sub_nominal`

- `WRP_002` -- NULL pointer rejection
  - `test_wrp_div_euclid_null`, `test_wrp_div_null`, `test_wrp_mod_null`, `test_wrp_rem_euclid_null`

- `WRP_003` -- Overflow/error detection
  - `test_wrp_div_by_zero`, `test_wrp_div_euclid_both_neg`, `test_wrp_div_euclid_by_zero`
  - `test_wrp_mod_by_zero`, `test_wrp_neg_nominal`, `test_wrp_neg_wrap`
  - `test_wrp_pow_min_squared_wrap_zero`, `test_wrp_pow_neg_exp`, `test_wrp_pow_neg_exp_bv2`
  - `test_wrp_rem_euclid_by_zero`, `test_wrp_rem_euclid_neg_b`

- `WRP_004` -- Boundary value correctness
  - `test_wrap_shl_mixed`, `test_wrp_abs_wrap`, `test_wrp_add3_wrap`, `test_wrp_add_wrap_negative`
  - `test_wrp_add_wrap_positive`, `test_wrp_decr_wrap`, `test_wrp_div_euclid_min_neg1`
  - `test_wrp_div_euclid_min_pos`, `test_wrp_div_min_neg1`, `test_wrp_div_min_neg1_bv2`
  - `test_wrp_div_min_pos`, `test_wrp_fma_wrap`, `test_wrp_incr_wrap`, `test_wrp_mac_wrap`
  - `test_wrp_mod_min_neg1`, `test_wrp_mod_min_neg1_bv2`, `test_wrp_mod_min_pos`
  - `test_wrp_mul_wrap`, `test_wrp_pow_wrap`, `test_wrp_rem_euclid_min_divisor_edge`
  - `test_wrp_rem_euclid_min_neg1`, `test_wrp_rem_euclid_min_pos`, `test_wrp_shl_wrap`
  - `test_wrp_square_wrap`, `test_wrp_sub3_wrap`, `test_wrp_sub_wrap_negative`
  - `test_wrp_sub_wrap_positive`

### si32_array

**Test file:** `test_si32_array.c` -- **33 tests**

#### Requirement Coverage -- si32_array

- `ARR_001` -- Correct computation for valid inputs
  - `test_arr_adjacent_difference`
  - `test_arr_adjacent_difference_all_in_range_any_of_range_argmax_array_mixed`
  - `test_arr_all_in_range`, `test_arr_any_of_range`, `test_arr_argmin_argmax`
  - `test_arr_argmin_search`, `test_arr_binary_search`, `test_arr_dedup_sorted`, `test_arr_heap`
  - `test_arr_heap_rotate`, `test_arr_heap_sift_left_not_smaller`, `test_arr_lower_bound`
  - `test_arr_merge_dedup`, `test_arr_merge_sorted`, `test_arr_merge_sorted_negative_right_count`
  - `test_arr_prefix_sum`, `test_arr_rotate_left`, `test_arr_run_length_step`
  - `test_arr_sum_array_sat`, `test_arr_upper_bound`, `test_arr_upper_bound_negative_count`

- `ARR_002` -- NULL pointer rejection
  - `test_arr_any_of_range_null_values`, `test_arr_null_checks`, `test_array_null_values`

- `ARR_003` -- Overflow/error detection
  - `test_arr_error_paths`, `test_arr_merge_sorted_neg_count`
  - `test_arr_prefix_sum_negative_overflow`, `test_arr_prefix_sum_overflow`, `test_array_neg_count`

- `ARR_004` -- Boundary value correctness
  - `test_arr_all_in_range_heap_pop_min_heap_push_min_merge_sorted_mixed`, `test_arr_edge_paths`
  - `test_arr_lower_bound_edge_empty_array_exact`, `test_array_incremental_edge_wave`

### si32_bist

**Test file:** `test_si32_bist.c` -- **27 tests**

#### Requirement Coverage -- si32_bist

- `BIST_001` -- Correct computation for valid inputs
  - `test_bist_address_pattern`, `test_bist_canary_check`
  - `test_bist_canary_check_checksum_step_complement_pair_ok_cpu_alu_test_mixed`
  - `test_bist_checksum_step`, `test_bist_complement_pair_ok`, `test_bist_cpu_alu_test`
  - `test_bist_cpu_mul_test`, `test_bist_march_c_checkerboard`, `test_bist_march_c_odd_checkerboard`
  - `test_bist_march_c_pattern`, `test_bist_redundant_copy_ok`, `test_bist_stack_watermark`
  - `test_bist_stack_watermark_full_span`, `test_bist_stack_watermark_remaining`
  - `test_bist_walking_ones`, `test_bist_walking_zeros`

- `BIST_002` -- NULL pointer rejection
  - `test_bist_cpu_tests_null`, `test_bist_march_c_null`, `test_bist_stack_watermark_null`

- `BIST_003` -- Overflow/error detection
  - `test_bist_march_c_pattern_invalid_pass_index`, `test_bist_stack_watermark_zero_count`
  - `test_bist_walking_ones_invalid`

- `BIST_004` -- Boundary value correctness
  - `test_bist_incremental_edge_wave`, `test_bist_march_c_pattern_edge_checkerboard_odd_read_exact`
  - `test_bist_walking_edge`, `test_bist_walking_ones_edge_msb_exact`
  - `test_bist_walking_zeros_edge_msb_clear_exact`

### si32_bit_operations

**Test file:** `test_si32_bit_operations.c` -- **189 tests**

#### Requirement Coverage -- si32_bit_operations

- `BIT_001` -- Correct computation for valid inputs
  - `test_bit_bit_ceil_log2_basic`
  - `test_bit_bit_clear_bit_field_get_get_signed_bit_field_set_mixed`
  - `test_bit_bit_count_in_range_basic`, `test_bit_bit_deposit_basic`
  - `test_bit_bit_deposit_bit_extract_bit_field_clear_bit_field_get_mixed`
  - `test_bit_bit_extract_basic`
  - `test_bit_bit_field_clear_bit_field_toggle_bit_floor_bit_run_length_mixed`
  - `test_bit_bit_propagate_lowest_basic`, `test_bit_bit_reverse_n_basic`
  - `test_bit_bit_run_length_basic`, `test_bit_bit_scatter_basic`, `test_bit_bit_swap_basic`
  - `test_bit_bit_width_basic`, `test_bit_bit_width_negative`, `test_bit_bitield_clear_basic`
  - `test_bit_bitield_set_signed_basic`, `test_bit_bitield_toggle_basic`, `test_bit_bitloor_basic`
  - `test_bit_bitreverse`, `test_bit_blend`, `test_bit_bswap`, `test_bit_ceil_log2`
  - `test_bit_clear`, `test_bit_clear_lowest`, `test_bit_clmul16_basic`, `test_bit_clrsb`
  - `test_bit_count_in_range_hi_gt_31`, `test_bit_count_in_range_hi_too_large`
  - `test_bit_count_in_range_lo_gt_hi`, `test_bit_count_in_range_reversed`
  - `test_bit_count_range_bad`, `test_bit_count_range_full_width`, `test_bit_count_zeros`
  - `test_bit_ctz`, `test_bit_deinterleave_bits_basic`, `test_bit_deposit_extract`
  - `test_bit_extract_signed_out_of_range`, `test_bit_extract_unsigned_out_of_range`
  - `test_bit_field_clear_out_of_range`, `test_bit_field_clear_pos_plus_width`
  - `test_bit_field_clear_pos_too_high`, `test_bit_field_clear_width32`
  - `test_bit_field_clear_width_too_high`, `test_bit_field_get`, `test_bit_field_get_signed`
  - `test_bit_field_get_signed_pos_plus_width`, `test_bit_field_get_signed_pos_too_high`
  - `test_bit_field_get_signed_pos_too_large`, `test_bit_field_get_signed_width32`
  - `test_bit_field_get_signed_width_too_high`, `test_bit_field_get_signed_width_too_large`
  - `test_bit_field_get_width_too_big`, `test_bit_field_set`, `test_bit_field_set_pos_plus_width`
  - `test_bit_field_set_pos_too_high`, `test_bit_field_set_signed_out_of_range`
  - `test_bit_field_set_signed_pos_plus_width`, `test_bit_field_set_signed_width32`
  - `test_bit_field_set_signed_width_too_high`, `test_bit_field_set_width32`
  - `test_bit_field_toggle_out_of_range`, `test_bit_field_toggle_pos_plus_width`
  - `test_bit_field_toggle_pos_too_high`, `test_bit_field_toggle_width32`
  - `test_bit_first_leading_one`, `test_bit_first_trailing_one`, `test_bit_floor`
  - `test_bit_floor_negative`, `test_bit_get`, `test_bit_get_pos_31`, `test_bit_gray_decode_basic`
  - `test_bit_gray_decode_iterative_path`, `test_bit_gray_encode_basic`
  - `test_bit_gray_encode_decode`, `test_bit_guard_condition_matrix`, `test_bit_hamming_distance`
  - `test_bit_has_byte_value_basic`, `test_bit_highest_set_bit_pos`
  - `test_bit_insert_signed_out_of_range`, `test_bit_interleave_bits_basic`
  - `test_bit_interleave_deinterleave`, `test_bit_is_power_of_two`, `test_bit_isolate_lowest`
  - `test_bit_leading_ones`, `test_bit_leading_zeros`, `test_bit_lowest_set_bit_pos`
  - `test_bit_majority3`, `test_bit_mask`, `test_bit_mask_width32`, `test_bit_next_power_of_two`
  - `test_bit_next_set_bit`, `test_bit_next_set_bit_basic`, `test_bit_next_set_pos_gt_31`
  - `test_bit_nibble_reverse`, `test_bit_ops_coverage`, `test_bit_parity`
  - `test_bit_pdep_mask_basic`, `test_bit_pdep_mask_n_too_large`, `test_bit_popcount`
  - `test_bit_prev_set_bit`, `test_bit_prev_set_bit_basic`, `test_bit_replicate`
  - `test_bit_replicate_bad_width`, `test_bit_replicate_non_power_width`
  - `test_bit_replicate_width_32`, `test_bit_replicate_width_too_big`, `test_bit_reverse_n_width32`
  - `test_bit_reverse_n_width_33`, `test_bit_scatter_pos_gt_31`, `test_bit_set`
  - `test_bit_set_lowest_clear`, `test_bit_sign_extend`, `test_bit_sign_extend_full_width`
  - `test_bit_sign_extend_width1`, `test_bit_sign_extend_width_lt_32`, `test_bit_swap`
  - `test_bit_swap_pos1_gt_31`, `test_bit_swap_pos2_gt_31`, `test_bit_toggle`
  - `test_bit_trailing_ones`, `test_bit_transitions`, `test_bit_width`

- `BIT_002` -- NULL pointer rejection
  - `test_bit_bit_ceil_log2_null`, `test_bit_bit_reverse_n_null`, `test_bit_bit_run_length_null`
  - `test_bit_bit_scatter_null`, `test_bit_bit_swap_null`, `test_bit_bit_width_null`
  - `test_bit_bitield_clear_null`, `test_bit_bitield_set_signed_null`
  - `test_bit_bitield_toggle_null`, `test_bit_bitloor_null`, `test_bit_deinterleave_bits_null`
  - `test_bit_interleave_bits_null`, `test_bit_next_set_bit_null`, `test_bit_pdep_mask_null`
  - `test_bit_pdep_mask_null_pos`, `test_bit_prev_set_bit_null`, `test_bit_scatter_null_result`

- `BIT_003` -- Overflow/error detection
  - `test_bit_bit_blend_bit_clear_in_range_bit_deposit_overflow`, `test_bit_count_in_range_neg_lo`
  - `test_bit_error_paths`, `test_bit_extract_zero_mask`, `test_bit_field_clear_pos_invalid`
  - `test_bit_field_clear_pos_neg`, `test_bit_field_clear_pos_width_overflow`
  - `test_bit_field_get_overflow`, `test_bit_field_get_pos_plus_width_overflow`
  - `test_bit_field_get_signed_neg_pos`, `test_bit_field_get_signed_pos_invalid`
  - `test_bit_field_get_signed_width_zero`, `test_bit_field_set_pos_invalid`
  - `test_bit_field_set_signed_overflow`, `test_bit_field_set_signed_pos_invalid`
  - `test_bit_field_set_signed_pos_neg`, `test_bit_field_set_signed_pos_width_overflow`
  - `test_bit_field_toggle_neg_pos`, `test_bit_field_toggle_pos_invalid`
  - `test_bit_field_toggle_pos_width_overflow`, `test_bit_field_toggle_width_zero`
  - `test_bit_first_leading_zero`, `test_bit_first_trailing_zero`, `test_bit_get_pos_invalid`
  - `test_bit_has_zero_byte`, `test_bit_highest_set_zero`, `test_bit_interleave_overflow`
  - `test_bit_interleave_x_invalid`, `test_bit_interleave_y_invalid`, `test_bit_lowest_set_zero`
  - `test_bit_mask_pos_invalid`, `test_bit_next_power_of_two_overflow`
  - `test_bit_next_power_of_two_zero`, `test_bit_next_set_bit_pos_invalid`
  - `test_bit_next_set_neg_pos`, `test_bit_pdep_invalid_pos`, `test_bit_pdep_pos_invalid`
  - `test_bit_prev_set_neg_pos`, `test_bit_replicate_width_zero`, `test_bit_replicate_zero_width`
  - `test_bit_reverse_n_invalid`, `test_bit_reverse_n_zero`, `test_bit_run_length_invalid_pos`
  - `test_bit_sign_extend_zero_width`, `test_bit_swap_pos1_invalid`, `test_bit_swap_pos1_neg`
  - `test_bit_swap_pos2_invalid`, `test_bit_width_zero`

- `BIT_004` -- Boundary value correctness
  - `test_bit_leading_ones_edge_top_half_exact`, `test_bit_operations_incremental_edge_wave`

### si32_bitmap

**Test file:** `test_si32_bitmap.c` -- **67 tests**

#### Requirement Coverage -- si32_bitmap

- `BMP_001` -- Correct computation for valid inputs
  - `test_bmp_all`, `test_bmp_all_find_next_clear_find_next_set_rank1_mixed`, `test_bmp_all_partial`
  - `test_bmp_any_none`, `test_bmp_clear_range_find_next_clear_find_next_set_flip_mixed`
  - `test_bmp_find_first`, `test_bmp_find_first_clear`, `test_bmp_find_first_clear_last_bit`
  - `test_bmp_find_first_clear_multi_clear_bits`, `test_bmp_find_first_clear_none`
  - `test_bmp_find_first_clear_second_word`, `test_bmp_find_first_clear_word1`
  - `test_bmp_find_first_set`, `test_bmp_find_first_set_high_bit`
  - `test_bmp_find_first_set_multi_bit_word`, `test_bmp_find_first_set_none`
  - `test_bmp_find_first_set_second_word`, `test_bmp_find_first_set_word1`, `test_bmp_find_next`
  - `test_bmp_find_next_clear_far`, `test_bmp_find_next_set_far`, `test_bmp_logic_ops`
  - `test_bmp_out_of_range`, `test_bmp_popcount`, `test_bmp_popcount_bv2`, `test_bmp_pure_guards`
  - `test_bmp_range_popcount`, `test_bmp_range_popcount_oob`, `test_bmp_range_popcount_partial_word`
  - `test_bmp_rank1`, `test_bmp_rank1_partial`, `test_bmp_select1`, `test_bmp_select1_errors`
  - `test_bmp_select1_rank0`, `test_bmp_set_clear_range`, `test_bmp_set_clear_range_negative_args`
  - `test_bmp_set_out_of_range`, `test_bmp_set_test_clear_flip`, `test_bmp_subset_equal`
  - `test_bmp_subset_not`, `test_bmp_xor`, `test_bmp_xor_basic`

- `BMP_002` -- NULL pointer rejection
  - `test_bmp_equal_right_null`, `test_bmp_find_first_clear_result_null`
  - `test_bmp_find_first_set_result_null`, `test_bmp_find_next_clear_result_null`
  - `test_bmp_find_next_null`, `test_bmp_find_next_set_result_null`, `test_bmp_intersection_null`
  - `test_bmp_intersection_result_null`, `test_bmp_intersection_right_null`, `test_bmp_null_checks`
  - `test_bmp_range_popcount_result_null`, `test_bmp_rank1_result_null`
  - `test_bmp_select1_result_null`, `test_bmp_subset_right_null`, `test_bmp_union_result_null`
  - `test_bmp_union_right_null`, `test_bmp_xor_null`, `test_bmp_xor_result_null`

- `BMP_003` -- Overflow/error detection
  - `test_bmp_all_clear_range_find_first_set_find_next_clear_overflow`
  - `test_bmp_all_valid_bits_zero`, `test_bmp_rank1_neg`, `test_bmp_rank1_neg_index`
  - `test_bmp_rank1_rem_zero_mask_branch`

- `BMP_004` -- Boundary value correctness
  - `test_bitmap_incremental_edge_wave`, `test_bmp_select1_edge_rank_equals_population_exact`

### si32_bitwise

**Test file:** `test_si32_bitwise.c` -- **49 tests**

#### Requirement Coverage -- si32_bitwise

- `BW_001` -- Correct computation for valid inputs
  - `test_bw_and`, `test_bw_clear_bit`, `test_bw_extract_field`, `test_bw_extract_field_bad`
  - `test_bw_extract_field_start_too_large`, `test_bw_extract_field_width_too_large`
  - `test_bw_fits_in_bits`, `test_bw_get_bit`, `test_bw_insert_field`, `test_bw_insert_field_bad`
  - `test_bw_insert_field_full`, `test_bw_insert_field_start_too_large`
  - `test_bw_insert_field_width_too_large`, `test_bw_nand`, `test_bw_nor`, `test_bw_not`
  - `test_bw_or`, `test_bw_reverse_bits`, `test_bw_rotl`, `test_bw_rotr`, `test_bw_set_bit`
  - `test_bw_shl_errors`, `test_bw_shl_nominal`, `test_bw_shr_errors`, `test_bw_shr_nominal`
  - `test_bw_toggle_bit`, `test_bw_toggle_bit_pos_32`, `test_bw_unbounded_shl`
  - `test_bw_unbounded_shl_negative`, `test_bw_unbounded_shr`, `test_bw_unbounded_shr_negative`
  - `test_bw_xnor`, `test_bw_xor`

- `BW_002` -- NULL pointer rejection
  - `test_bw_null_result`

- `BW_003` -- Overflow/error detection
  - `test_bitwise_rotl_neg`, `test_bitwise_shift_zero`, `test_bw_clear_bit_neg_pos`
  - `test_bw_extract_field_start_neg`, `test_bw_extract_field_width_zero`, `test_bw_get_bit_neg_pos`
  - `test_bw_insert_field_start_neg`, `test_bw_set_bit_neg_pos`, `test_bw_toggle_bit_pos_neg`

- `BW_004` -- Boundary value correctness
  - `test_bitwise_incremental_edge_wave`, `test_bw_saturate_below`, `test_bw_saturate_to_bits`
  - `test_bw_unbounded_shr_edge_int_min_identity_exact`, `test_bw_wrap_sign_extend`
  - `test_bw_wrap_to_bits`

### si32_buffer

**Test file:** `test_si32_buffer.c` -- **50 tests**

#### Requirement Coverage -- si32_buffer

- `BUF_001` -- Correct computation for valid inputs
  - `test_buf_2d_hwm_block`, `test_buf_2d_offset_advance_block_count_copy_span_fits_mixed`
  - `test_buf_2d_offset_advance_block_count_hwm_update_mixed`
  - `test_buf_2d_offset_advance_copy_span_fits_regions_overlap_mixed`
  - `test_buf_2d_offset_advance_ring_distance_size_align_down_mixed`, `test_buf_2d_offset_basic`
  - `test_buf_advance`, `test_buf_align_paths`, `test_buf_block_count_basic`
  - `test_buf_block_count_with_rem`, `test_buf_branch_coverage`, `test_buf_copy_spanits_basic`
  - `test_buf_coverage`, `test_buf_hwm_update_basic`, `test_buf_lwm_update_basic`
  - `test_buf_regions_overlap_basic`, `test_buf_remaining`, `test_buf_ring_distance`
  - `test_buf_ring_index_advance`, `test_buf_ring_window`, `test_buf_size_add_checked`
  - `test_buf_size_add_sub_mul_align_checked_mixed`, `test_buf_size_align_down`
  - `test_buf_size_align_up`, `test_buf_size_mul_checked`, `test_buf_size_paths`
  - `test_buf_size_sub_checked`, `test_buf_slice_basic`, `test_buf_span_fits`
  - `test_buf_specific_paths`, `test_buf_stride_offset`, `test_buf_window_count_basic`

- `BUF_002` -- NULL pointer rejection
  - `test_buf_2d_offset_null`, `test_buf_block_count_null`, `test_buf_hwm_update_null`
  - `test_buf_lwm_update_null`, `test_buf_null_checks`, `test_buf_window_count_null`

- `BUF_003` -- Overflow/error detection
  - `test_buf_2d_offset_advance_block_count_hwm_update_overflow`
  - `test_buf_block_count_overflow_blocks`, `test_buf_block_count_overflow_remainder`
  - `test_buf_error_paths`, `test_buf_overflow_domain`, `test_buf_overflow_paths`
  - `test_buf_ring_distance_edge_same_index_zero_exact`, `test_buffer_row_col_overflow`
  - `test_buffer_stride_base_offset_overflow`, `test_buffer_stride_overflow`
  - `test_buffer_stride_zero_stride`

- `BUF_004` -- Boundary value correctness
  - `test_buffer_incremental_edge_wave`

### si32_byte_encoding

**Test file:** `test_si32_byte_encoding.c` -- **157 tests**

#### Requirement Coverage -- si32_byte_encoding

- `BYT_001` -- Correct computation for valid inputs
  - `test_byt_bcd`, `test_byt_be_bytes`
  - `test_byt_byte_get_byte_set_from_bcd_from_be_bytes_coverage`, `test_byt_byte_get_set`
  - `test_byt_byte_set_range`, `test_byt_checksum_xor`, `test_byt_count_digits_base`
  - `test_byt_count_digits_base_from_str_base_base_n_from_str_bin_mixed`
  - `test_byt_count_digits_base_from_str_base_n_from_str_bin_mixed`, `test_byt_crc32_step`
  - `test_byt_endian_conversion`, `test_byt_from_hex_char_lower`, `test_byt_from_hex_char_non_hex`
  - `test_byt_from_hex_char_upper`, `test_byt_from_hex_char_upper_a`, `test_byt_from_hex_char_valid`
  - `test_byt_from_str_base_base_n_parity_byte_to_be24_mixed`, `test_byt_from_str_base_coverage`
  - `test_byt_from_str_base_errors`, `test_byt_from_str_base_lowercase_hex`
  - `test_byt_from_str_base_n_basic`, `test_byt_from_str_base_n_plus_sign`
  - `test_byt_from_str_base_uppercase_hex`, `test_byt_from_str_bin_basic`
  - `test_byt_from_str_bin_prefix`, `test_byt_from_str_bin_upper_prefix`
  - `test_byt_from_str_bin_uppercase`, `test_byt_from_str_bin_valid`
  - `test_byt_from_str_bin_with_prefix_lower`, `test_byt_from_str_bin_with_prefix_upper`
  - `test_byt_from_str_hex_basic`, `test_byt_from_str_hex_lower`, `test_byt_from_str_hex_upper`
  - `test_byt_from_str_hex_upper_prefix`, `test_byt_from_str_hex_valid`
  - `test_byt_from_str_hex_with_prefix_lower`, `test_byt_from_str_hex_with_prefix_upper`
  - `test_byt_from_str_n_basic`, `test_byt_from_str_negative`, `test_byt_from_str_negative_valid`
  - `test_byt_from_str_oct_basic`, `test_byt_from_str_oct_prefix`
  - `test_byt_from_str_oct_upper_prefix`, `test_byt_from_str_oct_uppercase`
  - `test_byt_from_str_oct_valid`, `test_byt_from_str_oct_with_prefix_lower`
  - `test_byt_from_str_oct_with_prefix_upper`, `test_byt_hamming_decode_7_4_basic`
  - `test_byt_hamming_encode_7_4_basic`, `test_byt_hamming_encode_nibble`, `test_byt_hex_char`
  - `test_byt_hex_char_errors`, `test_byt_hex_parse_lowercase`, `test_byt_hex_parse_uppercase`
  - `test_byt_is_valid_bcd`, `test_byt_is_valid_bcd_bad`, `test_byt_is_valid_bcd_basic`
  - `test_byt_le_bytes`, `test_byt_lowercase_hex`, `test_byt_luhn_step`
  - `test_byt_marker_branch_matrix`, `test_byt_misc_coverage`, `test_byt_nibble`
  - `test_byt_nibble_range`, `test_byt_parity_byte_basic`, `test_byt_set_nibble_out_of_range`
  - `test_byt_str`, `test_byt_swap_16`, `test_byt_to_bcd_errors`, `test_byt_to_bcd_large`
  - `test_byt_to_bcd_negative`, `test_byt_to_be24_basic`, `test_byt_to_hex_char_upper`
  - `test_byt_to_hex_char_upper_a`, `test_byt_to_hex_char_upper_bad`
  - `test_byt_to_hex_char_upper_basic`, `test_byt_to_hex_char_upper_digit`
  - `test_byt_to_hex_char_upper_letter`, `test_byt_to_hex_char_upper_valid`
  - `test_byt_to_hex_char_valid`, `test_byt_to_le24_basic`, `test_byt_to_native_be_basic`
  - `test_byt_to_native_le_basic`, `test_byt_to_str_base_coverage`, `test_byt_to_str_base_errors`
  - `test_byt_to_str_base_tiny_buf`, `test_byt_to_str_bin_basic`, `test_byt_to_str_buf_small`
  - `test_byt_to_str_hex_basic`, `test_byt_to_str_hex_upper_basic`
  - `test_byt_to_str_hex_upper_tiny_buf`, `test_byt_to_str_oct_basic`, `test_byt_to_str_small_buf`
  - `test_byt_uppercase_0X_prefix`, `test_bytrom_be24_basic`, `test_bytrom_le24_basic`
  - `test_bytrom_native_be_basic`, `test_bytrom_native_le_basic`

- `BYT_002` -- NULL pointer rejection
  - `test_byt_byte_get_null`, `test_byt_from_be24_null_bytes`, `test_byt_from_be_bytes_null`
  - `test_byt_from_hex_char_null_result`, `test_byt_from_le24_null_bytes`
  - `test_byt_from_str_base_n_null`, `test_byt_from_str_base_n_null_result`
  - `test_byt_from_str_base_null`, `test_byt_from_str_bin_null`, `test_byt_from_str_bin_null_result`
  - `test_byt_from_str_hex_null`, `test_byt_from_str_hex_null_result`
  - `test_byt_from_str_n_null_result`, `test_byt_from_str_oct_null`
  - `test_byt_from_str_oct_null_result`, `test_byt_hamming_decode_7_4_null`
  - `test_byt_hamming_decode_null_data`, `test_byt_hamming_decode_null_error`
  - `test_byt_to_hex_char_null`, `test_byt_to_hex_char_upper_null`, `test_byt_to_le24_null`
  - `test_byt_to_str_oct_null_buf`, `test_bytrom_be24_null`, `test_bytrom_le24_null`

- `BYT_003` -- Overflow/error detection
  - `test_byt_byte_get_invalid_index`, `test_byt_checksum_xor_edge_int_min_self_zero_exact`
  - `test_byt_count_digits_base_from_str_base_base_n_from_str_bin_overflow`, `test_byt_error_paths`
  - `test_byt_from_bcd_invalid`, `test_byt_from_bcd_invalid_bv2`, `test_byt_from_hex_char_invalid`
  - `test_byt_from_str_base_invalid`, `test_byt_from_str_base_invalid_digit`
  - `test_byt_from_str_base_n_invalid_digit`, `test_byt_from_str_base_n_neg_overflow`
  - `test_byt_from_str_base_n_overflow`, `test_byt_from_str_base_neg_min`
  - `test_byt_from_str_base_neg_overflow`, `test_byt_from_str_base_overflow`
  - `test_byt_from_str_base_pos_overflow`, `test_byt_from_str_bin_invalid`
  - `test_byt_from_str_hex_invalid`, `test_byt_from_str_invalid`
  - `test_byt_from_str_negative_overflow`, `test_byt_from_str_oct_invalid`
  - `test_byt_from_str_overflow`, `test_byt_hamming_decode_single_error`
  - `test_byt_hex_parse_invalid`, `test_byt_nibble_get_invalid`, `test_byt_nibble_set_neg_index`
  - `test_byt_nibble_set_neg_nibble`, `test_byt_to_hex_char_invalid`
  - `test_byt_to_hex_char_upper_invalid`, `test_byt_to_str_base_invalid`, `test_byt_to_str_base_neg`
  - `test_byt_to_str_neg`, `test_byte_encoding_base_n_neg_overflow`
  - `test_byte_encoding_neg_overflow`

- `BYT_004` -- Boundary value correctness
  - `test_byte_encoding_incremental_edge_wave`

### si32_calibrate

**Test file:** `test_si32_calibrate.c` -- **37 tests**

#### Requirement Coverage -- si32_calibrate

- `CAL_001` -- Correct computation for valid inputs
  - `test_cal_adc_to_mv`, `test_cal_adc_to_mv_raw_out_of_range`, `test_cal_deadband_compensate`
  - `test_cal_linear_2pt`, `test_cal_linear_2pt_q16_basic`, `test_cal_map_select_hysteresis`
  - `test_cal_ntc_beta_basic`, `test_cal_ntc_beta_edges`, `test_cal_ntc_resistance_basic`
  - `test_cal_ntc_resistance_edges`, `test_cal_offset_gain_q16`, `test_cal_param_plausible`
  - `test_cal_piecewise_linear`, `test_cal_piecewise_linear_edges`
  - `test_cal_piecewise_linear_mixed`, `test_cal_piecewise_linear_non_monotonic_xs`
  - `test_cal_poly_eval`, `test_cal_poly_eval_mixed`, `test_cal_poly_eval_shift_helper_paths`
  - `test_cal_unsorted_and_ntc`

- `CAL_002` -- NULL pointer rejection
  - `test_cal_linear_2pt_q16_null`, `test_cal_ntc_beta_null`, `test_cal_ntc_resistance_null`

- `CAL_003` -- Overflow/error detection
  - `test_cal_adc_to_mv_invalid`, `test_cal_adc_to_mv_zero_vref`, `test_cal_deadband_compensate_neg`
  - `test_cal_deadband_invalid`, `test_cal_deadband_neg`, `test_cal_ntc_beta_zero_resistance`
  - `test_cal_ntc_resistance_edge_full_scale_divide_by_zero`, `test_cal_ntc_resistance_zero_rref`
  - `test_cal_poly_eval_invalid`

- `CAL_004` -- Boundary value correctness
  - `test_cal_edge_paths`, `test_cal_linear_2pt_q16_edge_midpoint_exact`
  - `test_cal_map_select_hysteresis_edge_equal_thresholds_exact`
  - `test_cal_offset_gain_q16_edge_negative_half_floor_exact`
  - `test_calibrate_incremental_edge_wave`

### si32_comparison

**Test file:** `test_si32_comparison.c` -- **37 tests**

#### Requirement Coverage -- si32_comparison

- `CMP_001` -- Correct computation for valid inputs
  - `test_cmp_cmp_abs`, `test_cmp_cmp_nominal`, `test_cmp_eq`, `test_cmp_ge`, `test_cmp_gt`
  - `test_cmp_in_range`, `test_cmp_is_between_exclusive`, `test_cmp_is_divisible`
  - `test_cmp_is_divisible_is_multiple_of_minmax3_mixed`, `test_cmp_is_even`
  - `test_cmp_is_multiple_of`, `test_cmp_is_negative`, `test_cmp_is_non_negative`
  - `test_cmp_is_non_positive`, `test_cmp_is_odd`, `test_cmp_is_positive`, `test_cmp_le`
  - `test_cmp_lt`, `test_cmp_minmax3_nominal`, `test_cmp_minmax_nominal`, `test_cmp_ne`
  - `test_cmp_sign`

- `CMP_002` -- NULL pointer rejection
  - `test_cmp_minmax3_null`, `test_cmp_minmax_null`, `test_cmp_null_checks`

- `CMP_003` -- Overflow/error detection
  - `test_cmp_is_zero`

- `CMP_004` -- Boundary value correctness
  - `test_cmp_clamp`, `test_cmp_cmp_abs_edge_min_equals_min`, `test_cmp_cmp_abs_edge_min_vs_max`
  - `test_cmp_cmp_boundary`, `test_cmp_is_between_exclusive_edge_outside`
  - `test_cmp_is_divisible_edge_negative_divisor`, `test_cmp_is_divisible_min_neg1`
  - `test_cmp_is_multiple_min_neg1`, `test_cmp_is_multiple_of_min_neg1`
  - `test_cmp_minmax3_edge_all_equal_max`, `test_cmp_minmax_edge_equal_extreme_values`

#### Function-Level Requirement Coverage -- si32_comparison

- `CMP_005` -- `si32_cmp_le_f` SHALL return SI32_TRUE iff a <= b.
  - `test_cmp_lt`, `test_cmp_ne`

- `CMP_006` -- `si32_cmp_gt_f` SHALL return SI32_TRUE iff a > b.
  - `test_cmp_le`, `test_cmp_lt`

- `CMP_007` -- `si32_cmp_ge_f` SHALL return SI32_TRUE iff a >= b.
  - `test_cmp_gt`, `test_cmp_le`

- `CMP_008` -- `si32_cmp_minmax_f` SHALL store min(a,b) and max(a,b) through the output pointers and return SI32_ERROR_NULL_POINTER if any pointer is SI32_NULL_PTR.
  - `test_cmp_cmp_abs_edge_min_equals_min`, `test_cmp_ge`, `test_cmp_gt`, `test_cmp_is_multiple_of`
  - `test_cmp_minmax_edge_equal_extreme_values`, `test_cmp_minmax_nominal`

- `CMP_009` -- `si32_cmp_minmax3_f` SHALL store min(a,b,c) and max(a,b,c) through the output pointers and return SI32_ERROR_NULL_POINTER if any pointer is SI32_NULL_PTR.
  - `test_cmp_cmp_abs_edge_min_equals_min`, `test_cmp_is_multiple_of`
  - `test_cmp_minmax3_edge_all_equal_max`, `test_cmp_minmax3_nominal`
  - `test_cmp_minmax_edge_equal_extreme_values`, `test_cmp_minmax_null`, `test_cmp_null_checks`

- `CMP_010` -- `si32_cmp_sign_f` SHALL return SI32_SIGN_NEGATIVE, SI32_SIGN_ZERO, or SI32_SIGN_POSITIVE.
  - `test_cmp_clamp`, `test_cmp_minmax3_null`

- `CMP_011` -- `si32_cmp_is_zero_f` SHALL return SI32_TRUE iff a == 0.
  - `test_cmp_clamp`, `test_cmp_sign`

- `CMP_012` -- `si32_cmp_is_positive_f` SHALL return SI32_TRUE iff a > 0.
  - `test_cmp_is_zero`, `test_cmp_sign`

- `CMP_013` -- `si32_cmp_is_negative_f` SHALL return SI32_TRUE iff a < 0.
  - `test_cmp_is_positive`, `test_cmp_is_zero`

- `CMP_014` -- `si32_cmp_is_non_positive_f` SHALL return SI32_TRUE iff a <= 0.
  - `test_cmp_is_negative`, `test_cmp_is_positive`

- `CMP_015` -- `si32_cmp_is_non_negative_f` SHALL return SI32_TRUE iff a >= 0.
  - `test_cmp_is_negative`, `test_cmp_is_non_positive`

- `CMP_016` -- `si32_cmp_is_even_f` SHALL return SI32_TRUE iff (a & 1) == 0.
  - `test_cmp_is_non_negative`, `test_cmp_is_non_positive`

- `CMP_017` -- `si32_cmp_is_odd_f` SHALL return SI32_TRUE iff (a & 1) != 0.
  - `test_cmp_is_even`, `test_cmp_is_non_negative`

- `CMP_018` -- `si32_cmp_is_divisible_f` SHALL return SI32_TRUE iff b != 0 and a % b == 0; SHALL return SI32_FALSE when b == 0.
  - `test_cmp_is_divisible`, `test_cmp_is_even`, `test_cmp_is_multiple_of`, `test_cmp_is_odd`
  - `test_cmp_null_checks`

- `CMP_019` -- `si32_cmp_in_range_f` SHALL return SI32_TRUE iff min <= value <= max.
  - `test_cmp_is_divisible`, `test_cmp_is_divisible_edge_negative_divisor`

- `CMP_020` -- `si32_cmp_is_between_exclusive_f` SHALL return SI32_TRUE iff lo < value < hi.
  - `test_cmp_in_range`, `test_cmp_is_between_exclusive`
  - `test_cmp_is_divisible_edge_negative_divisor`

- `CMP_021` -- `si32_cmp_cmp_abs_f` SHALL return the three-way comparison of abs(a) and abs(b) using 64-bit widening to handle INT32_MIN safely.
  - `test_cmp_cmp_abs`, `test_cmp_cmp_abs_edge_min_vs_max`, `test_cmp_is_between_exclusive`
  - `test_cmp_is_between_exclusive_edge_outside`

- `CMP_022` -- `si32_cmp_is_multiple_of_f` SHALL return SI32_TRUE iff b != 0 and a % b == 0; SHALL return SI32_FALSE when b == 0.
  - `test_cmp_cmp_abs_edge_min_equals_min`, `test_cmp_cmp_abs_edge_min_vs_max`
  - `test_cmp_is_divisible_min_neg1`, `test_cmp_is_multiple_of`, `test_cmp_is_multiple_of_min_neg1`
  - `test_cmp_null_checks`

- `CMP_026` -- `si32_cmp_clamp_to_range_f` SHALL return lo if value < lo, hi if value > hi, and value otherwise. Caller ensures lo <= hi.
  - `test_cmp_minmax3_edge_all_equal_max`, `test_cmp_minmax3_null`

### si32_comqueue

**Test file:** `test_si32_comqueue.c` -- **19 tests**

#### Requirement Coverage -- si32_comqueue

- `CQ_001` -- Correct computation for valid inputs
  - `test_cq_aged_priority`, `test_cq_aged_priority_paths`, `test_cq_deadline_compute`
  - `test_cq_deadline_compute_errors`, `test_cq_deadline_expired`, `test_cq_deadline_expired_all`
  - `test_cq_priority_cmp_all`, `test_cq_priority_cmp_basic`, `test_cq_seq_gap`, `test_cq_valid`
  - `test_cq_warn_level`

- `CQ_002` -- NULL pointer rejection
  - `test_cq_null_result`

- `CQ_003` -- Overflow/error detection
  - `test_comqueue_aged_neg_boost`, `test_comqueue_deadline_overflow`

- `CQ_004` -- Boundary value correctness
  - `test_comqueue_incremental_edge_wave`, `test_cq_aged_priority_edge_negative_wait_exact`
  - `test_cq_seq_gap_edge`, `test_cq_valid_edge`, `test_cq_warn_level_edge_equal_threshold_true`

#### Function-Level Requirement Coverage -- si32_comqueue

- `CQ_005` -- `si32_cq_warn_level_f` SHALL return SI32_TRUE iff occupancy reaches the configured warning threshold.
  - `test_comqueue_aged_neg_boost`, `test_comqueue_deadline_overflow`, `test_cq_deadline_compute`
  - `test_cq_seq_gap`

- `CQ_006` -- `si32_cq_aged_priority_f` SHALL return an age-promoted priority clamped to max_priority; SHALL return SI32_ERROR_INVALID_ARGUMENT when ticks_per_boost <= 0.
  - `test_comqueue_aged_neg_boost`, `test_comqueue_deadline_overflow`
  - `test_comqueue_incremental_edge_wave`, `test_cq_deadline_compute_errors`, `test_cq_seq_gap`
  - `test_cq_seq_gap_edge`, `test_cq_valid_edge`, `test_cq_warn_level`
  - `test_cq_warn_level_edge_equal_threshold_true`

- `CQ_007` -- `si32_cq_valid_f` SHALL return SI32_TRUE only for structurally valid queue descriptors.
  - `test_cq_aged_priority`, `test_cq_aged_priority_paths`, `test_cq_seq_gap_edge`
  - `test_cq_warn_level`

### si32_constant_time

**Test file:** `test_si32_constant_time.c` -- **141 tests**

#### Requirement Coverage -- si32_constant_time

- `CT_001` -- Correct computation for valid inputs
  - `test_ct_abs_abs_diff_array_write_first_set_branch`, `test_ct_abs_diff`, `test_ct_array_write`
  - `test_ct_array_write_first_clear_first_set_conditional_copy_array_mixed`
  - `test_ct_barrier_basic`, `test_ct_barrier_first_clear_first_set_bitmap_popcount_mixed`
  - `test_ct_bitmap_ffc_all_ones`, `test_ct_bitmap_ffs_found`, `test_ct_bitmap_find_first_clear`
  - `test_ct_bitmap_find_first_set`, `test_ct_bitmap_first_clear_all_one`
  - `test_ct_bitmap_popcount_basic`, `test_ct_bitmapindirst_clear_basic`
  - `test_ct_bitmapindirst_set_basic`, `test_ct_byte_eq_basic`, `test_ct_byte_get_basic`
  - `test_ct_byte_get_basic2`, `test_ct_byte_get_indices`, `test_ct_cmp_basic`, `test_ct_cmp_basic2`
  - `test_ct_cmp_gt`, `test_ct_cmp_limb_array_basic`, `test_ct_cmp_limb_array_basic2`
  - `test_ct_cmp_limb_array_equal`, `test_ct_cmp_limb_array_greater`, `test_ct_compare`
  - `test_ct_cond_move_false`, `test_ct_cond_move_true`, `test_ct_cond_ops`, `test_ct_cond_or_basic`
  - `test_ct_cond_or_false`, `test_ct_cond_swap_false`, `test_ct_cond_swap_limb_array_basic`
  - `test_ct_cond_swap_move`, `test_ct_cond_swap_true`, `test_ct_cond_xor_basic`
  - `test_ct_conditional_copy_array_basic`, `test_ct_count_nonzero_basic`, `test_ct_div_pow2_basic`
  - `test_ct_eq_array_basic`, `test_ct_eq_bytes_basic`, `test_ct_find_first_nonzero`
  - `test_ct_find_mismatch`, `test_ct_in_range`, `test_ct_is_negative_basic`
  - `test_ct_is_nonzero_positive`, `test_ct_is_power_of_two`, `test_ct_is_power_of_two_basic`
  - `test_ct_is_power_of_two_negative`, `test_ct_is_power_of_two_nonpower`
  - `test_ct_is_power_of_two_not`, `test_ct_lex_cmp_array_basic`, `test_ct_lex_cmp_array_basic2`
  - `test_ct_lex_cmp_greater`, `test_ct_lookup_table_basic`, `test_ct_lookup_table_last`
  - `test_ct_lookup_table_valid`, `test_ct_mask_from_bool`, `test_ct_mask_lt_basic`
  - `test_ct_max3_basic`, `test_ct_median3_basic`, `test_ct_min3_basic`, `test_ct_mod_pow2_basic`
  - `test_ct_mul_basic`, `test_ct_mux_basic`, `test_ct_popcount_basic`, `test_ct_reduce_or_basic`
  - `test_ct_reduce_xor_array_basic`, `test_ct_select_3way_basic`, `test_ct_select_array`
  - `test_ct_select_array_bounds`, `test_ct_select_array_valid`, `test_ct_select_bit_basic`
  - `test_ct_select_bit_full_mask`, `test_ct_select_limb_array_basic`
  - `test_ct_select_limb_array_false`, `test_ct_select_limb_array_true`, `test_ct_shift_bounds`
  - `test_ct_sign_basic`, `test_ct_sign_basic2`, `test_ct_verify_eq`, `test_ct_verify_eq_false`
  - `test_ct_verify_eq_true`, `test_ct_zeroize_array_basic`, `test_ct_zeroize_basic`
  - `test_ct_zeroize_nonnull`, `test_ctind_mismatch_index_basic`, `test_ctindirst_nonzero_basic`

- `CT_002` -- NULL pointer rejection
  - `test_ct_bitmap_find_first_clear_null`, `test_ct_bitmap_popcount_null`
  - `test_ct_bitmap_popcount_null_result`, `test_ct_bitmapindirst_clear_null`
  - `test_ct_bitmapindirst_set_null`, `test_ct_cmp_limb_array_null_b_path`
  - `test_ct_cond_swap_limb_array_null`, `test_ct_cond_swap_limb_array_null_a`
  - `test_ct_cond_swap_limb_array_null_b`, `test_ct_cond_swap_null_b`
  - `test_ct_conditional_copy_array_null`, `test_ct_count_nonzero_null`, `test_ct_eq_array_null_b`
  - `test_ct_eq_bytes_null`, `test_ct_eq_bytes_null_b`, `test_ct_equal_null`
  - `test_ct_find_mismatch_null`, `test_ct_find_mismatch_null_a`, `test_ct_find_mismatch_null_b`
  - `test_ct_find_mismatch_null_result`, `test_ct_lex_cmp_null`, `test_ct_lex_cmp_null_b`
  - `test_ct_lookup_null`, `test_ct_reduce_xor_array_null`, `test_ct_select_limb_array_null`
  - `test_ct_select_limb_array_null_a`, `test_ct_select_limb_array_null_b`
  - `test_ct_select_limb_array_null_bv2`, `test_ct_select_limb_array_null_result`
  - `test_ct_select_limb_null_result`, `test_ct_zeroize_non_null`, `test_ct_zeroize_null_ptr`
  - `test_ctind_mismatch_index_null`, `test_ctindirst_nonzero_null`

- `CT_003` -- Overflow/error detection
  - `test_ct_abs_abs_diff_byte_get_clamp_overflow`, `test_ct_abs_neg_clamp`
  - `test_ct_bitmap_ffs_all_zero`, `test_ct_bitmap_first_set_all_zero`, `test_ct_error_paths`
  - `test_ct_find_first_nonzero_all_zero`, `test_ct_is_nonzero_zero`, `test_ct_is_power_of_two_neg`
  - `test_ct_is_power_of_two_zero`, `test_ct_is_zero_sign`, `test_ct_mask_eq_zero_basic`
  - `test_ct_select_bit_zero_mask`

- `CT_004` -- Boundary value correctness
  - `test_constant_time_incremental_edge_wave`, `test_ct_clamp_above_max`, `test_ct_clamp_below_min`
  - `test_ct_clamp_symmetric_basic`, `test_ct_cmp_edge_min_max_exact`, `test_ct_eq_min_select_mixed`
  - `test_ct_select_min_max`

#### Function-Level Requirement Coverage -- si32_constant_time

- `CT_005` -- `si32_ct_le_f` SHALL return the all-ones mask iff a <= b, else the all-zero mask.
  - (none)

- `CT_006` -- `si32_ct_gt_f` SHALL return the all-ones mask iff a > b, else the all-zero mask.
  - (none)

- `CT_007` -- `si32_ct_ge_f` SHALL return the all-ones mask iff a >= b, else the all-zero mask.
  - (none)

- `CT_008` -- `si32_ct_in_range_f` SHALL return the all-ones mask iff min <= value <= max.
  - `test_ct_compare`, `test_ct_select_min_max`

- `CT_009` -- `si32_ct_cond_swap_f` SHALL atomically swap `*a` and `*b` when swap == SI32_TRUE; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs.
  - `test_ct_cond_swap_true`, `test_ct_equal_null`, `test_ct_in_range`, `test_ct_lookup_null`
  - `test_ct_select_min_max`, `test_ct_sign_basic2`

- `CT_010` -- `si32_ct_cond_move_f` SHALL overwrite *dst with src when take == SI32_TRUE; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR dst.
  - `test_ct_cond_move_false`, `test_ct_in_range`, `test_ct_lex_cmp_array_basic2`
  - `test_ct_select_array_valid`, `test_ct_select_bit_full_mask`, `test_ct_select_min_max`
  - `test_ct_sign_basic2`

- `CT_011` -- `si32_ct_is_zero_f` SHALL return SI32_TRUE iff a == 0.
  - `test_ct_abs_neg_clamp`, `test_ct_cond_swap_move`

- `CT_012` -- `si32_ct_sign_f` SHALL return the sign of a as SI32_SIGN_NEGATIVE, SI32_SIGN_ZERO, or SI32_SIGN_POSITIVE.
  - `test_ct_array_write`, `test_ct_cmp_basic`, `test_ct_cmp_limb_array_basic2`
  - `test_ct_lex_cmp_array_basic2`

- `CT_013` -- `si32_ct_byte_get_f` SHALL extract the byte at the given byte index of a 32-bit value without branches.
  - `test_ct_bitmapindirst_clear_basic`, `test_ct_bitmapindirst_clear_null`, `test_ct_cmp_basic`
  - `test_ct_cond_move_false`, `test_ct_cond_move_true`, `test_ct_sign_basic`

- `CT_014` -- `si32_ct_select_array_f` SHALL return arr[index] without revealing the index via timing; SHALL return SI32_ERROR_OUT_OF_RANGE when index >= len.
  - `test_ct_abs_diff`, `test_ct_cond_ops`, `test_ct_cond_swap_false`, `test_ct_cond_swap_true`
  - `test_ct_select_bit_full_mask`, `test_ct_select_bit_zero_mask`, `test_ct_sign_basic2`

- `CT_015` -- `si32_ct_verify_eq_f` SHALL return SI32_TRUE iff a == b using a timing-stable comparison.
  - `test_ct_abs_diff`, `test_ct_byte_get_indices`, `test_ct_cond_move_true`, `test_ct_select_array`
  - `test_ct_verify_eq_true`

- `CT_016` -- `si32_ct_is_nonzero_f` SHALL return SI32_TRUE iff a != 0.
  - `test_ct_abs_neg_clamp`, `test_ct_cond_swap_move`, `test_ct_is_nonzero_zero`
  - `test_ct_verify_eq_false`, `test_ct_verify_eq_true`

- `CT_017` -- `si32_ct_array_write_f` SHALL write value to arr[index] without revealing the index via timing; SHALL return SI32_ERROR_OUT_OF_RANGE when index >= len.
  - `test_ct_lex_cmp_array_basic2`, `test_ct_select_array`, `test_ct_sign_basic2`
  - `test_ct_verify_eq`

- `CT_018` -- `si32_ct_byte_eq_f` SHALL return the all-ones mask iff a == b (byte comparison), else all-zero mask.
  - `test_ct_barrier_basic`, `test_ct_reduce_or_basic`

- `CT_019` -- `si32_ct_is_negative_f` SHALL return SI32_TRUE iff a < 0.
  - `test_ct_barrier_basic`, `test_ct_byte_eq_basic`

- `CT_020` -- `si32_ct_conditional_copy_array_f` SHALL copy src[] to dst[] when cond == SI32_TRUE; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs.
  - `test_ct_byte_eq_basic`, `test_ct_conditional_copy_array_null`, `test_ct_is_negative_basic`

- `CT_021` -- `si32_ct_is_power_of_two_f` SHALL return SI32_TRUE iff a > 0 and exactly one bit is set.
  - `test_ct_cmp_gt`, `test_ct_div_pow2_basic`, `test_ct_find_mismatch_null_result`
  - `test_ct_is_power_of_two`, `test_ct_is_power_of_two_neg`, `test_ct_lex_cmp_null_b`
  - `test_ct_lookup_table_last`, `test_ct_lookup_table_valid`, `test_ct_mod_pow2_basic`
  - `test_ct_select_limb_null_result`, `test_ct_zeroize_non_null`, `test_ct_zeroize_nonnull`

- `CT_022` -- `si32_ct_eq_array_f` SHALL return SI32_TRUE iff all n elements of a[] and b[] are equal (constant-time full scan).
  - `test_ct_bitmap_find_first_clear`, `test_ct_bitmap_find_first_set`
  - `test_ct_clamp_symmetric_basic`, `test_ct_lookup_null`, `test_ct_median3_basic`
  - `test_ct_shift_bounds`

- `CT_023` -- `si32_ct_lex_cmp_array_f` SHALL return the lexicographic three-way comparison of two arrays of equal length.
  - `test_ct_bitmap_popcount_null_result`, `test_ct_clamp_symmetric_basic`, `test_ct_cmp_basic2`
  - `test_ct_cmp_limb_array_basic2`, `test_ct_eq_array_basic`, `test_ct_is_power_of_two_neg`
  - `test_ct_is_power_of_two_zero`, `test_ct_lex_cmp_null`, `test_ct_select_limb_array_null_bv2`

- `CT_024` -- `si32_ct_eq_bytes_f` SHALL return SI32_TRUE iff all n bytes of a and b are equal (constant-time full scan).
  - `test_ct_bitmap_find_first_clear`, `test_ct_eq_array_null_b`, `test_ct_lex_cmp_array_basic`
  - `test_ct_lex_cmp_greater`, `test_ct_lex_cmp_null`, `test_ct_mux_basic`

- `CT_025` -- `si32_ct_cmp_limb_array_f` SHALL return the most-significant-first three-way comparison of two limb arrays. Execution is variable-time; see @warning in header.
  - `test_ct_byte_get_basic2`, `test_ct_cmp_basic2`, `test_ct_eq_bytes_basic`
  - `test_ct_eq_bytes_null`, `test_ct_is_nonzero_positive`, `test_ct_is_power_of_two`
  - `test_ct_is_power_of_two_not`, `test_ct_lex_cmp_greater`, `test_ct_mux_basic`
  - `test_ct_zeroize_null_ptr`

- `CT_026` -- `si32_ct_cond_swap_limb_array_f` SHALL conditionally swap two limb arrays; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs.
  - `test_ct_cmp_limb_array_basic`, `test_ct_cond_swap_limb_array_null`
  - `test_ct_cond_swap_limb_array_null_a`, `test_ct_eq_array_null_b`, `test_ct_eq_bytes_basic`
  - `test_ct_eq_bytes_null_b`, `test_ct_is_power_of_two_nonpower`, `test_ct_select_limb_array_false`

- `CT_027` -- `si32_ct_select_limb_array_f` SHALL select between two limb arrays based on take_a; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs.
  - `test_ct_bitmap_ffs_found`, `test_ct_bitmap_first_clear_all_one`
  - `test_ct_bitmap_popcount_null_result`, `test_ct_cmp_limb_array_greater`
  - `test_ct_cond_swap_limb_array_basic`, `test_ct_cond_swap_limb_array_null`
  - `test_ct_cond_swap_limb_array_null_b`, `test_ct_cond_swap_null_b`, `test_ct_eq_bytes_null`
  - `test_ct_find_mismatch_null_result`, `test_ct_is_power_of_two_nonpower`
  - `test_ct_lookup_table_last`, `test_ct_select_limb_array_null`
  - `test_ct_select_limb_array_null_a`, `test_ct_select_limb_array_null_b`

- `CT_028` -- `si32_ct_find_first_nonzero_f` SHALL return the index of the first non-zero element or SI32_ERROR_NOT_FOUND. Execution is variable-time; see @warning in header.
  - `test_ct_cond_swap_false`, `test_ct_find_first_nonzero`, `test_ct_select_array_bounds`
  - `test_ct_select_limb_array_basic`, `test_ct_select_limb_array_null`, `test_ct_sign_basic2`
  - `test_ctindirst_nonzero_null`

- `CT_029` -- `si32_ct_bitmap_popcount_f` SHALL return the total count of set bits across all words; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs.
  - `test_ct_bitmap_popcount_null`, `test_ct_cond_swap_null_b`, `test_ct_eq_bytes_null_b`
  - `test_ct_lex_cmp_array_basic2`, `test_ct_sign_basic2`, `test_ctindirst_nonzero_basic`
  - `test_ctindirst_nonzero_null`

- `CT_030` -- `si32_ct_reduce_xor_array_f` SHALL return the XOR of all elements; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs.
  - `test_ct_mask_eq_zero_basic`, `test_ct_mask_lt_basic`, `test_ct_reduce_xor_array_null`
  - `test_ct_sign_basic2`

- `CT_031` -- `si32_ct_count_nonzero_f` SHALL return the count of non-zero elements; SHALL return SI32_ERROR_NULL_POINTER for SI32_NULL_PTR inputs.
  - `test_ct_count_nonzero_null`, `test_ct_reduce_xor_array_basic`, `test_ct_reduce_xor_array_null`

- `CT_032` -- `si32_ct_find_mismatch_index_f` SHALL return the index of the first mismatch or SI32_ERROR_NOT_FOUND. Execution is variable-time; see @warning in header.
  - `test_ct_bitmap_first_clear_all_one`, `test_ct_bitmap_first_set_all_zero`
  - `test_ct_cmp_limb_array_equal`, `test_ct_cmp_limb_array_greater`, `test_ct_count_nonzero_basic`
  - `test_ct_count_nonzero_null`, `test_ct_find_mismatch_null_a`, `test_ct_is_power_of_two_not`
  - `test_ct_select_limb_array_null_b`, `test_ct_select_limb_array_null_result`
  - `test_ct_select_limb_array_true`, `test_ctind_mismatch_index_null`

- `CT_033` -- `si32_ct_bitmap_find_first_set_f` SHALL return the bit index of the first set bit or SI32_ERROR_NOT_FOUND. Execution is variable-time; see @warning in header.
  - `test_ct_bitmap_find_first_clear_null`, `test_ct_bitmapindirst_set_null`
  - `test_ct_cond_swap_limb_array_null_a`, `test_ct_cond_swap_limb_array_null_b`
  - `test_ct_find_mismatch`, `test_ct_find_mismatch_null`, `test_ct_is_power_of_two_negative`
  - `test_ct_select_limb_array_true`, `test_ct_select_limb_null_result`
  - `test_ctind_mismatch_index_basic`, `test_ctind_mismatch_index_null`

- `CT_034` -- `si32_ct_bitmap_find_first_clear_f` SHALL return the bit index of the first clear bit or SI32_ERROR_NOT_FOUND. Execution is variable-time; see @warning in header.
  - `test_ct_bitmap_ffs_all_zero`, `test_ct_bitmap_find_first_clear_null`
  - `test_ct_bitmap_find_first_set`, `test_ct_bitmap_first_set_all_zero`
  - `test_ct_bitmapindirst_clear_null`, `test_ct_bitmapindirst_set_basic`
  - `test_ct_bitmapindirst_set_null`, `test_ct_cmp_limb_array_equal`, `test_ct_find_mismatch`
  - `test_ct_find_mismatch_null`, `test_ct_is_power_of_two_negative`

- `CT_042` -- `si32_ct_min_f` SHALL return the smaller of a and b without branches.
  - `test_ct_compare`

- `CT_043` -- `si32_ct_max_f` SHALL return the larger of a and b without branches.
  - `test_ct_compare`

- `CT_046` -- `si32_ct_abs_f` SHALL return the absolute value of a clamped to INT32_MAX for INT32_MIN.
  - `test_ct_cond_swap_move`, `test_ct_in_range`, `test_ct_sign_basic2`

- `CT_049` -- `si32_ct_cond_sub_f` SHALL return a - b when cond == SI32_TRUE, else a, without branches.
  - `test_ct_is_zero_sign`, `test_ct_mask_from_bool`

- `CT_050` -- `si32_ct_abs_diff_f` SHALL return abs(a - b) saturated to INT32_MAX. Execution is variable-time; see @warning in header.
  - `test_ct_cond_ops`, `test_ct_mask_from_bool`, `test_ct_sign_basic2`

- `CT_053` -- `si32_ct_cond_xor_f` SHALL return a XOR b when cond == SI32_TRUE, else a, without branches.
  - `test_ct_byte_get_basic`, `test_ct_zeroize_basic`

- `CT_054` -- `si32_ct_select_bit_f` SHALL return the n-th bit of val as 0 or 1 without branches.
  - `test_ct_clamp_above_max`, `test_ct_clamp_below_min`, `test_ct_cond_xor_basic`
  - `test_ct_select_bit_zero_mask`, `test_ct_zeroize_basic`

- `CT_055` -- `si32_ct_popcount_f` SHALL return the number of set bits in a 32-bit value using a branch-free algorithm.
  - `test_ct_cond_xor_basic`, `test_ct_select_bit_basic`

- `CT_056` -- `si32_ct_reduce_or_f` SHALL return the bitwise OR of all elements in an array without early exit.
  - `test_ct_popcount_basic`, `test_ct_zeroize_array_basic`

- `CT_057` -- `si32_ct_barrier_f` SHALL perform a volatile read of *ptr to prevent dead-store elimination without modifying the value.
  - `test_ct_reduce_or_basic`, `test_ct_zeroize_array_basic`

- `CT_059` -- `si32_ct_mod_pow2_f` SHALL return a MOD 2^k using bitmask arithmetic without branches.
  - `test_ct_div_pow2_basic`, `test_ct_mul_basic`

- `CT_061` -- `si32_ct_select_3way_f` SHALL return one of three values based on a three-way comparison without branches.
  - `test_ct_is_power_of_two_basic`, `test_ct_mod_pow2_basic`

- `CT_062` -- `si32_ct_cond_or_f` SHALL return a OR b when cond == SI32_TRUE, else a, without branches.
  - `test_ct_cond_or_basic`, `test_ct_lookup_table_basic`, `test_ct_select_3way_basic`

- `CT_063` -- `si32_ct_min3_f` SHALL return the minimum of three values without branches.
  - `test_ct_cond_or_basic`, `test_ct_cond_or_false`

- `CT_064` -- `si32_ct_max3_f` SHALL return the maximum of three values without branches.
  - `test_ct_cond_or_false`, `test_ct_min3_basic`

- `CT_065` -- `si32_ct_median3_f` SHALL return the median of three values without branches.
  - `test_ct_max3_basic`, `test_ct_min3_basic`

- `CT_066` -- `si32_ct_clamp_symmetric_f` SHALL clamp a to the range [-limit, +limit] without branches.
  - `test_ct_max3_basic`, `test_ct_median3_basic`

- `CT_068` -- `si32_ct_mux_f` SHALL select between a (cond=1) and b (cond=0) via bitmask without branches.
  - `test_ct_eq_array_basic`, `test_ct_lex_cmp_array_basic`

- `CT_072` -- `si32_ct_zeroize_f` SHALL write zero to *ptr through a volatile barrier to prevent dead-store elimination.
  - `test_ct_byte_get_basic`, `test_ct_cmp_gt`, `test_ct_find_first_nonzero_all_zero`
  - `test_ct_is_nonzero_positive`, `test_ct_is_nonzero_zero`, `test_ct_lex_cmp_null_b`
  - `test_ct_select_limb_array_null_bv2`, `test_ct_sign_basic`

- `CT_073` -- `si32_ct_zeroize_array_f` SHALL write zero to each element of arr[] through a volatile barrier to prevent dead-store elimination.
  - `test_ct_popcount_basic`, `test_ct_select_bit_basic`

- `CT_074` -- `si32_ct_mask_from_bool_f` SHALL return the all-ones mask (0xFFFFFFFF) when b == SI32_TRUE, else all-zero mask.
  - `test_ct_abs_neg_clamp`, `test_ct_is_zero_sign`

- `CT_075` -- `si32_ct_select_f` SHALL return a when mask is all-ones and b when mask is all-zero, via bitwise mux.
  - `test_ct_compare`

- `CT_076` -- `si32_ct_neg_f` SHALL return the negation of a saturated to INT32_MAX for INT32_MIN input.
  - `test_ct_in_range`

- `CT_077` -- `si32_ct_clamp_f` SHALL clamp a to [lo, hi] without branches; caller ensures lo <= hi.
  - `test_ct_clamp_below_min`, `test_ct_find_mismatch_null_a`, `test_ct_find_mismatch_null_b`
  - `test_ct_in_range`

- `CT_078` -- `si32_ct_cond_neg_f` SHALL return -a when cond == SI32_TRUE, else a, without branches.
  - `test_ct_is_zero_sign`, `test_ct_mask_from_bool`

- `CT_079` -- `si32_ct_cond_add_f` SHALL return a + b when cond == SI32_TRUE, else a, without branches.
  - `test_ct_is_zero_sign`, `test_ct_mask_from_bool`

- `CT_080` -- `si32_ct_mul_f` SHALL return a * b using 64-bit widening to avoid signed overflow.
  - `test_ct_conditional_copy_array_basic`, `test_ct_conditional_copy_array_null`

- `CT_081` -- `si32_ct_div_pow2_f` SHALL return a arithmetic right-shifted by k bits without branches.
  - `test_ct_conditional_copy_array_basic`, `test_ct_eq_min_select_mixed`, `test_ct_mul_basic`

- `CT_082` -- `si32_ct_lookup_table_f` SHALL scan the full table and return the matching entry value without early exit; SHALL return SI32_ERROR_NOT_FOUND if the key is absent.
  - `test_ct_bitmap_ffc_all_ones`, `test_ct_bitmap_ffs_all_zero`, `test_ct_eq_min_select_mixed`
  - `test_ct_is_power_of_two_basic`, `test_ct_lookup_table_valid`, `test_ct_select_3way_basic`
  - `test_ct_shift_bounds`

- `CT_083` -- `si32_ct_mask_eq_zero_f` SHALL return the all-ones mask (0xFFFFFFFF) when a == 0, else all-zero mask.
  - `test_ct_bitmap_popcount_basic`, `test_ct_bitmap_popcount_null`

- `CT_084` -- `si32_ct_mask_lt_f` SHALL return the all-ones mask (0xFFFFFFFF) when a < b, else the all-zero mask (0x00000000).
  - `test_ct_bitmap_popcount_basic`, `test_ct_mask_eq_zero_basic`

### si32_constants

**Test file:** `test_si32_constants.c` -- **57 tests**

#### Requirement Coverage -- si32_constants

- `CON_001` -- Correct computation for valid inputs
  - `test_con_abs_safe_negative`, `test_con_abs_safe_positive`, `test_con_maximum_is_positive`
  - `test_con_minimum_is_negative`, `test_con_one_returns_one`, `test_con_sign_negative`
  - `test_con_sign_one`, `test_con_sign_positive`, `test_con_swap_nominal`
  - `test_con_swap_same_value`

- `CON_002` -- NULL pointer rejection
  - `test_con_abs_safe_null_result`, `test_con_clamp_null_result`
  - `test_con_error_string_null_pointer`, `test_con_swap_null_a`, `test_con_swap_null_b`
  - `test_con_swap_null_both`

- `CON_003` -- Overflow/error detection
  - `test_con_abs_safe_edge_neg_max`, `test_con_abs_safe_zero`
  - `test_con_clamp_domain_error_lo_gt_hi`, `test_con_error_string_edge_divide_by_zero_text`
  - `test_con_error_string_edge_unknown_text_exact`, `test_con_error_string_neg100`
  - `test_con_error_string_overflow`, `test_con_error_string_success`
  - `test_con_error_string_unknown`, `test_con_error_string_unknown_bv2`
  - `test_con_is_max_false_zero`, `test_con_is_min_false_zero`, `test_con_sign_neg_one`
  - `test_con_sign_zero`, `test_con_zero_returns_zero`

- `CON_004` -- Boundary value correctness
  - `test_con_abs_safe_max`, `test_con_abs_safe_min_plus_one`, `test_con_abs_safe_min_saturates`
  - `test_con_clamp_above_hi`, `test_con_clamp_at_hi`, `test_con_clamp_at_lo`
  - `test_con_clamp_below_lo`, `test_con_clamp_boundary_max`, `test_con_clamp_boundary_min`
  - `test_con_clamp_edge_full_range_max_value`, `test_con_clamp_edge_full_range_min_value`
  - `test_con_clamp_full_range`, `test_con_clamp_single_point`, `test_con_clamp_within_range`
  - `test_con_is_max_false_max_minus_one`, `test_con_is_max_false_min`, `test_con_is_max_true`
  - `test_con_is_min_false_max`, `test_con_is_min_false_min_plus_one`, `test_con_is_min_true`
  - `test_con_maximum_returns_int32_max`, `test_con_minimum_returns_int32_min`, `test_con_sign_max`
  - `test_con_sign_min`, `test_con_swap_boundary_values`, `test_con_swap_edge_alias_pointer`

#### Function-Level Requirement Coverage -- si32_constants

- `CON_005` -- `si32_con_abs_safe_f` SHALL return `SI32_SUCCESS` and store the saturating absolute value in `*result`; for `INT32_MIN` it SHALL store `INT32_MAX`; it SHALL return `SI32_ERROR_NULL_POINTER` if `result` is SI32_NULL_PTR.
  - `test_con_abs_safe_edge_neg_max`, `test_con_abs_safe_max`, `test_con_abs_safe_min_plus_one`
  - `test_con_abs_safe_min_saturates`, `test_con_abs_safe_negative`, `test_con_abs_safe_positive`
  - `test_con_abs_safe_zero`, `test_con_sign_neg_one`, `test_con_sign_one`

- `CON_006` -- `si32_con_one_f` SHALL return 1.
  - `test_con_maximum_is_positive`, `test_con_zero_returns_zero`

- `CON_007` -- `si32_con_sign_f` SHALL return -1 for negative values, 0 for zero, and +1 for positive values.
  - `test_con_is_max_false_max_minus_one`, `test_con_is_max_false_min`, `test_con_sign_max`
  - `test_con_sign_min`, `test_con_sign_negative`, `test_con_sign_one`, `test_con_sign_positive`
  - `test_con_sign_zero`

- `CON_008` -- `si32_con_swap_f` SHALL exchange the values at two non-null pointers and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` if either pointer is SI32_NULL_PTR.
  - `test_con_one_returns_one`, `test_con_swap_boundary_values`, `test_con_swap_edge_alias_pointer`
  - `test_con_swap_nominal`, `test_con_swap_null_a`, `test_con_swap_null_b`
  - `test_con_swap_same_value`, `test_con_zero_returns_zero`

- `CON_009` -- `si32_con_error_string_f` SHALL return a non-null static string for any `si32_error_t` value; for unrecognised error codes it SHALL return the static fallback string "Unknown error code".
  - `test_con_clamp_domain_error_lo_gt_hi`, `test_con_clamp_null_result`
  - `test_con_error_string_edge_divide_by_zero_text`, `test_con_error_string_null_pointer`
  - `test_con_error_string_overflow`, `test_con_error_string_success`
  - `test_con_error_string_unknown`, `test_con_error_string_unknown_bv2`, `test_con_swap_null_b`
  - `test_con_swap_null_both`

- `CON_010` -- `si32_con_is_min_f` SHALL return `SI32_TRUE` if and only if the argument equals `INT32_MIN`, and `SI32_FALSE` otherwise.
  - `test_con_error_string_edge_unknown_text_exact`, `test_con_error_string_unknown`
  - `test_con_is_min_false_max`, `test_con_is_min_false_zero`, `test_con_is_min_true`

- `CON_011` -- `si32_con_clamp_f` SHALL clamp `value` to `[lo, hi]` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` if `result` is SI32_NULL_PTR and `SI32_ERROR_DOMAIN` if `lo > hi`.
  - `test_con_abs_safe_min_plus_one`, `test_con_abs_safe_null_result`, `test_con_clamp_above_hi`
  - `test_con_clamp_at_hi`, `test_con_clamp_at_lo`, `test_con_clamp_below_lo`
  - `test_con_clamp_boundary_max`, `test_con_clamp_boundary_min`
  - `test_con_clamp_domain_error_lo_gt_hi`, `test_con_clamp_edge_full_range_max_value`
  - `test_con_clamp_edge_full_range_min_value`, `test_con_clamp_full_range`
  - `test_con_clamp_single_point`, `test_con_clamp_within_range`

### si32_control

**Test file:** `test_si32_control.c` -- **54 tests**

#### Requirement Coverage -- si32_control

- `CTL_001` -- Correct computation for valid inputs
  - `test_ctl_alpha_beta_step`, `test_ctl_branch_coverage`, `test_ctl_deadband_q16`
  - `test_ctl_deadband_step`, `test_ctl_derivative_filter_step`, `test_ctl_duplicate_breakpoint`
  - `test_ctl_feedforward_add`, `test_ctl_feedforward_add_normal`, `test_ctl_feedforward_sum`
  - `test_ctl_gain_schedule`, `test_ctl_gain_schedule_within`, `test_ctl_holdoff_deadband`
  - `test_ctl_holdoff_state_step`, `test_ctl_hysteresis_step`, `test_ctl_integrator_sat_step`
  - `test_ctl_kalman1d_predict`, `test_ctl_kalman1d_update`, `test_ctl_lead_lag_step`
  - `test_ctl_notch_step_q16_basic`, `test_ctl_notch_step_q16_negative_feedback_rounding`
  - `test_ctl_pi_step`, `test_ctl_pid_antiwindup`, `test_ctl_pid_backcalc`, `test_ctl_pid_bumpless`
  - `test_ctl_pid_variants`, `test_ctl_ramp_down`, `test_ctl_ramp_feedforward`, `test_ctl_residual`
  - `test_ctl_setpoint_ramp_decrease`, `test_ctl_setpoint_ramp_down_clamps_to_target`
  - `test_ctl_setpoint_ramp_step`, `test_ctl_smith_predictor`, `test_ctl_smith_predictor_mixed`
  - `test_ctl_smith_predictor_negative_delay_steps`, `test_ctl_smith_predictor_normal`
  - `test_ctl_state_lockout`, `test_ctl_state_lockout_requested_equals_current`
  - `test_ctl_state_lockout_step`

- `CTL_002` -- NULL pointer rejection
  - `test_ctl_gain_schedule_null_result`, `test_ctl_notch_step_q16_null`, `test_ctl_null_checks`

- `CTL_003` -- Overflow/error detection
  - `test_ctl_accel_limit_step_antiwindup_clamp_q16_et_al_overflow`
  - `test_ctl_smith_predictor_invalid_buf`

- `CTL_004` -- Boundary value correctness
  - `test_control_incremental_edge_wave`, `test_ctl_accel_limit_step`
  - `test_ctl_accel_limit_step_deadband_step_et_al_mixed`, `test_ctl_antiwindup_above_max`
  - `test_ctl_antiwindup_below_min`, `test_ctl_antiwindup_clamp`, `test_ctl_antiwindup_clamp_bv2`
  - `test_ctl_edge_paths`, `test_ctl_gain_schedule_boundary`, `test_ctl_jerk_limit_step`
  - `test_ctl_smith_predictor_edge_circular_buffer_wrap_exact`

#### Function-Level Requirement Coverage -- si32_control

- `CTL_005` -- `si32_ctl_alpha_beta_step_q16_f` SHALL update position and velocity estimates using g-h filter equations and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null position or velocity pointers.
  - `test_ctl_integrator_sat_step`, `test_ctl_lead_lag_step`

- `CTL_006` -- `si32_ctl_kalman1d_predict_q16_f` SHALL advance state and covariance by control input and process noise and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null state or covariance pointers.
  - `test_ctl_alpha_beta_step`, `test_ctl_lead_lag_step`

- `CTL_007` -- `si32_ctl_kalman1d_update_q16_f` SHALL update state and covariance by Kalman gain and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` when `measurement_noise_q16` is 0, and `SI32_ERROR_NULL_POINTER` for null pointers.
  - `test_ctl_alpha_beta_step`, `test_ctl_kalman1d_predict`

- `CTL_008` -- `si32_ctl_holdoff_state_step_f` SHALL implement debounce hold-off logic and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null counter or output_active pointers.
  - `test_ctl_accel_limit_step`, `test_ctl_jerk_limit_step`
  - `test_ctl_notch_step_q16_negative_feedback_rounding`, `test_ctl_null_checks`

- `CTL_009` -- `si32_ctl_pid_backcalc_q16_f` SHALL apply back-calculation anti-windup to the integral and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers.
  - `test_ctl_accel_limit_step`, `test_ctl_holdoff_deadband`, `test_ctl_holdoff_state_step`
  - `test_ctl_ramp_feedforward`

- `CTL_010` -- `si32_ctl_pid_bumpless_q16_f` SHALL adjust the integral for bumpless transfer and store `manual_output_q16` in `*result_q16`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers.
  - `test_ctl_holdoff_state_step`, `test_ctl_pid_backcalc`, `test_ctl_ramp_feedforward`

- `CTL_011` -- `si32_ctl_derivative_filter_step_q16_f` SHALL compute and store a first-order filtered derivative and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers.
  - `test_ctl_holdoff_deadband`, `test_ctl_pid_backcalc`, `test_ctl_pid_bumpless`
  - `test_ctl_ramp_feedforward`

- `CTL_012` -- `si32_ctl_notch_step_q16_f` SHALL perform one biquad IIR notch-filter step and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers.
  - `test_ctl_deadband_q16`, `test_ctl_holdoff_deadband`, `test_ctl_notch_step_q16_basic`
  - `test_ctl_notch_step_q16_null`, `test_ctl_ramp_feedforward`, `test_ctl_smith_predictor`

- `CTL_013` -- `si32_ctl_deadband_step_f` SHALL store 0 when `input` is within `[low, high]` and store `input` unchanged otherwise; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_derivative_filter_step`, `test_ctl_notch_step_q16_negative_feedback_rounding`
  - `test_ctl_null_checks`, `test_ctl_pid_bumpless`

- `CTL_014` -- `si32_ctl_hysteresis_step_f` SHALL assert or deassert the output according to hysteresis thresholds and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_deadband_step`, `test_ctl_derivative_filter_step`
  - `test_ctl_notch_step_q16_negative_feedback_rounding`

- `CTL_015` -- `si32_ctl_setpoint_ramp_step_f` SHALL move the setpoint toward target by at most `step` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_deadband_step`, `test_ctl_duplicate_breakpoint`, `test_ctl_edge_paths`
  - `test_ctl_feedforward_add_normal`, `test_ctl_holdoff_deadband`, `test_ctl_hysteresis_step`
  - `test_ctl_ramp_down`, `test_ctl_smith_predictor_normal`, `test_ctl_state_lockout`

- `CTL_016` -- `si32_ctl_feedforward_sum_q16_f` SHALL compute and store `feedback_q16 + feedforward_q16` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_hysteresis_step`, `test_ctl_setpoint_ramp_step`

- `CTL_017` -- `si32_ctl_residual_q16_f` SHALL compute and store `measurement_q16 - estimate_q16` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_feedforward_sum`, `test_ctl_setpoint_ramp_step`

- `CTL_018` -- `si32_ctl_state_lockout_step_f` SHALL enforce minimum dwell time before allowing a state transition and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_duplicate_breakpoint`, `test_ctl_feedforward_sum`, `test_ctl_ramp_down`
  - `test_ctl_residual`, `test_ctl_setpoint_ramp_down_clamps_to_target`
  - `test_ctl_smith_predictor_normal`

- `CTL_019` -- `si32_ctl_gain_schedule_f` SHALL interpolate gains from the breakpoint-gain table and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers and `SI32_ERROR_INVALID_ARGUMENT` for count < 2.
  - `test_ctl_antiwindup_below_min`, `test_ctl_edge_paths`, `test_ctl_residual`
  - `test_ctl_setpoint_ramp_decrease`, `test_ctl_setpoint_ramp_down_clamps_to_target`
  - `test_ctl_smith_predictor_invalid_buf`, `test_ctl_smith_predictor_mixed`
  - `test_ctl_state_lockout`, `test_ctl_state_lockout_requested_equals_current`
  - `test_ctl_state_lockout_step`

- `CTL_020` -- `si32_ctl_antiwindup_clamp_q16_f` SHALL apply back-calculation anti-windup clamping to the integral and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_antiwindup_above_max`, `test_ctl_gain_schedule`, `test_ctl_gain_schedule_boundary`
  - `test_ctl_gain_schedule_within`, `test_ctl_setpoint_ramp_decrease`
  - `test_ctl_smith_predictor_invalid_buf`, `test_ctl_smith_predictor_mixed`
  - `test_ctl_state_lockout_step`

- `CTL_021` -- `si32_ctl_feedforward_add_q16_f` SHALL compute and store `feedback_out + ff_gain_q16 * setpoint / 65536` and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_antiwindup_clamp`, `test_ctl_antiwindup_clamp_bv2`, `test_ctl_gain_schedule`
  - `test_ctl_gain_schedule_boundary`

- `CTL_022` -- `si32_ctl_deadband_q16_f` SHALL store 0 when `abs(error_q16) < deadband_q16` and store `error_q16` unchanged otherwise; it SHALL return `SI32_ERROR_NULL_POINTER` for a null result pointer.
  - `test_ctl_antiwindup_clamp`, `test_ctl_feedforward_add`

- `CTL_023` -- `si32_ctl_smith_predictor_f` SHALL compute the Smith-predictor compensated error and return `SI32_SUCCESS`; it SHALL return `SI32_ERROR_NULL_POINTER` for null pointers and `SI32_ERROR_INVALID_ARGUMENT` when `buf_size <= delay_steps`.
  - `test_ctl_antiwindup_above_max`, `test_ctl_antiwindup_below_min`
  - `test_ctl_antiwindup_clamp_bv2`, `test_ctl_deadband_q16`, `test_ctl_feedforward_add`
  - `test_ctl_feedforward_add_normal`, `test_ctl_gain_schedule_null_result`
  - `test_ctl_smith_predictor_negative_delay_steps`
  - `test_ctl_state_lockout_requested_equals_current`

- `CTL_025` -- `si32_ctl_jerk_limit_step_f` SHALL apply jerk and velocity limits to the step toward target and return the next value.
  - `test_ctl_kalman1d_predict`, `test_ctl_kalman1d_update`

- `CTL_026` -- `si32_ctl_accel_limit_step_f` SHALL apply acceleration and velocity limits to the step toward target and return the next value.
  - `test_ctl_jerk_limit_step`, `test_ctl_kalman1d_update`

### si32_convert

**Test file:** `test_si32_convert.c` -- **22 tests**

#### Requirement Coverage -- si32_convert

- `CVT_001` -- Correct computation for valid inputs
  - `test_cvt_bcd`, `test_cvt_from_u16_checked`, `test_cvt_from_u32_checked`
  - `test_cvt_from_u8_checked`, `test_cvt_gray`, `test_cvt_is_negative`, `test_cvt_sign_extend24`
  - `test_cvt_sign_magnitude`, `test_cvt_to_size_checked`, `test_cvt_to_u16_checked`
  - `test_cvt_to_u16_sat`, `test_cvt_to_u32_checked`, `test_cvt_to_u8_checked`, `test_cvt_to_u8_sat`
  - `test_cvt_try_from_size`

- `CVT_002` -- NULL pointer rejection
  - `test_cvt_null_checks`

- `CVT_003` -- Overflow/error detection
  - `test_cvt_from_gray_edge_zero_exact`, `test_cvt_overflow_range`, `test_cvt_zero_extend24`

- `CVT_004` -- Boundary value correctness
  - `test_convert_incremental_edge_wave`, `test_cvt_to_u16_wrap`, `test_cvt_to_u8_wrap`

#### Function-Level Requirement Coverage -- si32_convert

- `CVT_005` -- `si32_cvt_to_u16_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for values outside [0, 65535].
  - `test_cvt_from_u8_checked`, `test_cvt_is_negative`, `test_cvt_to_u32_checked`

- `CVT_006` -- `si32_cvt_to_u8_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for values outside [0, 255].
  - `test_cvt_is_negative`, `test_cvt_to_u16_checked`, `test_cvt_to_u32_checked`

- `CVT_007` -- `si32_cvt_to_u16_sat_f` SHALL saturate to 0 for negative values and to UINT16_MAX for values > 65535.
  - `test_cvt_to_u16_checked`, `test_cvt_to_u8_checked`

- `CVT_008` -- `si32_cvt_to_u8_sat_f` SHALL saturate to 0 for negative values and to UINT8_MAX for values > 255.
  - `test_cvt_to_u16_sat`, `test_cvt_to_u8_checked`

- `CVT_009` -- `si32_cvt_to_u16_wrap_f` SHALL return the low 16 bits of the input; result is in [0, 65535].
  - `test_cvt_to_u16_sat`, `test_cvt_to_u8_sat`

- `CVT_010` -- `si32_cvt_to_u8_wrap_f` SHALL return the low 8 bits of the input; result is in [0, 255].
  - `test_cvt_to_u16_wrap`, `test_cvt_to_u8_sat`

- `CVT_011` -- `si32_cvt_sign_extend24_f` SHALL correctly sign-extend the 24-bit field in bits [23:0] to a full 32-bit signed integer.
  - `test_cvt_is_negative`, `test_cvt_to_u16_wrap`, `test_cvt_to_u8_wrap`

- `CVT_012` -- `si32_cvt_zero_extend24_f` SHALL correctly zero-extend bits [23:0] to 32 bits, clearing bits [31:24].
  - `test_cvt_is_negative`, `test_cvt_sign_extend24`, `test_cvt_to_u8_wrap`

- `CVT_013` -- `si32_cvt_try_from_size_f` SHALL return `SI32_ERROR_OVERFLOW` when the source value exceeds INT32_MAX.
  - `test_cvt_is_negative`, `test_cvt_sign_extend24`, `test_cvt_zero_extend24`

- `CVT_014` -- `si32_cvt_to_size_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for negative input values.
  - `test_cvt_is_negative`, `test_cvt_try_from_size`, `test_cvt_zero_extend24`

- `CVT_015` -- `si32_cvt_to_bcd_f` SHALL return `SI32_ERROR_OUT_OF_RANGE` for values outside [0, 99].
  - `test_cvt_gray`, `test_cvt_is_negative`, `test_cvt_to_size_checked`

- `CVT_016` -- `si32_cvt_from_bcd_f` SHALL return `SI32_ERROR_DOMAIN` when either the tens nibble (bits [7:4]) or units nibble (bits [3:0]) exceeds 9.
  - `test_cvt_gray`, `test_cvt_is_negative`, `test_cvt_to_size_checked`

- `CVT_017` -- `si32_cvt_to_sign_magnitude_f` SHALL return `SI32_ERROR_OVERFLOW` for INT32_MIN, which has no sign-magnitude representation.
  - `test_cvt_gray`, `test_cvt_is_negative`

- `CVT_018` -- `si32_cvt_from_sign_magnitude_f` SHALL return `SI32_ERROR_OVERFLOW` for the negative-zero encoding (0x80000000).
  - `test_cvt_gray`, `test_cvt_is_negative`

- `CVT_019` -- `si32_cvt_is_negative_f` SHALL return `SI32_TRUE` if and only if the input is strictly less than zero.
  - (none)

- `CVT_020` -- `si32_cvt_from_u32_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for any input value exceeding `INT32_MAX`; SHALL store the result and return `SI32_SUCCESS` for all representable values; SHALL return `SI32_ERROR_NULL_POINTER` for a NULL output pointer.
  - (none)

- `CVT_021` -- `si32_cvt_from_u16_checked_f` SHALL widen any `si32_u16_t` value to `si32_t` without overflow (every u16 value is representable); SHALL store the result and return `SI32_SUCCESS` for all inputs; SHALL return `SI32_ERROR_NULL_POINTER` for a NULL output pointer.
  - `test_cvt_from_u32_checked`

- `CVT_022` -- `si32_cvt_from_u8_checked_f` SHALL widen any `si32_u8_t` value to `si32_t` without overflow (every u8 value is representable); SHALL store the result and return `SI32_SUCCESS` for all inputs; SHALL return `SI32_ERROR_NULL_POINTER` for a NULL output pointer.
  - `test_cvt_from_u16_checked`

- `CVT_023` -- `si32_cvt_to_u32_checked_f` SHALL return `SI32_ERROR_OVERFLOW` for any negative input; SHALL store the cast result and return `SI32_SUCCESS` for non-negative inputs; SHALL return `SI32_ERROR_NULL_POINTER` for a NULL output pointer.
  - `test_cvt_from_u8_checked`

- `CVT_029` -- `si32_cvt_to_gray_f` SHALL convert a two's-complement binary integer to its Gray code representation via XOR-shift.
  - `test_cvt_to_size_checked`, `test_cvt_try_from_size`

- `CVT_031` -- `si32_cvt_from_gray_f` SHALL convert a Gray code value back to binary, forming a lossless roundtrip with `si32_cvt_to_gray_f`.
  - `test_cvt_to_size_checked`, `test_cvt_try_from_size`

### si32_cryptography

**Test file:** `test_si32_cryptography.c` -- **208 tests**

#### Requirement Coverage -- si32_cryptography

- `CRY_001` -- Correct computation for valid inputs
  - `test_cry_aes_inv_mixcolumns_all_high`, `test_cry_aes_inv_mixcolumns_all_low`
  - `test_cry_aes_inv_mixcolumns_word_basic`, `test_cry_aes_mixcolumns_all_high`
  - `test_cry_aes_mixcolumns_all_low`, `test_cry_aes_mixcolumns_word_basic`
  - `test_cry_aes_sbox_bitslice_basic`, `test_cry_aes_sbox_various`, `test_cry_ascon_round_basic`
  - `test_cry_barrett_reduce`, `test_cry_barrett_reduce_basic`
  - `test_cry_barrett_reduce_negative_r_branch`, `test_cry_blake2s_g_basic`
  - `test_cry_chacha20_quarter_round`, `test_cry_constant_time_memzero_basic`
  - `test_cry_crypto_mgf1_counter_mix_basic`, `test_cry_des_pbox`
  - `test_cry_dh_small_subgroup_check_basic`, `test_cry_dh_subgroup_check`
  - `test_cry_feistel_balanced`, `test_cry_gcm_inc32_basic`, `test_cry_ghash_mul_step_basic`
  - `test_cry_gift_sbox_basic`, `test_cry_gift_sbox_out_of_range_hi`
  - `test_cry_hchacha20_core_basic`, `test_cry_hkdf_mix_basic`, `test_cry_hmac_pads`
  - `test_cry_keccak_theta_d_basic`, `test_cry_lfsr_feedback`, `test_cry_lfsr_feedback_nonzero`
  - `test_cry_lfsr_maximal`, `test_cry_lfsr_maximal_bv2`, `test_cry_lfsr_maximal_feedback_set`
  - `test_cry_lfsr_maximal_step`, `test_cry_lfsr_maximal_xor`, `test_cry_lfsr_odd_state`
  - `test_cry_mixcolumns_word_barrett_reduce_subgroup_check_modinv_ct_mixed`
  - `test_cry_modinv_ct_basic`, `test_cry_montgomery_mul`, `test_cry_montgomery_mul_step_basic`
  - `test_cry_montgomery_reduce`, `test_cry_montgomery_reduce_basic`
  - `test_cry_poly1305_block_step_basic`, `test_cry_present_sbox`, `test_cry_present_sbox_inv_basic`
  - `test_cry_present_sbox_inv_out_of_range_hi`, `test_cry_present_sbox_negative`
  - `test_cry_present_sbox_out_of_range`, `test_cry_present_sbox_out_of_range_hi`
  - `test_cry_present_sbox_valid`, `test_cry_rc4_swap_basic`, `test_cry_rsa_export_be_basic`
  - `test_cry_rsa_export_be_padding`, `test_cry_rsa_import_be_basic`, `test_cry_rsa_modexp_odd_exp`
  - `test_cry_rsa_modexp_private_ct_basic`, `test_cry_rsa_modexp_public_basic`
  - `test_cry_rsa_modexp_public_even_exponent`, `test_cry_sha1_basic`, `test_cry_sha1_f_round_50`
  - `test_cry_sha256_ch_basic`, `test_cry_sha256_maj_basic`, `test_cry_sha256_round_basic`
  - `test_cry_sha256_schedule_step_basic`, `test_cry_sha256_sigma`, `test_cry_simon32_round`
  - `test_cry_simon32_round_inv_basic`, `test_cry_siphash_round`, `test_cry_siphashinalize_basic`
  - `test_cry_speck32_round`, `test_cry_speck32_round_inv_basic`, `test_cry_trivium_step`
  - `test_cry_xtea_round`, `test_cry_xtea_round_decrypt_basic`

- `CRY_002` -- NULL pointer rejection
  - `test_cry_aes_inv_mixcol_null`, `test_cry_aes_inv_mixcolumns_null`
  - `test_cry_aes_inv_mixcolumns_word_null`, `test_cry_aes_mixcol_null`
  - `test_cry_aes_mixcolumns_null`, `test_cry_aes_mixcolumns_word_null`
  - `test_cry_aes_sbox_bitslice_null`, `test_cry_ascon_null_o0`, `test_cry_ascon_null_o1`
  - `test_cry_ascon_null_o3`, `test_cry_ascon_null_o4`, `test_cry_ascon_round_null`
  - `test_cry_ascon_round_null_bv2`, `test_cry_ascon_round_null_o2`, `test_cry_ascon_round_null_o4`
  - `test_cry_barrett_reduce_null`, `test_cry_blake2s_g_null`, `test_cry_blake2s_g_null_oa`
  - `test_cry_blake2s_g_null_ob`, `test_cry_blake2s_g_null_oc`, `test_cry_blake2s_g_null_od`
  - `test_cry_chacha20_null_a`, `test_cry_chacha20_qr_null`, `test_cry_chacha_quarter_null`
  - `test_cry_constant_time_memzero_null`, `test_cry_crypto_mgf1_counter_mix_null`
  - `test_cry_dh_small_subgroup_check_null`, `test_cry_gcm_inc32_null`, `test_cry_ghash_mul_null`
  - `test_cry_ghash_mul_step_null`, `test_cry_gift_sbox_null`, `test_cry_gift_sbox_null_bv2`
  - `test_cry_hchacha20_core_null`, `test_cry_hchacha20_null_input`
  - `test_cry_hchacha20_null_output`, `test_cry_modinv_ct_null`, `test_cry_montgomery_mul_step_null`
  - `test_cry_montgomery_reduce_null`, `test_cry_montgomery_reduce_null_bv2`
  - `test_cry_poly1305_block_step_null`, `test_cry_present_sbox_inv_null`
  - `test_cry_present_sbox_inv_null_bv2`, `test_cry_present_sbox_null`, `test_cry_rc4_swap_null`
  - `test_cry_rc4_swap_null_bv2`, `test_cry_rsa_export_be_null`, `test_cry_rsa_export_null_bytes`
  - `test_cry_rsa_export_null_limbs`, `test_cry_rsa_import_be_null`
  - `test_cry_rsa_import_null_bytes`, `test_cry_rsa_import_null_limbs`
  - `test_cry_rsa_modexp_null_exp`, `test_cry_rsa_modexp_null_mod`
  - `test_cry_rsa_modexp_priv_null_exp`, `test_cry_rsa_modexp_private_ct_null`
  - `test_cry_rsa_modexp_private_null`, `test_cry_rsa_modexp_private_null_exp`
  - `test_cry_rsa_modexp_private_null_mod`, `test_cry_rsa_modexp_public_null`
  - `test_cry_rsa_modexp_public_null_bv2`, `test_cry_sha256_round_null`
  - `test_cry_sha256_round_null_bv2`, `test_cry_sha256_round_null_d`, `test_cry_sha256_round_null_h`
  - `test_cry_sha256_schedule_step_null`, `test_cry_simon32_inv_null_xo`
  - `test_cry_simon32_inv_null_yo`, `test_cry_simon32_null_xo`, `test_cry_simon32_null_yo`
  - `test_cry_simon32_round_inv_null`, `test_cry_siphash_finalize_null`, `test_cry_siphash_null_v1`
  - `test_cry_siphash_round_null`, `test_cry_siphashinalize_null`, `test_cry_speck32_inv_null_xo`
  - `test_cry_speck32_inv_null_yo`, `test_cry_speck32_null_xo`, `test_cry_speck32_null_yo`
  - `test_cry_speck32_round_inv_null`, `test_cry_xtea_decrypt_null_v0`
  - `test_cry_xtea_decrypt_null_v1`, `test_cry_xtea_round_decrypt_null`
  - `test_cry_xtea_round_null_v0`, `test_cry_xtea_round_null_v1`, `test_crypto_wipe_null`

- `CRY_003` -- Overflow/error detection
  - `test_cry_aes_sbox_bitslice_barrett_reduce_et_al_overflow`, `test_cry_barrett_reduce_m_zero`
  - `test_cry_constant_time_memzero_neg_len`, `test_cry_error_paths`
  - `test_cry_gcm_inc32_edge_wrap_to_zero`, `test_cry_gift_sbox_invalid`, `test_cry_gift_sbox_neg`
  - `test_cry_gift_sbox_out_of_range_neg`, `test_cry_lfsr_feedback_zero_branch`
  - `test_cry_lfsr_state_zero`, `test_cry_lfsr_zero_state`, `test_cry_montgomery_reduce_div_zero`
  - `test_cry_montgomery_reduce_m_zero`, `test_cry_present_sbox_inv_neg`
  - `test_cry_present_sbox_inv_out_of_range_neg`, `test_cry_present_sbox_invalid`
  - `test_cry_present_sbox_out_of_range_neg`, `test_cry_rsa_export_be_zero_count`
  - `test_cry_rsa_export_invalid_count`, `test_cry_rsa_export_limb_overflow`
  - `test_cry_rsa_import_invalid_count`, `test_cry_rsa_import_limb_overflow`
  - `test_cry_rsa_modexp_exp_count_zero`, `test_cry_rsa_modexp_mod_count_zero`
  - `test_cry_rsa_modexp_modulus_zero`, `test_cry_rsa_modexp_priv_mod_count_zero`
  - `test_cry_rsa_modexp_priv_result_count_zero`, `test_cry_rsa_modexp_private_div_zero`
  - `test_cry_rsa_modexp_private_exp_count_zero`, `test_cry_rsa_modexp_private_invalid_count`
  - `test_cry_rsa_modexp_private_zero_count`, `test_cry_rsa_modexp_public_div_zero`
  - `test_cry_rsa_modexp_public_exp_count_zero`, `test_cry_rsa_modexp_public_invalid_count`
  - `test_cry_rsa_modexp_public_mod_count_zero`, `test_cry_rsa_modexp_public_result_count_zero`
  - `test_cry_rsa_modexp_public_zero_count`, `test_cry_rsa_modexp_public_zero_mod`
  - `test_cry_rsa_private_count_zero`, `test_crypto_barrett_neg_r`, `test_crypto_dh_mod_zero`

- `CRY_004` -- Boundary value correctness
  - `test_cry_crypto_mgf1_counter_mix_edge_xor_exact`
  - `test_cry_feistel_balanced_edge_exact_round_mix`, `test_cry_gcm_inc32_max`
  - `test_cry_modinv_ct_edge_known_inverse`, `test_cry_poly1305_clamp`
  - `test_cry_rsa_export_be_edge_cross_limb_serialization`
  - `test_cry_rsa_import_be_edge_cross_limb_packing`, `test_cry_trivium_step_edge_xor_exact`

#### Function-Level Requirement Coverage -- si32_cryptography

- `CRY_005` -- `si32_cry_xtea_round_f` SHALL produce the correct XTEA round output for given v0, v1, k0, k1, and sum.
  - `test_cry_gcm_inc32_basic`, `test_cry_gcm_inc32_max`, `test_cry_lfsr_maximal`
  - `test_cry_sha256_round_null_d`, `test_cry_trivium_step`, `test_cry_xtea_round_null_v0`

- `CRY_006` -- `si32_cry_speck32_round_f` SHALL produce the correct SPECK-32 round output.
  - `test_cry_gcm_inc32_basic`, `test_cry_lfsr_maximal`, `test_cry_speck32_null_xo`
  - `test_cry_xtea_decrypt_null_v0`, `test_cry_xtea_decrypt_null_v1`, `test_cry_xtea_round`

- `CRY_007` -- `si32_cry_simon32_round_f` SHALL produce the correct SIMON-32 round output.
  - `test_cry_gcm_inc32_basic`, `test_cry_simon32_null_xo`, `test_cry_speck32_inv_null_xo`
  - `test_cry_speck32_inv_null_yo`, `test_cry_speck32_round`, `test_cry_xtea_round`

- `CRY_008` -- `si32_cry_present_sbox_f` SHALL return `SI32_ERROR_OUT_OF_RANGE` for nibble values outside [0, 15].
  - `test_cry_chacha20_null_a`, `test_cry_gcm_inc32_basic`, `test_cry_lfsr_maximal_bv2`
  - `test_cry_lfsr_state_zero`, `test_cry_present_sbox_inv_null_bv2`
  - `test_cry_present_sbox_invalid`, `test_cry_present_sbox_null`
  - `test_cry_present_sbox_out_of_range_neg`, `test_cry_present_sbox_valid`
  - `test_cry_simon32_inv_null_xo`, `test_cry_simon32_inv_null_yo`, `test_cry_simon32_round`
  - `test_cry_siphash_round_null`, `test_cry_speck32_round`

- `CRY_009` -- `si32_cry_feistel_balanced_f` SHALL compute the balanced Feistel transform (new_left = right, new_right = left XOR f(right, key)).
  - `test_cry_gcm_inc32_basic`, `test_cry_present_sbox`
  - `test_cry_rsa_modexp_private_exp_count_zero`, `test_cry_sha256_sigma`
  - `test_cry_trivium_step_edge_xor_exact`

- `CRY_010` -- `si32_cry_sha256_round_f` SHALL update state words d and h according to the SHA-256 round equations.
  - `test_cry_aes_inv_mixcol_null`, `test_cry_gcm_inc32_max`, `test_cry_ghash_mul_null`
  - `test_cry_lfsr_feedback`, `test_cry_lfsr_maximal_feedback_set`, `test_cry_rc4_swap_null_bv2`
  - `test_cry_sha256_ch_basic`, `test_cry_sha256_maj_basic`, `test_cry_sha256_round_null`

- `CRY_011` -- `si32_cry_siphash_finalize_f` SHALL produce the correct finalized SipHash tag.
  - `test_cry_gcm_inc32_basic`, `test_cry_gift_sbox_neg`, `test_cry_keccak_theta_d_basic`
  - `test_cry_present_sbox_inv_neg`, `test_cry_sha256_schedule_step_basic`
  - `test_cry_siphashinalize_null`

- `CRY_012` -- `si32_cry_montgomery_reduce_f` SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` when m == 0.
  - `test_cry_aes_inv_mixcolumns_all_low`, `test_cry_aes_inv_mixcolumns_null`
  - `test_cry_gcm_inc32_basic`, `test_cry_gift_sbox_invalid`, `test_cry_montgomery_reduce_null`
  - `test_cry_montgomery_reduce_null_bv2`, `test_cry_present_sbox_negative`
  - `test_cry_present_sbox_out_of_range`, `test_cry_present_sbox_valid`
  - `test_cry_siphashinalize_basic`, `test_cry_siphashinalize_null`

- `CRY_013` -- `si32_cry_montgomery_mul_step_f` SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` when m == 0.
  - `test_cry_gcm_inc32_basic`, `test_cry_montgomery_mul_step_null`, `test_cry_montgomery_reduce`
  - `test_cry_montgomery_reduce_basic`, `test_cry_montgomery_reduce_null`
  - `test_cry_present_sbox_out_of_range`

- `CRY_014` -- `si32_cry_barrett_reduce_f` SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` when m == 0.
  - `test_cry_aes_sbox_various`, `test_cry_barrett_reduce_null`, `test_cry_gcm_inc32_basic`
  - `test_cry_gcm_inc32_null`, `test_cry_gift_sbox_invalid`, `test_cry_lfsr_feedback_zero_branch`
  - `test_cry_montgomery_mul`, `test_cry_montgomery_mul_step_basic`
  - `test_cry_montgomery_mul_step_null`, `test_cry_montgomery_reduce`
  - `test_cry_montgomery_reduce_m_zero`

- `CRY_015` -- `si32_cry_dh_small_subgroup_check_f` SHALL set *safe to `SI32_TRUE` only when x^order == 1 (mod mod).
  - `test_cry_barrett_reduce`, `test_cry_dh_small_subgroup_check_null`, `test_cry_gcm_inc32_basic`
  - `test_cry_gcm_inc32_null`, `test_cry_modinv_ct_basic`, `test_cry_modinv_ct_null`
  - `test_cry_montgomery_mul`, `test_crypto_barrett_neg_r`

- `CRY_016` -- `si32_cry_aes_sbox_bitslice_f` SHALL produce the AES SubBytes output for any 8-bit input.
  - `test_cry_aes_sbox_bitslice_null`, `test_cry_gcm_inc32_basic`, `test_cry_lfsr_maximal_step`
  - `test_cry_lfsr_maximal_xor`, `test_cry_poly1305_block_step_basic`
  - `test_cry_poly1305_block_step_null`

- `CRY_017` -- `si32_cry_modinv_f` SHALL return `SI32_ERROR_NOT_INVERTIBLE` when gcd(a, m) != 1.
  - `test_cry_barrett_reduce_basic`, `test_cry_crypto_mgf1_counter_mix_edge_xor_exact`
  - `test_cry_modinv_ct_null`

- `CRY_018` -- `si32_cry_xtea_round_decrypt_f` SHALL be the inverse of `si32_cry_xtea_round_f` for all valid inputs.
  - `test_cry_rc4_swap_basic`, `test_cry_rc4_swap_null`, `test_cry_xtea_decrypt_null_v0`
  - `test_cry_xtea_round_decrypt_null`, `test_cry_xtea_round_null_v0`, `test_cry_xtea_round_null_v1`

- `CRY_019` -- `si32_cry_speck32_round_inv_f` SHALL be the inverse of `si32_cry_speck32_round_f` for all valid inputs.
  - `test_cry_speck32_inv_null_xo`, `test_cry_speck32_null_xo`, `test_cry_speck32_null_yo`
  - `test_cry_speck32_round_inv_null`, `test_cry_xtea_round_decrypt_basic`
  - `test_cry_xtea_round_decrypt_null`

- `CRY_020` -- `si32_cry_simon32_round_inv_f` SHALL be the inverse of `si32_cry_simon32_round_f` for all valid inputs.
  - `test_cry_simon32_inv_null_xo`, `test_cry_simon32_null_xo`, `test_cry_simon32_null_yo`
  - `test_cry_simon32_round_inv_null`, `test_cry_speck32_round_inv_basic`
  - `test_cry_speck32_round_inv_null`

- `CRY_021` -- `si32_cry_present_sbox_inv_f` SHALL return `SI32_ERROR_OUT_OF_RANGE` for nibble values outside [0, 15].
  - `test_cry_ascon_round_null_bv2`, `test_cry_present_sbox_inv_null`
  - `test_cry_present_sbox_inv_out_of_range_neg`, `test_cry_present_sbox_null`
  - `test_cry_present_sbox_out_of_range_hi`, `test_cry_present_sbox_out_of_range_neg`
  - `test_cry_simon32_inv_null_yo`, `test_cry_simon32_round_inv_basic`
  - `test_cry_simon32_round_inv_null`, `test_cry_siphash_null_v1`

- `CRY_022` -- `si32_cry_ascon_round_f` SHALL apply the Ascon permutation round to all five state words correctly.
  - `test_cry_aes_sbox_bitslice_basic`, `test_cry_aes_sbox_bitslice_null`, `test_cry_ascon_null_o0`
  - `test_cry_ascon_null_o1`, `test_cry_ascon_round_null`, `test_cry_ascon_round_null_o2`
  - `test_cry_blake2s_g_null_oc`, `test_cry_gift_sbox_out_of_range_hi`
  - `test_cry_gift_sbox_out_of_range_neg`, `test_cry_lfsr_feedback_nonzero`
  - `test_cry_lfsr_maximal_feedback_set`, `test_cry_rsa_modexp_modulus_zero`
  - `test_cry_rsa_private_count_zero`, `test_cry_sha256_round_null_h`

- `CRY_023` -- `si32_cry_gift_sbox_f` SHALL return `SI32_ERROR_OUT_OF_RANGE` for nibble values outside [0, 15].
  - `test_cry_gift_sbox_null`, `test_cry_gift_sbox_null_bv2`, `test_cry_gift_sbox_out_of_range_neg`
  - `test_cry_present_sbox_inv_basic`, `test_cry_present_sbox_inv_neg`
  - `test_cry_present_sbox_inv_null`, `test_cry_present_sbox_inv_out_of_range_hi`
  - `test_cry_present_sbox_inv_out_of_range_neg`, `test_cry_present_sbox_invalid`
  - `test_cry_present_sbox_negative`, `test_cry_siphash_null_v1`

- `CRY_024` -- `si32_cry_ghash_mul_step_f` SHALL compute the GF(2^32) carry-less multiplication step.
  - `test_cry_aes_mixcol_null`, `test_cry_ascon_round_basic`, `test_cry_ascon_round_null`
  - `test_cry_ghash_mul_step_null`, `test_cry_siphash_finalize_null`

- `CRY_025` -- `si32_cry_rsa_import_be_f` SHALL return `SI32_ERROR_INVALID_ARGUMENT` when byte_count == 0 or limb_count == 0.
  - `test_cry_aes_inv_mixcolumns_word_basic`, `test_cry_constant_time_memzero_basic`
  - `test_cry_constant_time_memzero_neg_len`, `test_cry_constant_time_memzero_null`
  - `test_cry_crypto_mgf1_counter_mix_edge_xor_exact`, `test_cry_modinv_ct_edge_known_inverse`
  - `test_cry_montgomery_reduce_div_zero`, `test_cry_montgomery_reduce_null_bv2`
  - `test_cry_rsa_import_be_null`, `test_cry_rsa_import_null_bytes`
  - `test_cry_rsa_import_null_limbs`

- `CRY_026` -- `si32_cry_rsa_export_be_f` SHALL return `SI32_ERROR_INVALID_ARGUMENT` when limb_count == 0 or byte_count == 0.
  - `test_cry_constant_time_memzero_neg_len`, `test_cry_modinv_ct_edge_known_inverse`
  - `test_cry_rsa_export_be_null`, `test_cry_rsa_export_be_zero_count`
  - `test_cry_rsa_export_null_bytes`, `test_cry_rsa_export_null_limbs`
  - `test_cry_rsa_import_be_basic`, `test_cry_rsa_import_be_edge_cross_limb_packing`
  - `test_cry_rsa_import_be_null`, `test_cry_rsa_import_invalid_count`
  - `test_cry_rsa_import_limb_overflow`, `test_cry_rsa_import_null_limbs`
  - `test_cry_rsa_modexp_private_zero_count`, `test_cry_rsa_modexp_public_zero_count`

- `CRY_027` -- `si32_cry_rsa_modexp_public_f` SHALL compute base^exponent mod modulus using square-and-multiply over limb arrays.
  - `test_cry_ascon_null_o1`, `test_cry_ascon_null_o3`, `test_cry_ascon_round_null_o2`
  - `test_cry_ascon_round_null_o4`, `test_cry_barrett_reduce_negative_r_branch`
  - `test_cry_chacha_quarter_null`, `test_cry_lfsr_feedback_zero_branch`, `test_cry_lfsr_odd_state`
  - `test_cry_rsa_export_be_basic`, `test_cry_rsa_export_be_null`
  - `test_cry_rsa_export_invalid_count`, `test_cry_rsa_export_null_bytes`
  - `test_cry_rsa_modexp_exp_count_zero`, `test_cry_rsa_modexp_mod_count_zero`
  - `test_cry_rsa_modexp_null_exp`, `test_cry_rsa_modexp_null_mod`
  - `test_cry_rsa_modexp_public_exp_count_zero`, `test_cry_rsa_modexp_public_invalid_count`
  - `test_cry_rsa_modexp_public_mod_count_zero`, `test_cry_rsa_modexp_public_null`
  - `test_cry_rsa_modexp_public_null_bv2`, `test_cry_rsa_modexp_public_zero_mod`
  - `test_cry_sha1_f_round_50`, `test_cry_sha256_round_null_bv2`

- `CRY_028` -- `si32_cry_rsa_modexp_private_ct_f` SHALL execute with a constant-time branch pattern independent of private key bits.
  - `test_cry_barrett_reduce_negative_r_branch`, `test_cry_blake2s_g_null_ob`
  - `test_cry_chacha_quarter_null`, `test_cry_rsa_modexp_mod_count_zero`
  - `test_cry_rsa_modexp_modulus_zero`, `test_cry_rsa_modexp_odd_exp`
  - `test_cry_rsa_modexp_priv_mod_count_zero`, `test_cry_rsa_modexp_priv_null_exp`
  - `test_cry_rsa_modexp_private_ct_null`, `test_cry_rsa_modexp_private_invalid_count`
  - `test_cry_rsa_modexp_private_null`, `test_cry_rsa_modexp_private_null_exp`
  - `test_cry_rsa_modexp_public_basic`, `test_cry_rsa_modexp_public_div_zero`
  - `test_cry_rsa_modexp_public_even_exponent`, `test_cry_rsa_modexp_public_invalid_count`
  - `test_cry_rsa_modexp_public_null`, `test_cry_rsa_modexp_public_result_count_zero`
  - `test_cry_rsa_modexp_public_zero_count`, `test_cry_rsa_modexp_public_zero_mod`

- `CRY_029` -- `si32_cry_crypto_mgf1_counter_mix_f` SHALL return seed_word XOR counter.
  - `test_cry_crypto_mgf1_counter_mix_null`, `test_cry_feistel_balanced_edge_exact_round_mix`
  - `test_cry_rsa_modexp_private_ct_basic`, `test_cry_rsa_modexp_private_ct_null`
  - `test_cry_trivium_step_edge_xor_exact`

- `CRY_030` -- `si32_cry_hchacha20_core_f` SHALL apply exactly 20 ChaCha20 quarter-rounds to the 16-word input and return 8 output words.
  - `test_cry_crypto_mgf1_counter_mix_basic`, `test_cry_crypto_mgf1_counter_mix_null`
  - `test_cry_hchacha20_core_null`, `test_cry_hchacha20_null_input`
  - `test_cry_rsa_modexp_private_div_zero`, `test_cry_rsa_modexp_private_invalid_count`

- `CRY_031` -- `si32_cry_blake2s_g_f` SHALL apply the BLAKE2s G mixing function, updating all four output words correctly.
  - `test_cry_blake2s_g_null`, `test_cry_blake2s_g_null_oa`, `test_cry_hchacha20_core_basic`
  - `test_cry_hchacha20_core_null`, `test_cry_hchacha20_null_input`
  - `test_cry_hchacha20_null_output`, `test_cry_rsa_modexp_priv_mod_count_zero`
  - `test_cry_rsa_modexp_priv_result_count_zero`, `test_cry_rsa_modexp_public_mod_count_zero`
  - `test_cry_rsa_modexp_public_result_count_zero`

- `CRY_032` -- `si32_cry_sha256_schedule_step_f` SHALL compute the SHA-256 message schedule word W[t] = sigma1(W[t-2]) + W[t-7] + sigma0(W[t-15]) + W[t-16].
  - `test_cry_sha256_round_basic`, `test_cry_sha256_round_null`
  - `test_cry_sha256_schedule_step_null`

- `CRY_033` -- `si32_cry_poly1305_block_step_f` SHALL accumulate acc + block, multiply by r, and add s with wrapping arithmetic.
  - `test_cry_dh_small_subgroup_check_basic`, `test_cry_hkdf_mix_basic`
  - `test_cry_poly1305_block_step_null`

- `CRY_034` -- `si32_cry_aes_mixcolumns_word_f` SHALL apply the AES MixColumns GF(2^8) transform to a packed 32-bit column.
  - `test_cry_aes_mixcolumns_all_high`, `test_cry_aes_mixcolumns_all_low`
  - `test_cry_aes_mixcolumns_word_null`, `test_cry_ascon_null_o0`, `test_cry_ascon_null_o4`
  - `test_cry_ghash_mul_step_basic`, `test_cry_ghash_mul_step_null`, `test_cry_gift_sbox_neg`
  - `test_cry_siphash_finalize_null`

- `CRY_035` -- `si32_cry_aes_inv_mixcolumns_word_f` SHALL be the inverse of `si32_cry_aes_mixcolumns_word_f`.
  - `test_cry_aes_inv_mixcolumns_all_high`, `test_cry_aes_inv_mixcolumns_all_low`
  - `test_cry_aes_inv_mixcolumns_word_null`, `test_cry_aes_mixcolumns_all_low`
  - `test_cry_aes_mixcolumns_null`, `test_cry_aes_mixcolumns_word_basic`
  - `test_cry_aes_mixcolumns_word_null`, `test_cry_rsa_export_be_padding`
  - `test_cry_rsa_export_be_zero_count`

- `CRY_036` -- `si32_cry_gcm_inc32_f` SHALL increment the low 32 bits of the counter with wrapping overflow at 2^32.
  - `test_cry_blake2s_g_basic`, `test_cry_blake2s_g_null`, `test_cry_gcm_inc32_null`
  - `test_cry_lfsr_zero_state`, `test_cry_rc4_swap_null_bv2`
  - `test_cry_rsa_export_be_edge_cross_limb_serialization`
  - `test_cry_rsa_import_be_edge_cross_limb_packing`

- `CRY_042` -- `si32_cry_sha256_sigma1_f` SHALL compute ROTR(x,17) XOR ROTR(x,19) XOR SHR(x,10).
  - `test_cry_present_sbox`

- `CRY_043` -- `si32_cry_sha256_Sigma0_f` SHALL compute ROTR(x,2) XOR ROTR(x,13) XOR ROTR(x,22).
  - `test_cry_present_sbox`, `test_cry_simon32_round`

- `CRY_046` -- `si32_cry_hmac_ipad_f` SHALL return key_word XOR 0x36363636.
  - `test_cry_feistel_balanced`, `test_cry_sha256_sigma`

- `CRY_047` -- `si32_cry_poly1305_clamp_f` SHALL return r AND 0x0FFFFFFF.
  - `test_cry_feistel_balanced`, `test_cry_hmac_pads`

- `CRY_048` -- `si32_cry_hkdf_mix_f` SHALL return prk XOR info XOR counter.
  - `test_cry_dh_small_subgroup_check_basic`, `test_cry_dh_small_subgroup_check_null`

- `CRY_050` -- `si32_cry_des_pbox_f` SHALL permute bits according to the standard DES P-box substitution table.
  - `test_cry_hmac_pads`, `test_cry_poly1305_clamp`

- `CRY_053` -- `si32_cry_sha256_ch_f` SHALL compute (e AND f) XOR ((NOT e) AND g).
  - `test_cry_gift_sbox_basic`, `test_cry_sha1_basic`

- `CRY_057` -- `si32_cry_constant_time_memzero_f` SHALL set all bytes in arr[0..len-1] to 0x00.
  - `test_cry_aes_inv_mixcolumns_word_basic`, `test_cry_aes_inv_mixcolumns_word_null`
  - `test_cry_blake2s_g_null_oa`, `test_cry_blake2s_g_null_od`
  - `test_cry_constant_time_memzero_null`, `test_crypto_barrett_neg_r`, `test_crypto_dh_mod_zero`

- `CRY_058` -- `si32_cry_trivium_step_f` SHALL return s1 XOR s2 XOR s3 per the Trivium LFSR specification.
  - `test_cry_chacha20_quarter_round`, `test_cry_rsa_modexp_private_exp_count_zero`
  - `test_cry_rsa_modexp_public_even_exponent`, `test_cry_siphash_round`

- `CRY_059` -- `si32_cry_sha1_f_f` SHALL select the Ch, Parity, or Maj Boolean function based on the round index per the SHA-1 specification.
  - `test_cry_dh_subgroup_check`, `test_cry_gift_sbox_basic`, `test_cry_gift_sbox_null`
  - `test_cry_lfsr_odd_state`

- `CRY_060` -- `si32_cry_sha256_sigma0_f` SHALL compute ROTR(x,7) XOR ROTR(x,18) XOR SHR(x,3).
  - `test_cry_present_sbox`, `test_cry_simon32_round`

- `CRY_061` -- `si32_cry_sha256_Sigma1_f` SHALL compute ROTR(x,6) XOR ROTR(x,11) XOR ROTR(x,25).
  - `test_cry_present_sbox`, `test_cry_simon32_round`

- `CRY_062` -- `si32_cry_keccak_theta_d_f` SHALL compute c_xm1 XOR ROL(c_xp1, 1) per the Keccak specification.
  - `test_cry_sha256_schedule_step_basic`, `test_cry_sha256_schedule_step_null`

- `CRY_063` -- `si32_cry_hmac_opad_f` SHALL return key_word XOR 0x5C5C5C5C.
  - `test_cry_feistel_balanced`, `test_cry_sha256_sigma`

- `CRY_064` -- `si32_cry_sha256_maj_f` SHALL compute (a AND b) XOR (a AND c) XOR (b AND c).
  - `test_cry_sha1_basic`, `test_cry_sha256_ch_basic`

### si32_decimal

**Test file:** `test_si32_decimal.c` -- **180 tests**

#### Requirement Coverage -- si32_decimal

- `DEC_001` -- Correct computation for valid inputs
  - `test_dec_abs_add_compare_div_mixed`, `test_dec_abs_negative`, `test_dec_abs_positive`
  - `test_dec_add_align_diff_gt_9_left`, `test_dec_add_align_diff_gt_9_right`
  - `test_dec_add_compare_div_make_mixed`, `test_dec_add_compare_div_mul_mixed`
  - `test_dec_add_div_make_mul_coverage`, `test_dec_add_huge_scale_diff`, `test_dec_add_same_scale`
  - `test_dec_add_scale_mismatch`, `test_dec_add_sub`, `test_dec_align_coverage`
  - `test_dec_align_scale_diff_large`, `test_dec_compare`, `test_dec_compare_different_scale`
  - `test_dec_compare_div_from_str_mul_mixed`, `test_dec_compare_equal`, `test_dec_div`
  - `test_dec_div_basic`, `test_dec_div_coverage`, `test_dec_div_errors`
  - `test_dec_div_large_scale_diff`, `test_dec_div_mul_mul_pow10_normalize_mixed`
  - `test_dec_div_negative_target_scale`, `test_dec_div_normal`, `test_dec_div_scale_diff_large`
  - `test_dec_div_scale_up`, `test_dec_financial`, `test_dec_from_str_basic`
  - `test_dec_from_str_decimal`, `test_dec_from_str_empty`, `test_dec_from_str_errors`
  - `test_dec_from_str_leading_zeros`, `test_dec_from_str_long_decimal`
  - `test_dec_from_str_many_decimals`, `test_dec_from_str_negative`
  - `test_dec_from_str_with_decimal`, `test_dec_interest_simple_basic`
  - `test_dec_make_negative_scale`, `test_dec_make_normalize`, `test_dec_make_scale_negative`
  - `test_dec_marker_branch_matrix`, `test_dec_mul`, `test_dec_mul_pow10_basic`
  - `test_dec_mul_pow10_edges`, `test_dec_normalize_coverage`, `test_dec_rescale`
  - `test_dec_rescale_coverage`, `test_dec_rescale_diff_gt_9`, `test_dec_rescale_down`
  - `test_dec_rescale_up`, `test_dec_round_bankers_above_half`, `test_dec_round_bankers_away`
  - `test_dec_round_bankers_basic`, `test_dec_round_bankers_even`
  - `test_dec_round_bankers_exact_half_even`, `test_dec_round_bankers_exact_half_odd`
  - `test_dec_round_bankers_gt_half`, `test_dec_round_bankers_half_even`
  - `test_dec_round_bankers_half_odd`, `test_dec_round_bankers_negative_tie_path`
  - `test_dec_round_bankers_odd`, `test_dec_round_bankers_tie`, `test_dec_round_bankers_tie_even`
  - `test_dec_round_bankers_tie_odd`, `test_dec_round_ceil_basic`, `test_dec_round_ceil_negative`
  - `test_dec_round_ceil_pos`, `test_dec_round_ceil_pos_remainder`
  - `test_dec_round_ceil_pos_with_rem`, `test_dec_round_ceil_positive`
  - `test_dec_round_ceil_positive_exact`, `test_dec_round_ceil_positive_rem`
  - `test_dec_round_floor_basic`, `test_dec_round_floor_exact`, `test_dec_round_floor_negative`
  - `test_dec_round_floor_negative_rem`, `test_dec_round_half_away`
  - `test_dec_round_half_away_above_half`, `test_dec_round_half_away_basic`
  - `test_dec_round_half_away_exact_half`, `test_dec_round_half_away_pos`
  - `test_dec_round_half_away_tie`, `test_dec_round_half_away_up`, `test_dec_round_half_up`
  - `test_dec_round_half_up_above`, `test_dec_round_half_up_above_half`
  - `test_dec_round_half_up_basic`, `test_dec_round_half_up_below_half`, `test_dec_round_half_up_eq`
  - `test_dec_round_half_up_exact`, `test_dec_round_half_up_exact_half`, `test_dec_round_half_up_gt`
  - `test_dec_round_half_up_negative`, `test_dec_round_half_up_pos`
  - `test_dec_round_half_up_positive`, `test_dec_round_half_up_tie`
  - `test_dec_round_negative_half_paths`, `test_dec_specific_paths`, `test_dec_sub_scale_mismatch`
  - `test_dec_tax_bps_basic`, `test_dec_tax_bps_large`, `test_dec_tax_bps_negative_bps`
  - `test_dec_tax_bps_small`, `test_dec_to_str_basic`, `test_dec_to_str_errors`
  - `test_dec_to_str_negative`, `test_dec_to_str_small`, `test_dec_to_str_small_buffer`
  - `test_dec_to_str_tiny_buf`

- `DEC_002` -- NULL pointer rejection
  - `test_dec_add_null_result`, `test_dec_from_str_null`, `test_dec_from_str_null_result`
  - `test_dec_from_str_null_text`, `test_dec_interest_null`, `test_dec_mul_null_result`
  - `test_dec_null_checks`, `test_dec_round_half_up_null`, `test_dec_round_null_checks`
  - `test_dec_sub_null_result`, `test_dec_tax_bps_null`, `test_dec_to_str_null`
  - `test_dec_to_str_null_buf`, `test_dec_to_str_null_buffer`, `test_dec_to_str_null_written`

- `DEC_003` -- Overflow/error detection
  - `test_dec_abs_min_overflow`, `test_dec_abs_neg`, `test_dec_add_huge_scale_diff_neg`
  - `test_dec_add_neg_left_overflow`, `test_dec_add_neg_right_overflow`
  - `test_dec_add_negative_overflow`, `test_dec_add_overflow`, `test_dec_align_left_overflow`
  - `test_dec_align_right_overflow`, `test_dec_compare_div_from_str_interest_simple_overflow`
  - `test_dec_div_by_zero`, `test_dec_div_neg_overflow`, `test_dec_div_neg_result_overflow`
  - `test_dec_div_overflow`, `test_dec_div_zero`, `test_dec_error_paths`
  - `test_dec_from_str_overflow`, `test_dec_interest_overflow`
  - `test_dec_interest_simple_neg_overflow`, `test_dec_interest_simple_overflow`
  - `test_dec_make_domain`, `test_dec_mul_neg_overflow`, `test_dec_mul_negative_overflow`
  - `test_dec_mul_overflow`, `test_dec_mul_pow10_overflow`, `test_dec_mul_pow10_zero`
  - `test_dec_mul_pow10_zero_power`, `test_dec_mul_scale_overflow`, `test_dec_neg_min_overflow`
  - `test_dec_neg_overflow`, `test_dec_overflow`, `test_dec_overflow_paths`
  - `test_dec_rescale_neg_overflow`, `test_dec_rescale_overflow`
  - `test_dec_round_bankers_neg_gt_half`, `test_dec_round_bankers_neg_half_odd`
  - `test_dec_round_ceil_neg`, `test_dec_round_ceil_negative_scale_error`
  - `test_dec_round_floor_neg`, `test_dec_round_half_away_neg`, `test_dec_round_half_up_neg_gt_half`
  - `test_dec_sub_negative_overflow`, `test_dec_sub_overflow`, `test_dec_tax_bps_overflow`
  - `test_dec_tax_bps_overflow_neg`

- `DEC_004` -- Boundary value correctness
  - `test_dec_abs_min`, `test_dec_abs_min_val`, `test_dec_compare_edge_equal_after_alignment`
  - `test_dec_from_str_edge`, `test_dec_from_str_edge_plus_sign_exact`
  - `test_dec_interest_simple_edge_exact_result`
  - `test_dec_mul_pow10_edge_negative_exponent_increase_scale`
  - `test_dec_round_half_up_edge_negative_tie_toward_pos_inf`, `test_dec_to_str_edge`

#### Function-Level Requirement Coverage -- si32_decimal

- `DEC_005` -- `si32_dec_sub_f` SHALL compute the decimal difference, aligning scales and detecting mantissa overflow.
  - `test_dec_add_negative_overflow`, `test_dec_add_null_result`, `test_dec_add_overflow`
  - `test_dec_add_scale_mismatch`, `test_dec_financial`, `test_dec_from_str_many_decimals`
  - `test_dec_make_negative_scale`, `test_dec_make_normalize`, `test_dec_make_scale_negative`
  - `test_dec_rescale_overflow`

- `DEC_006` -- `si32_dec_mul_f` SHALL compute the decimal product with result scale equal to the sum of operand scales, detecting overflow.
  - `test_dec_add_align_diff_gt_9_right`, `test_dec_add_negative_overflow`
  - `test_dec_add_null_result`, `test_dec_add_sub`, `test_dec_align_left_overflow`
  - `test_dec_financial`, `test_dec_make_normalize`, `test_dec_mul_overflow`
  - `test_dec_rescale_diff_gt_9`, `test_dec_rescale_neg_overflow`, `test_dec_sub_negative_overflow`
  - `test_dec_sub_null_result`

- `DEC_007` -- `si32_dec_div_f` SHALL compute the truncated decimal quotient at the requested scale, returning `SI32_ERROR_DIVIDE_BY_ZERO` for zero divisors and `SI32_ERROR_DOMAIN` for negative target_scale.
  - `test_dec_abs_min_val`, `test_dec_add_huge_scale_diff`, `test_dec_add_huge_scale_diff_neg`
  - `test_dec_add_neg_left_overflow`, `test_dec_add_sub`, `test_dec_compare_different_scale`
  - `test_dec_compare_equal`, `test_dec_div_neg_overflow`, `test_dec_div_zero`, `test_dec_financial`
  - `test_dec_make_domain`, `test_dec_mul`, `test_dec_mul_negative_overflow`
  - `test_dec_mul_overflow`, `test_dec_mul_pow10_zero`, `test_dec_mul_scale_overflow`
  - `test_dec_overflow`, `test_dec_rescale_diff_gt_9`, `test_dec_rescale_overflow`
  - `test_dec_round_bankers_even`, `test_dec_round_bankers_tie`, `test_dec_round_half_up`
  - `test_dec_sub_overflow`, `test_dec_sub_scale_mismatch`, `test_dec_tax_bps_small`
  - `test_dec_to_str_edge`, `test_dec_to_str_small`, `test_dec_to_str_tiny_buf`

- `DEC_008` -- `si32_dec_round_bankers_f` SHALL round to the nearest even digit (banker's rounding) and return `SI32_ERROR_DOMAIN` for invalid scale arguments.
  - `test_dec_align_right_overflow`, `test_dec_div_large_scale_diff`, `test_dec_from_str_errors`
  - `test_dec_mul_neg_overflow`, `test_dec_mul_pow10_basic`, `test_dec_rescale_neg_overflow`
  - `test_dec_round_bankers_away`, `test_dec_round_bankers_exact_half_odd`
  - `test_dec_round_bankers_gt_half`, `test_dec_round_bankers_neg_gt_half`
  - `test_dec_round_bankers_tie_even`, `test_dec_round_ceil_pos`, `test_dec_round_half_away`
  - `test_dec_round_half_away_above_half`, `test_dec_round_half_away_exact_half`
  - `test_dec_round_half_away_neg`, `test_dec_round_half_away_up`, `test_dec_round_half_up`
  - `test_dec_round_half_up_eq`, `test_dec_round_half_up_exact`, `test_dec_round_half_up_exact_half`
  - `test_dec_round_half_up_neg_gt_half`, `test_dec_round_half_up_null`
  - `test_dec_round_negative_half_paths`, `test_dec_to_str_basic`, `test_dec_to_str_errors`
  - `test_dec_to_str_null_buffer`, `test_dec_to_str_small`, `test_dec_to_str_small_buffer`

- `DEC_009` -- `si32_dec_from_str_f` SHALL parse valid null-terminated decimal strings and return `SI32_ERROR_INVALID_FORMAT` for malformed input.
  - `test_dec_abs_neg`, `test_dec_compare_different_scale`, `test_dec_div_errors`
  - `test_dec_div_normal`, `test_dec_div_overflow`, `test_dec_div_zero`, `test_dec_from_str_empty`
  - `test_dec_from_str_null`, `test_dec_from_str_null_text`, `test_dec_interest_simple_basic`
  - `test_dec_overflow`, `test_dec_rescale`, `test_dec_round_bankers_neg_gt_half`
  - `test_dec_round_bankers_neg_half_odd`, `test_dec_round_bankers_odd`
  - `test_dec_round_bankers_tie_even`, `test_dec_round_bankers_tie_odd`
  - `test_dec_round_ceil_pos_with_rem`, `test_dec_round_half_away`, `test_dec_round_half_away_pos`
  - `test_dec_round_half_away_tie`, `test_dec_round_half_up_negative`, `test_dec_round_half_up_pos`
  - `test_dec_round_half_up_positive`, `test_dec_round_half_up_tie`, `test_dec_tax_bps_basic`
  - `test_dec_to_str_small`

- `DEC_010` -- `si32_dec_to_str_f` SHALL format a decimal value into a caller-supplied buffer and return `SI32_ERROR_OVERFLOW` if the buffer is too small.
  - `test_dec_compare_different_scale`, `test_dec_div_errors`, `test_dec_from_str_basic`
  - `test_dec_from_str_decimal`, `test_dec_from_str_edge`, `test_dec_from_str_empty`
  - `test_dec_from_str_errors`, `test_dec_from_str_leading_zeros`, `test_dec_from_str_negative`
  - `test_dec_from_str_null_result`, `test_dec_from_str_null_text`, `test_dec_from_str_overflow`
  - `test_dec_from_str_with_decimal`, `test_dec_rescale`, `test_dec_round_bankers_away`
  - `test_dec_round_bankers_half_odd`, `test_dec_round_bankers_tie_odd`
  - `test_dec_round_half_away_pos`, `test_dec_round_half_up_negative`, `test_dec_tax_bps_basic`
  - `test_dec_to_str_null_buffer`

- `DEC_011` -- `si32_dec_round_floor_f` SHALL round toward negative infinity and return `SI32_ERROR_DOMAIN` for invalid scale arguments.
  - `test_dec_div_negative_target_scale`, `test_dec_from_str_errors`
  - `test_dec_mul_pow10_zero_power`, `test_dec_mul_scale_overflow`, `test_dec_round_bankers_basic`
  - `test_dec_round_bankers_half_even`, `test_dec_round_ceil_basic`
  - `test_dec_round_floor_negative_rem`, `test_dec_tax_bps_overflow_neg`, `test_dec_to_str_errors`
  - `test_dec_to_str_small_buffer`

- `DEC_012` -- `si32_dec_round_ceil_f` SHALL round toward positive infinity and return `SI32_ERROR_DOMAIN` for invalid scale arguments.
  - `test_dec_abs_min`, `test_dec_abs_positive`, `test_dec_div_neg_overflow`
  - `test_dec_div_neg_result_overflow`, `test_dec_from_str_errors`, `test_dec_interest_overflow`
  - `test_dec_interest_simple_neg_overflow`, `test_dec_mul_pow10_basic`
  - `test_dec_round_bankers_basic`, `test_dec_round_bankers_half_even`
  - `test_dec_round_ceil_pos_remainder`, `test_dec_round_floor_exact`, `test_dec_round_floor_neg`
  - `test_dec_round_floor_negative`, `test_dec_round_floor_negative_rem`
  - `test_dec_round_half_up_edge_negative_tie_toward_pos_inf`, `test_dec_tax_bps_large`
  - `test_dec_tax_bps_overflow_neg`, `test_dec_to_str_errors`, `test_dec_to_str_null_written`

- `DEC_013` -- `si32_dec_round_half_up_f` SHALL round half-values toward positive infinity and return `SI32_ERROR_DOMAIN` for invalid scale arguments.
  - `test_dec_abs_min`, `test_dec_abs_positive`, `test_dec_add_huge_scale_diff_neg`
  - `test_dec_compare_equal`, `test_dec_div_normal`, `test_dec_div_scale_diff_large`
  - `test_dec_div_scale_up`, `test_dec_interest_simple_edge_exact_result`
  - `test_dec_mul_pow10_edge_negative_exponent_increase_scale`, `test_dec_rescale_down`
  - `test_dec_rescale_up`, `test_dec_round_bankers_tie`, `test_dec_round_ceil_neg`
  - `test_dec_round_ceil_negative_scale_error`, `test_dec_round_ceil_pos`
  - `test_dec_round_ceil_pos_remainder`, `test_dec_round_ceil_positive`
  - `test_dec_round_ceil_positive_exact`, `test_dec_round_ceil_positive_rem`
  - `test_dec_round_floor_basic`, `test_dec_round_floor_exact`, `test_dec_round_floor_neg`
  - `test_dec_round_half_away_basic`, `test_dec_round_half_up_above`
  - `test_dec_round_half_up_above_half`, `test_dec_round_half_up_gt`, `test_dec_round_half_up_null`
  - `test_dec_round_half_up_positive`, `test_dec_to_str_errors`, `test_dec_to_str_small`

- `DEC_014` -- `si32_dec_round_half_away_f` SHALL round half-values away from zero and return `SI32_ERROR_DOMAIN` for invalid scale arguments.
  - `test_dec_div_scale_diff_large`, `test_dec_interest_simple_neg_overflow`
  - `test_dec_round_ceil_basic`, `test_dec_round_ceil_neg`
  - `test_dec_round_ceil_negative_scale_error`, `test_dec_round_ceil_pos_with_rem`
  - `test_dec_round_floor_basic`, `test_dec_round_half_away_exact_half`
  - `test_dec_round_half_up_above`, `test_dec_round_half_up_above_half`
  - `test_dec_round_half_up_below_half`, `test_dec_round_half_up_eq`
  - `test_dec_round_half_up_exact_half`, `test_dec_round_half_up_gt`
  - `test_dec_round_half_up_neg_gt_half`, `test_dec_round_half_up_tie`, `test_dec_to_str_errors`
  - `test_dec_to_str_small`

- `DEC_015` -- `si32_dec_mul_pow10_f` SHALL scale a decimal by the requested power of ten, detecting mantissa overflow.
  - `test_dec_add_neg_left_overflow`, `test_dec_add_neg_right_overflow`
  - `test_dec_compare_different_scale`, `test_dec_compare_edge_equal_after_alignment`
  - `test_dec_from_str_basic`, `test_dec_from_str_edge`, `test_dec_from_str_edge_plus_sign_exact`
  - `test_dec_from_str_long_decimal`, `test_dec_round_bankers_above_half`
  - `test_dec_round_bankers_odd`, `test_dec_round_half_away_above_half`
  - `test_dec_round_null_checks`, `test_dec_to_str_basic`, `test_dec_to_str_edge`
  - `test_dec_to_str_errors`, `test_dec_to_str_small`

- `DEC_016` -- `si32_dec_tax_bps_f` SHALL compute the tax amount from a basis-point rate, detecting overflow.
  - `test_dec_abs_negative`, `test_dec_align_right_overflow`, `test_dec_from_str_edge`
  - `test_dec_from_str_long_decimal`, `test_dec_from_str_overflow`, `test_dec_interest_null`
  - `test_dec_interest_simple_basic`, `test_dec_mul_pow10_edges`, `test_dec_mul_pow10_overflow`
  - `test_dec_mul_pow10_zero_power`, `test_dec_neg_overflow`, `test_dec_round_bankers_above_half`
  - `test_dec_round_bankers_even`, `test_dec_round_half_up_basic`, `test_dec_to_str_edge`
  - `test_dec_to_str_null_buf`, `test_dec_to_str_small`

- `DEC_017` -- `si32_dec_interest_simple_f` SHALL compute simple interest from a principal and basis-point rate, detecting overflow.
  - `test_dec_compare_edge_equal_after_alignment`, `test_dec_from_str_edge`
  - `test_dec_mul_pow10_edge_negative_exponent_increase_scale`, `test_dec_mul_pow10_edges`
  - `test_dec_mul_pow10_overflow`, `test_dec_round_bankers_half_odd`
  - `test_dec_round_half_away_basic`, `test_dec_round_half_up_basic`, `test_dec_round_null_checks`
  - `test_dec_tax_bps_large`, `test_dec_tax_bps_overflow`, `test_dec_to_str_edge`
  - `test_dec_to_str_null`, `test_dec_to_str_null_buf`

- `DEC_018` -- `si32_dec_compare_f` SHALL return SI32_LESS, SI32_EQUAL, or SI32_GREATER after aligning operand scales, detecting scale-alignment overflow.
  - `test_dec_add_scale_mismatch`, `test_dec_div`, `test_dec_from_str_decimal`
  - `test_dec_from_str_edge_plus_sign_exact`, `test_dec_mul`, `test_dec_round_half_up_pos`
  - `test_dec_sub_scale_mismatch`

- `DEC_019` -- `si32_dec_abs_f` SHALL return the absolute value, returning `SI32_ERROR_OVERFLOW` for INT32_MIN mantissa.
  - `test_dec_compare`, `test_dec_div`, `test_dec_div_by_zero`, `test_dec_from_str_null_result`
  - `test_dec_from_str_with_decimal`, `test_dec_interest_overflow`, `test_dec_mul_negative_overflow`
  - `test_dec_round_ceil_negative`, `test_dec_round_floor_negative`, `test_dec_tax_bps_overflow`
  - `test_dec_to_str_null_written`, `test_dec_to_str_tiny_buf`

- `DEC_020` -- `si32_dec_neg_f` SHALL return the negated value, returning `SI32_ERROR_OVERFLOW` for INT32_MIN mantissa.
  - `test_dec_abs_min_overflow`, `test_dec_abs_negative`, `test_dec_compare`, `test_dec_div`
  - `test_dec_div_by_zero`, `test_dec_round_ceil_negative`

### si32_diag

**Test file:** `test_si32_diag.c` -- **48 tests**

#### Requirement Coverage -- si32_diag

- `DIAG_001` -- Correct computation for valid inputs
  - `test_diag_aging_increment`, `test_diag_debounce_decrement`, `test_diag_debounce_decrement_bv2`
  - `test_diag_debounce_increment`, `test_diag_dtc_aging_heals`, `test_diag_dtc_aging_multi`
  - `test_diag_dtc_aging_resets`, `test_diag_dtc_aging_step_basic`
  - `test_diag_dtc_aging_step_dtc_lifecycle_step_et_al_mixed`, `test_diag_dtc_lifecycle`
  - `test_diag_dtc_lifecycle_clear`, `test_diag_dtc_lifecycle_confirmed`
  - `test_diag_dtc_pack_all_true`, `test_diag_dtc_pack_only_confirmed`, `test_diag_dtc_status`
  - `test_diag_event_debounce`, `test_diag_event_debounce_off`, `test_diag_event_debounce_on`
  - `test_diag_event_debounce_trip`, `test_diag_freeze_frame_priority`
  - `test_diag_freeze_frame_priority_confirmed_branch`
  - `test_diag_freeze_frame_priority_test_failed_branch`, `test_diag_health_score`, `test_diag_nrc`
  - `test_diag_nrc_all_cases`, `test_diag_obd_pid_scale_q16_basic`, `test_diag_readiness`
  - `test_diag_readiness_oor`, `test_diag_snapshot_hash`

- `DIAG_002` -- NULL pointer rejection
  - `test_diag_dtc_aging_null`, `test_diag_dtc_pack_null`, `test_diag_dtc_unpack_null`
  - `test_diag_dtc_unpack_null_confirmed`, `test_diag_dtc_unpack_null_pending`
  - `test_diag_null_errors`, `test_diag_obd_pid_scale_q16_null`, `test_diag_unpack_null_warning`

- `DIAG_003` -- Overflow/error detection
  - `test_diag_debounce_no_decrement_at_zero`

- `DIAG_004` -- Boundary value correctness
  - `test_diag_aging_step_max`, `test_diag_debounce_max_counter`
  - `test_diag_dtc_aging_step_edge_threshold_one`
  - `test_diag_dtc_lifecycle_edge_clear_failed_bit_only`
  - `test_diag_freeze_frame_priority_edge_tie_and_order`, `test_diag_health_clamp_lo`
  - `test_diag_health_score_step_edge_clamp_hi`, `test_diag_obd_pid_scale_q16_edge_exact_q16_math`
  - `test_diag_readiness_set_edge_monitor31_bit`, `test_diag_snapshot_hash_step_edge_exact_mix`

#### Function-Level Requirement Coverage -- si32_diag

- `DIAG_005` -- `si32_diag_readiness_all_f` SHALL return SI32_TRUE only when all bits set in required_mask are also set in the readiness bitmask.
  - `test_diag_dtc_lifecycle`, `test_diag_dtc_status`

- `DIAG_006` -- `si32_diag_health_score_step_f` SHALL update the health score with increment/decrement clamped to [lo, hi].
  - `test_diag_dtc_lifecycle`, `test_diag_dtc_lifecycle_confirmed`
  - `test_diag_dtc_lifecycle_edge_clear_failed_bit_only`, `test_diag_nrc_all_cases`
  - `test_diag_readiness`, `test_diag_readiness_oor`, `test_diag_readiness_set_edge_monitor31_bit`

- `DIAG_007` -- `si32_diag_event_debounce_step_f` SHALL update the debounce counter and output state based on the configured threshold.
  - `test_diag_debounce_decrement_bv2`, `test_diag_debounce_increment`, `test_diag_dtc_aging_heals`
  - `test_diag_dtc_aging_resets`, `test_diag_dtc_pack_null`, `test_diag_dtc_unpack_null`
  - `test_diag_dtc_unpack_null_confirmed`, `test_diag_dtc_unpack_null_pending`
  - `test_diag_event_debounce_on`, `test_diag_event_debounce_trip`, `test_diag_health_clamp_lo`
  - `test_diag_health_score`, `test_diag_nrc_all_cases`, `test_diag_readiness`
  - `test_diag_readiness_oor`

- `DIAG_008` -- `si32_diag_dtc_aging_step_f` SHALL increment or reset the aging counter and signal healing when the threshold is reached.
  - `test_diag_debounce_decrement`, `test_diag_debounce_decrement_bv2`
  - `test_diag_debounce_max_counter`, `test_diag_debounce_no_decrement_at_zero`
  - `test_diag_dtc_aging_heals`, `test_diag_dtc_aging_null`, `test_diag_dtc_aging_resets`
  - `test_diag_dtc_aging_step_basic`, `test_diag_event_debounce_off`
  - `test_diag_event_debounce_trip`, `test_diag_nrc_all_cases`, `test_diag_obd_pid_scale_q16_basic`
  - `test_diag_obd_pid_scale_q16_edge_exact_q16_math`, `test_diag_obd_pid_scale_q16_null`
  - `test_diag_snapshot_hash_step_edge_exact_mix`

- `DIAG_009` -- `si32_diag_obd_pid_scale_q16_f` SHALL apply the linear Q16 gain and offset to a raw ADC count.
  - `test_diag_freeze_frame_priority_edge_tie_and_order`
  - `test_diag_health_score_step_edge_clamp_hi`, `test_diag_nrc`, `test_diag_nrc_all_cases`
  - `test_diag_obd_pid_scale_q16_null`, `test_diag_snapshot_hash`

- `DIAG_010` -- `si32_diag_snapshot_hash_step_f` SHALL mix a field value into the running hash accumulator deterministically.
  - `test_diag_freeze_frame_priority`, `test_diag_freeze_frame_priority_edge_tie_and_order`
  - `test_diag_nrc`, `test_diag_obd_pid_scale_q16_edge_exact_q16_math`

- `DIAG_015` -- `si32_diag_freeze_frame_priority_f` SHALL select the DTC candidate with the higher-priority status, evaluated in the order: testFailed > pendingDTC > confirmedDTC; index 0 is returned on a tie.
  - `test_diag_event_debounce`, `test_diag_health_score`
  - `test_diag_health_score_step_edge_clamp_hi`, `test_diag_readiness_set_edge_monitor31_bit`

- `DIAG_016` -- `si32_diag_nrc_f` SHALL map libsi32 error codes to ISO 14229-1 NRC bytes.
  - `test_diag_debounce_decrement`, `test_diag_event_debounce`, `test_diag_freeze_frame_priority`
  - `test_diag_health_clamp_lo`

### si32_dimunits

**Test file:** `test_si32_dimunits.c` -- **33 tests**

#### Requirement Coverage -- si32_dimunits

- `DU_001` -- Correct computation for valid inputs
  - `test_dimunits_negative_unpack`, `test_dimunits_out_of_range`, `test_du_arinc429`
  - `test_du_arinc429_decode_bad_bits`, `test_du_arinc429_decode_bits_too_large`
  - `test_du_arinc429_decode_negative_fractional`, `test_du_arinc429_errors`, `test_du_bcd`
  - `test_du_bcd_errors`, `test_du_pack_errors`, `test_du_pack_out_of_range`, `test_du_pack_unpack`
  - `test_du_plausibility_out_of_range`, `test_du_plausible`, `test_du_si_prefix`
  - `test_du_si_prefix_errors`, `test_du_si_prefix_negative`

- `DU_002` -- NULL pointer rejection
  - `test_du_arinc429_encode_null`, `test_du_unpack_null`

- `DU_003` -- Overflow/error detection
  - `test_du_arinc429_bnr_zero_bits`, `test_du_arinc429_encode_edge_negative_overflow`
  - `test_du_bcd_decode_invalid`, `test_du_bcd_encode_edge_zero`, `test_du_pack_overflow`
  - `test_du_si_prefix_edge_positive_boundary_no_overflow`
  - `test_du_si_prefix_negative_overflow_path`, `test_du_si_prefix_overflow_min`

- `DU_004` -- Boundary value correctness
  - `test_du_arinc429_decode_edge_sign_extend_small_field`
  - `test_du_arinc429_encode_edge_field_mask_truncation`, `test_du_bcd_decode_edge_full_digits`
  - `test_du_pack_below_min_range`, `test_du_pack_unpack_edge_min_value_max_tag`
  - `test_du_plausibility_below_min`

#### Function-Level Requirement Coverage -- si32_dimunits

- `DU_005` -- `si32_du_plausible_f` SHALL return SI32_TRUE when value is within [plausible_min, plausible_max] and SI32_FALSE otherwise.
  - `test_du_arinc429_decode_bad_bits`, `test_du_arinc429_decode_bits_too_large`
  - `test_du_pack_unpack`, `test_du_plausibility_out_of_range`, `test_du_si_prefix`

- `DU_006` -- `si32_du_arinc429_bnr_encode_f` SHALL encode a physical integer value to a BNR field and return SI32_ERROR_OVERFLOW when the scaled value exceeds the field_bits-wide signed range.
  - `test_du_arinc429_encode_edge_field_mask_truncation`, `test_du_bcd`
  - `test_du_pack_unpack_edge_min_value_max_tag`, `test_du_plausible`
  - `test_du_si_prefix_edge_positive_boundary_no_overflow`, `test_du_si_prefix_errors`
  - `test_du_si_prefix_negative`, `test_du_si_prefix_negative_overflow_path`, `test_du_unpack_null`

- `DU_007` -- `si32_du_arinc429_bnr_decode_f` SHALL decode a BNR field integer back to a physical value.
  - `test_du_arinc429_bnr_zero_bits`, `test_du_arinc429_decode_bad_bits`
  - `test_du_arinc429_encode_edge_negative_overflow`, `test_du_arinc429_encode_null`, `test_du_bcd`
  - `test_du_bcd_decode_invalid`, `test_du_pack_overflow`, `test_du_plausible`
  - `test_du_si_prefix_edge_positive_boundary_no_overflow`, `test_du_si_prefix_errors`
  - `test_du_si_prefix_negative_overflow_path`, `test_du_unpack_null`

- `DU_008` -- `si32_du_bcd_encode_f` SHALL pack a non-negative integer into BCD and return SI32_ERROR_OUT_OF_RANGE for values outside [0, 99999999].
  - `test_du_arinc429_decode_edge_sign_extend_small_field`
  - `test_du_arinc429_encode_edge_negative_overflow`, `test_du_plausible`, `test_du_si_prefix`
  - `test_du_si_prefix_errors`

- `DU_009` -- `si32_du_bcd_decode_f` SHALL unpack a BCD word into an integer and return SI32_ERROR_INVALID_FORMAT for invalid BCD nibbles.
  - `test_du_arinc429_decode_edge_sign_extend_small_field`, `test_du_bcd_encode_edge_zero`
  - `test_du_pack_overflow`, `test_du_plausibility_below_min`, `test_du_plausible`
  - `test_du_si_prefix`, `test_du_si_prefix_errors`

### si32_division

**Test file:** `test_si32_division.c` -- **137 tests**

#### Requirement Coverage -- si32_division

- `DIV_001` -- Correct computation for valid inputs
  - `test_div_branch_coverage`, `test_div_ceil_div_basic`
  - `test_div_ceil_div_ceil_div_pow2_div_exact_div_trunc_away_mixed`
  - `test_div_ceil_div_pow2_round_up`, `test_div_ceil_nominal`, `test_div_ceil_pow2_nominal`
  - `test_div_ceil_pow2_shift30_rounding`
  - `test_div_div_trunc_away_divmod_euclid_round_div_round_div_pow2_mixed`
  - `test_div_div_trunc_away_divmod_euclid_round_div_truncate_to_multiple_mixed`
  - `test_div_divmod_euclid_negative_divisor_values`, `test_div_divmod_euclid_nominal`
  - `test_div_divmod_nominal`, `test_div_euclid_nominal`, `test_div_exact_nominal`
  - `test_div_exact_non_exact`, `test_div_exact_not_exact`, `test_div_exact_not_exact_bv2`
  - `test_div_floor_both_negative`, `test_div_floor_div_exact`, `test_div_floor_div_exact_negative`
  - `test_div_floor_nominal`, `test_div_mod_floor_diff_sign`, `test_div_mod_floor_exact`
  - `test_div_mod_floor_nominal`, `test_div_mod_floor_pos`, `test_div_mod_inv_valid`
  - `test_div_mod_inverse_larger`, `test_div_mod_inverse_larger_modulus`
  - `test_div_mod_inverse_m_one`, `test_div_mod_inverse_negative_normalize`
  - `test_div_mod_inverse_no_inverse`, `test_div_mod_inverse_no_inverse_bv2`
  - `test_div_mod_inverse_no_normalize_needed`, `test_div_mod_inverse_nominal`
  - `test_div_mod_inverse_non_coprime`, `test_div_mod_inverse_none`
  - `test_div_mod_inverse_normalize`, `test_div_mod_inverse_normalize_negative_coeff`
  - `test_div_mod_inverse_result_adjusted`, `test_div_mul_high_nominal`, `test_div_muldiv_large`
  - `test_div_muldiv_large_bv2`, `test_div_muldiv_nominal`, `test_div_multiple_modular`
  - `test_div_rem_euclid_negative_divisor_value`, `test_div_rem_euclid_nominal`
  - `test_div_round_div_basic`, `test_div_round_nominal`, `test_div_round_pow2_nominal`
  - `test_div_round_pow2_shift31_boundaries`, `test_div_round_tie_negative_away`
  - `test_div_round_up_multiple_nominal`, `test_div_special_ops`, `test_div_trunc_away_basic`
  - `test_div_trunc_away_nominal`, `test_div_truncate_multiple_negative_divisor`
  - `test_div_truncate_multiple_nominal`

- `DIV_002` -- NULL pointer rejection
  - `test_div_ceil_null`, `test_div_ceil_pow2_null`, `test_div_divmod_euclid_null`
  - `test_div_divmod_null`, `test_div_euclid_null`, `test_div_exact_null`, `test_div_floor_null`
  - `test_div_mod_floor_null`, `test_div_mod_inverse_null`, `test_div_mul_high_null`
  - `test_div_muldiv_null`, `test_div_null_checks`, `test_div_rem_euclid_null`
  - `test_div_round_null`, `test_div_round_pow2_null`, `test_div_round_up_multiple_null`
  - `test_div_trunc_away_null`, `test_div_truncate_multiple_null`

- `DIV_003` -- Overflow/error detection
  - `test_div_by_zero`, `test_div_ceil_by_zero`, `test_div_ceil_div_pow2_neg_a`
  - `test_div_ceil_div_pow2_neg_shift`, `test_div_ceil_overflow`, `test_div_ceil_pow2_domain`
  - `test_div_divmod_by_zero`, `test_div_divmod_euclid_by_zero`, `test_div_divmod_neg_dividend`
  - `test_div_divmod_neg_divisor`, `test_div_divmod_overflow`, `test_div_euclid_by_zero`
  - `test_div_exact_by_zero`, `test_div_floor_by_zero`, `test_div_floor_div_neg_pos`
  - `test_div_floor_overflow`, `test_div_mod_floor_by_zero`, `test_div_mod_floor_neg`
  - `test_div_mod_floor_neg_rem`, `test_div_mod_inv_domain`, `test_div_mod_inverse_domain_a_ge_m`
  - `test_div_mod_inverse_neg_correction`, `test_div_muldiv_by_zero`, `test_div_muldiv_overflow`
  - `test_div_muldiv_overflow_bv2`, `test_div_muldiv_overflow_neg`, `test_div_overflow_paths`
  - `test_div_rem_euclid_by_zero`, `test_div_rem_euclid_neg`, `test_div_rem_euclid_neg_b`
  - `test_div_rem_euclid_neg_divisor`, `test_div_round_by_zero`, `test_div_round_div_pow2_neg`
  - `test_div_round_div_pow2_neg_exact`, `test_div_round_div_pow2_negative_overflow`
  - `test_div_round_pow2_invalid_shift`, `test_div_round_up_multiple_domain`
  - `test_div_round_up_multiple_overflow_max`, `test_div_round_up_overflow`
  - `test_div_specific_overflow`, `test_div_trunc_away_by_zero`, `test_div_trunc_away_neg_neg`
  - `test_div_trunc_away_pos_neg`, `test_div_truncate_multiple_by_zero`
  - `test_div_truncate_multiple_overflow`

- `DIV_004` -- Boundary value correctness
  - `test_div_ceil_div_min_not_neg1`, `test_div_divmod_min_neg1`, `test_div_divmod_min_not_neg1`
  - `test_div_euclid_min_neg1`, `test_div_euclid_min_not_neg1`, `test_div_exact_min_not_neg1`
  - `test_div_floor_div_min_neg1`, `test_div_floor_div_min_not_neg1`, `test_div_mod_floor_min_neg1`
  - `test_div_mod_floor_min_non_neg1`, `test_div_mod_inverse_boundary_smallest_modulus`
  - `test_div_rem_euclid_min_neg1`, `test_div_rem_euclid_min_not_neg1`
  - `test_div_round_div_min_not_neg1`, `test_div_trunc_away_q_max`, `test_div_trunc_away_q_min`
  - `test_div_trunc_multiple_min_not_neg1`

#### Function-Level Requirement Coverage -- si32_division

- `DIV_005` -- `si32_div_rem_euclid_f` SHALL return the non-negative Euclidean remainder.
  - `test_div_euclid_by_zero`, `test_div_euclid_min_neg1`, `test_div_euclid_min_not_neg1`
  - `test_div_euclid_null`, `test_div_floor_div_neg_pos`, `test_div_mod_floor_pos`
  - `test_div_mod_inverse_boundary_smallest_modulus`, `test_div_mod_inverse_larger_modulus`
  - `test_div_mod_inverse_m_one`, `test_div_mod_inverse_neg_correction`
  - `test_div_mod_inverse_no_inverse_bv2`, `test_div_mod_inverse_normalize`
  - `test_div_rem_euclid_by_zero`, `test_div_rem_euclid_nominal`, `test_div_rem_euclid_null`
  - `test_div_round_div_min_not_neg1`

- `DIV_006` -- `si32_div_divmod_f` SHALL return both truncated quotient and remainder in one call.
  - `test_div_divmod_by_zero`, `test_div_divmod_neg_dividend`, `test_div_divmod_nominal`
  - `test_div_divmod_null`, `test_div_euclid_min_neg1`, `test_div_euclid_min_not_neg1`
  - `test_div_mod_inverse_boundary_smallest_modulus`, `test_div_mod_inverse_no_normalize_needed`
  - `test_div_mod_inverse_normalize`, `test_div_rem_euclid_by_zero`, `test_div_rem_euclid_min_neg1`
  - `test_div_rem_euclid_min_not_neg1`, `test_div_rem_euclid_neg_divisor`
  - `test_div_rem_euclid_negative_divisor_value`

- `DIV_007` -- `si32_div_muldiv_f` SHALL compute (a*b)/c via 64-bit intermediate without intermediate overflow.
  - `test_div_divmod_by_zero`, `test_div_divmod_min_neg1`, `test_div_divmod_overflow`
  - `test_div_floor_div_neg_pos`, `test_div_mod_inverse_boundary_smallest_modulus`
  - `test_div_mod_inverse_none`, `test_div_muldiv_by_zero`, `test_div_muldiv_large`
  - `test_div_muldiv_nominal`, `test_div_muldiv_null`, `test_div_overflow_paths`
  - `test_div_rem_euclid_min_neg1`, `test_div_rem_euclid_neg_b`, `test_div_round_up_overflow`

- `DIV_008` -- `si32_div_mod_floor_f` SHALL return the floor-mode remainder with the sign of the divisor.
  - `test_div_ceil_div_basic`, `test_div_divmod_min_neg1`, `test_div_divmod_min_not_neg1`
  - `test_div_mod_floor_by_zero`, `test_div_mod_floor_neg`, `test_div_mod_floor_nominal`
  - `test_div_mod_floor_null`, `test_div_mod_inverse_neg_correction`, `test_div_muldiv_by_zero`
  - `test_div_muldiv_overflow`, `test_div_muldiv_overflow_bv2`, `test_div_rem_euclid_min_not_neg1`
  - `test_div_rem_euclid_neg`, `test_div_trunc_away_basic`, `test_div_trunc_away_neg_neg`
  - `test_div_trunc_away_pos_neg`

- `DIV_009` -- `si32_div_divmod_euclid_f` SHALL return both Euclidean quotient and non-negative remainder in one call.
  - `test_div_by_zero`, `test_div_divmod_euclid_by_zero`, `test_div_divmod_euclid_nominal`
  - `test_div_divmod_euclid_null`, `test_div_mod_floor_by_zero`, `test_div_mod_floor_min_non_neg1`
  - `test_div_overflow_paths`

- `DIV_010` -- `si32_div_div_exact_f` SHALL return SI32_ERROR_INVALID_ARGUMENT when a is not exactly divisible by b.
  - `test_div_by_zero`, `test_div_divmod_euclid_by_zero`
  - `test_div_divmod_euclid_negative_divisor_values`, `test_div_divmod_min_not_neg1`
  - `test_div_exact_nominal`, `test_div_exact_not_exact`, `test_div_exact_null`
  - `test_div_mod_floor_exact`, `test_div_mod_floor_neg_rem`, `test_div_muldiv_large_bv2`
  - `test_div_muldiv_overflow_bv2`, `test_div_rem_euclid_neg_b`

- `DIV_011` -- `si32_div_round_div_pow2_f` SHALL return floor(a/2^shift + 0.5) and SI32_ERROR_INVALID_ARGUMENT for shift outside [0,31].
  - `test_div_by_zero`, `test_div_exact_by_zero`, `test_div_exact_min_not_neg1`
  - `test_div_exact_non_exact`, `test_div_exact_null`, `test_div_mod_floor_exact`
  - `test_div_muldiv_large_bv2`, `test_div_round_div_pow2_neg`, `test_div_round_pow2_invalid_shift`
  - `test_div_round_pow2_nominal`, `test_div_round_pow2_null`

- `DIV_012` -- `si32_div_div_trunc_away_f` SHALL return the quotient rounded away from zero.
  - `test_div_by_zero`, `test_div_ceil_div_basic`, `test_div_divmod_neg_dividend`
  - `test_div_divmod_neg_divisor`, `test_div_exact_min_not_neg1`, `test_div_round_div_basic`
  - `test_div_round_div_pow2_negative_overflow`, `test_div_round_pow2_invalid_shift`
  - `test_div_round_pow2_shift31_boundaries`, `test_div_trunc_away_neg_neg`
  - `test_div_trunc_away_nominal`, `test_div_trunc_away_null`, `test_div_trunc_away_q_max`

- `DIV_013` -- `si32_div_mul_high_f` SHALL return the high 32 bits of the 64-bit signed product.
  - `test_div_by_zero`, `test_div_mul_high_nominal`, `test_div_trunc_away_by_zero`
  - `test_div_trunc_away_null`

- `DIV_014` -- `si32_div_ceil_div_pow2_f` SHALL return ceil(a/2^n) and SI32_ERROR_DOMAIN for a<0 or shift outside [0,30].
  - `test_div_ceil_div_pow2_neg_shift`, `test_div_ceil_pow2_domain`, `test_div_ceil_pow2_nominal`
  - `test_div_ceil_pow2_null`, `test_div_mod_floor_min_neg1`, `test_div_mod_inverse_non_coprime`
  - `test_div_mul_high_nominal`, `test_div_mul_high_null`, `test_div_round_div_pow2_neg_exact`
  - `test_div_trunc_away_basic`

- `DIV_015` -- `si32_div_truncate_to_multiple_f` SHALL return the largest multiple of d with magnitude not exceeding abs(a).
  - `test_div_ceil_pow2_domain`, `test_div_ceil_pow2_shift30_rounding`, `test_div_trunc_away_q_max`
  - `test_div_trunc_away_q_min`, `test_div_truncate_multiple_by_zero`
  - `test_div_truncate_multiple_nominal`, `test_div_truncate_multiple_null`
  - `test_div_truncate_multiple_overflow`

- `DIV_016` -- `si32_div_round_up_to_multiple_f` SHALL return the smallest multiple of d >= a and SI32_ERROR_DOMAIN for a<0 or d<=0.
  - `test_div_exact_not_exact_bv2`, `test_div_mod_floor_neg_rem`
  - `test_div_round_up_multiple_domain`, `test_div_round_up_multiple_nominal`
  - `test_div_round_up_multiple_null`, `test_div_truncate_multiple_negative_divisor`
  - `test_div_truncate_multiple_overflow`

- `DIV_017` -- `si32_div_mod_inverse_f` SHALL return the modular inverse via extended Euclidean algorithm and SI32_ERROR_DOMAIN when gcd(a,m)!=1.
  - `test_div_ceil_div_pow2_neg_a`, `test_div_ceil_div_pow2_neg_shift`
  - `test_div_exact_not_exact_bv2`, `test_div_floor_div_min_neg1`, `test_div_mod_floor_diff_sign`
  - `test_div_mod_inv_domain`, `test_div_mod_inverse_domain_a_ge_m`, `test_div_mod_inverse_larger`
  - `test_div_mod_inverse_m_one`, `test_div_mod_inverse_negative_normalize`
  - `test_div_mod_inverse_no_inverse`, `test_div_mod_inverse_no_inverse_bv2`
  - `test_div_mod_inverse_no_normalize_needed`, `test_div_mod_inverse_nominal`
  - `test_div_mod_inverse_none`, `test_div_mod_inverse_normalize_negative_coeff`
  - `test_div_mod_inverse_null`, `test_div_mod_inverse_result_adjusted`
  - `test_div_muldiv_overflow_neg`, `test_div_rem_euclid_neg`, `test_div_round_div_pow2_neg`
  - `test_div_round_div_pow2_neg_exact`, `test_div_round_up_multiple_domain`
  - `test_div_round_up_multiple_overflow_max`, `test_div_round_up_overflow`
  - `test_div_trunc_away_q_min`, `test_div_trunc_multiple_min_not_neg1`

### si32_e2e

**Test file:** `test_si32_e2e.c` -- **39 tests**

#### Requirement Coverage -- si32_e2e

- `E2E_001` -- Correct computation for valid inputs
  - `test_e2e_check`, `test_e2e_check_one_fails`, `test_e2e_counter_delta_above`
  - `test_e2e_counter_delta_below`, `test_e2e_counter_delta_guard`, `test_e2e_counter_delta_not_ok`
  - `test_e2e_counter_delta_ok`, `test_e2e_counter_delta_ok_bv2`, `test_e2e_counter_next`
  - `test_e2e_crc8_autosar`, `test_e2e_crc8_init_step`, `test_e2e_p1_data_id_nibble`
  - `test_e2e_p1_data_id_nibble_even`, `test_e2e_p1_data_id_nibble_odd_exact`, `test_e2e_p2_crc16`
  - `test_e2e_p4_header`, `test_e2e_p4_header_pack_masks_fields`, `test_e2e_p5_header`
  - `test_e2e_p5_header_pack_masks_nibbles`, `test_e2e_state`, `test_e2e_state_step_check_fail`
  - `test_e2e_state_step_paths`

- `E2E_002` -- NULL pointer rejection
  - `test_e2e_null_checks`, `test_e2e_p4_unpack_null`, `test_e2e_p4_unpack_null_counter`
  - `test_e2e_p4_unpack_null_data_id`, `test_e2e_p5_unpack_null`, `test_e2e_p5_unpack_null_crc`

- `E2E_003` -- Overflow/error detection
  - `test_e2e_counter_delta_modulus_zero`, `test_e2e_counter_neg_mod`
  - `test_e2e_counter_next_modulus_one_wraps_zero`, `test_e2e_state_error_count_dec`
  - `test_e2e_state_error_saturation`, `test_e2e_state_invalid_sticky`
  - `test_e2e_state_step_check_ok_decrements_error_count`
  - `test_e2e_state_step_fail_reaches_invalid_threshold`, `test_e2e_state_transition_invalid`

- `E2E_004` -- Boundary value correctness
  - `test_e2e_max_delta_ok`, `test_e2e_max_delta_ok_negative`

#### Function-Level Requirement Coverage -- si32_e2e

- `E2E_005` -- `si32_e2e_p4_header_unpack_f` SHALL extract length, counter, and DataID fields from a packed Profile 4 header word.
  - `test_e2e_counter_delta_above`, `test_e2e_counter_delta_below`, `test_e2e_counter_delta_not_ok`
  - `test_e2e_counter_delta_ok_bv2`, `test_e2e_crc8_init_step`, `test_e2e_p4_unpack_null_counter`
  - `test_e2e_state`

- `E2E_006` -- `si32_e2e_p5_header_pack_f` SHALL pack a 4-bit counter and 4-bit CRC into a Profile 5 header byte.
  - `test_e2e_crc8_init_step`, `test_e2e_p1_data_id_nibble_odd_exact`, `test_e2e_p4_header`
  - `test_e2e_p4_header_pack_masks_fields`

- `E2E_007` -- `si32_e2e_p5_header_unpack_f` SHALL extract 4-bit counter and 4-bit CRC from a Profile 5 header byte.
  - `test_e2e_counter_delta_not_ok`, `test_e2e_crc8_init_step`, `test_e2e_p4_header`
  - `test_e2e_p4_unpack_null`, `test_e2e_p4_unpack_null_counter`, `test_e2e_p4_unpack_null_data_id`

- `E2E_008` -- `si32_e2e_state_step_f` SHALL advance the E2E supervisor state machine and update the error counter according to AUTOSAR PRS-E2EProtocol.
  - `test_e2e_counter_delta_guard`, `test_e2e_counter_delta_modulus_zero`, `test_e2e_max_delta_ok`
  - `test_e2e_max_delta_ok_negative`, `test_e2e_null_checks`, `test_e2e_p4_header_pack_masks_fields`
  - `test_e2e_p4_unpack_null`, `test_e2e_p5_header_pack_masks_nibbles`, `test_e2e_p5_unpack_null`
  - `test_e2e_state_invalid_sticky`, `test_e2e_state_step_check_fail`
  - `test_e2e_state_step_check_ok_decrements_error_count`, `test_e2e_state_transition_invalid`

- `E2E_009` -- `si32_e2e_check_f` SHALL return SI32_TRUE only when all three sub-checks (CRC, counter, length) are SI32_TRUE.
  - `test_e2e_counter_delta_ok`, `test_e2e_crc8_autosar`, `test_e2e_state_error_saturation`
  - `test_e2e_state_transition_invalid`

- `E2E_010` -- `si32_e2e_max_delta_ok_f` SHALL return SI32_TRUE when delta <= max_delta and SI32_FALSE when delta > max_delta.
  - `test_e2e_check`, `test_e2e_crc8_autosar`, `test_e2e_max_delta_ok`

- `E2E_011` -- `si32_e2e_state_reset_f` SHALL write SI32_E2E_STATE_INIT to the output parameter.
  - `test_e2e_max_delta_ok`, `test_e2e_max_delta_ok_negative`

- `E2E_013` -- `si32_e2e_crc8_autosar_step_f` SHALL advance the AUTOSAR CRC-8 (0x1D polynomial) accumulator by one byte.
  - `test_e2e_counter_delta_ok`, `test_e2e_counter_next`

- `E2E_016` -- `si32_e2e_crc8_init_f` SHALL compute the CRC-8 seed from the two DataID bytes.
  - `test_e2e_max_delta_ok_negative`, `test_e2e_state`

- `E2E_018` -- `si32_e2e_crc8_byte_step_f` SHALL advance the standard CRC-8/SAE-J1850 accumulator by one byte.
  - `test_e2e_max_delta_ok_negative`, `test_e2e_state`

- `E2E_019` -- `si32_e2e_p2_crc16_step_f` SHALL advance the CRC-16/CCITT-FALSE accumulator by one byte.
  - `test_e2e_p1_data_id_nibble`, `test_e2e_p5_header`

### si32_embedded

**Test file:** `test_si32_embedded.c` -- **94 tests**

#### Requirement Coverage -- si32_embedded

- `DSP_001` -- Correct computation for valid inputs
  - `test_dsp_abs_16x2_basic`, `test_dsp_abs_8x4_basic`, `test_dsp_add_16x2_basic`
  - `test_dsp_add_8x4_basic`, `test_dsp_avg_8x4_basic`, `test_dsp_binary_to_onehot_32`
  - `test_dsp_binary_to_onehot_basic`, `test_dsp_binary_to_thermometer_basic`
  - `test_dsp_clz_to_shift`, `test_dsp_crcs`, `test_dsp_dead_zone_basic`
  - `test_dsp_debounce_shift_basic`
  - `test_dsp_fixed_add_q16_fixed_div_q16_fixed_sub_q16_to_q31_coverage`
  - `test_dsp_fixed_add_q16_fixed_sub_q16_sat_add_16x2_sat_add_8x4_mixed`, `test_dsp_fixed_arith`
  - `test_dsp_fixed_ceil_negative_fraction_exact`, `test_dsp_fixed_ceil_no_frac`
  - `test_dsp_fixed_conversions`, `test_dsp_fixed_floor_negative_fraction_exact`
  - `test_dsp_fixed_from_frac`, `test_dsp_hadd_16x2_basic`, `test_dsp_hadd_8x4_basic`
  - `test_dsp_iir_debounce_priority`, `test_dsp_iir_step_q16_basic`, `test_dsp_is_onehot_basic`
  - `test_dsp_misc_coverage`, `test_dsp_moving_avg_step_basic`
  - `test_dsp_moving_avg_step_exact_update`, `test_dsp_mul_16x2_basic`
  - `test_dsp_onehot_to_binary_basic`, `test_dsp_pack_16x2`, `test_dsp_pack_8x4`
  - `test_dsp_priority_encode_basic`, `test_dsp_pwm_duty_basic`, `test_dsp_q8_operations`
  - `test_dsp_q_conversion`, `test_dsp_sad_8x4_basic`, `test_dsp_sat_16x2`
  - `test_dsp_sat_16x2_coverage`, `test_dsp_sat_add_8x4_basic`, `test_dsp_sat_sub_8x4_basic`
  - `test_dsp_sat_sub_8x4_underflow_lane`, `test_dsp_scale_q`, `test_dsp_scale_q_out_of_range`
  - `test_dsp_signal_conditioning`, `test_dsp_simd_16x2_ops`, `test_dsp_simd_8x4_ops`
  - `test_dsp_sub_16x2_basic`, `test_dsp_sub_8x4_basic`, `test_dsp_thermometer_to_binary_basic`
  - `test_dsp_timer_prescaler_basic`, `test_dsp_unpack_16_sign_ext`, `test_dspixed_div_q8_basic`
  - `test_dspixed_mul_q8_basic`, `test_dspixed_to_int_q8_basic`, `test_dspixedrom_int_q8_basic`
  - `test_emb_binary_to_onehot_pos_32`
  - `test_emb_fixed_add_q16_fixed_div_q8_fixed_mul_q8_iir_step_q16_mixed`
  - `test_emb_is_onehot_false`, `test_emb_is_onehot_true`

- `DSP_002` -- NULL pointer rejection
  - `test_dsp_binary_to_onehot_null`, `test_dsp_iir_step_q16_null`, `test_dsp_moving_avg_step_null`
  - `test_dsp_pwm_duty_null`, `test_dsp_timer_prescaler_null`, `test_dspixed_div_q8_null`
  - `test_dspixed_mul_q8_null`

- `DSP_003` -- Overflow/error detection
  - `test_dsp_abs_16x2_abs_8x4_binary_to_onehot_binary_to_thermometer_overflow`
  - `test_dsp_binary_to_onehot_neg`, `test_dsp_clz_zero`, `test_dsp_error_paths`
  - `test_dsp_fixed_add_q16_overflow`, `test_dsp_fixed_div_q16_overflow`
  - `test_dsp_fixed_from_frac_overflow`, `test_dsp_fixed_mul_q8_negative_overflow`
  - `test_dsp_from_q16_to_q31_overflow`, `test_dsp_rate_limit_zero_delta_returns_current`
  - `test_dsp_sat_16x2_overflow`, `test_dsp_sat_add_8x4_overflow_lane`
  - `test_dsp_timer_prescaler_error_and_exact_division`
  - `test_dsp_unpack_8_invalid_index_returns_zero_exact`, `test_emb_deadzone_neg`
  - `test_emb_deadzone_neg_in_band`, `test_emb_is_onehot_zero`, `test_embedded_iir_overflow`
  - `test_embedded_neg_overflow`, `test_embedded_scale_neg_overflow`

- `DSP_004` -- Boundary value correctness
  - `test_dsp_fixed_abs_q16_edge`, `test_dsp_max_8x4_basic`, `test_dsp_min_8x4_basic`
  - `test_dsp_pwm_duty_boundary_exact_values`, `test_dsp_rate_limit_basic`
  - `test_dsp_signed_saturate_16_basic`, `test_dsp_signed_saturate_8_basic`

#### Function-Level Requirement Coverage -- si32_embedded

- `DSP_005` -- `si32_dsp_from_q31_to_q16_f` SHALL convert a Q1.31 value to Q16 format.
  - `test_dsp_clz_to_shift`, `test_dsp_sat_16x2`, `test_dsp_sat_16x2_overflow`

- `DSP_006` -- `si32_dsp_fixed_add_q16_f` SHALL compute the Q16 sum of two values with overflow detection.
  - `test_dsp_clz_zero`, `test_dsp_fixed_conversions`, `test_dsp_from_q16_to_q31_overflow`
  - `test_dsp_iir_debounce_priority`, `test_dsp_sat_16x2_overflow`

- `DSP_007` -- `si32_dsp_fixed_sub_q16_f` SHALL compute the Q16 difference with overflow detection.
  - `test_dsp_fixed_conversions`, `test_dsp_sat_16x2_coverage`, `test_dsp_sat_16x2_overflow`
  - `test_dsp_signed_saturate_8_basic`

- `DSP_008` -- `si32_dsp_fixed_abs_q16_f` SHALL compute the absolute value in Q16 format with overflow detection.
  - `test_dsp_fixed_add_q16_overflow`, `test_dsp_fixed_conversions`
  - `test_dsp_from_q16_to_q31_overflow`

- `DSP_009` -- `si32_dsp_fixed_from_frac_q16_f` SHALL compute the Q16 representation of the fraction num/den.
  - `test_dsp_fixed_abs_q16_edge`, `test_dsp_fixed_arith`, `test_dsp_fixed_ceil_no_frac`
  - `test_dsp_fixed_conversions`

- `DSP_010` -- `si32_dsp_fixed_mul_q8_f` SHALL multiply two Q23.8 values with overflow detection.
  - `test_dsp_binary_to_onehot_32`, `test_dsp_binary_to_onehot_neg`, `test_dsp_clz_to_shift`
  - `test_dsp_fixed_ceil_no_frac`, `test_dsp_fixed_from_frac_overflow`
  - `test_dsp_iir_debounce_priority`, `test_dsp_q_conversion`, `test_dsp_sat_16x2_overflow`
  - `test_dspixed_mul_q8_null`

- `DSP_011` -- `si32_dsp_fixed_div_q8_f` SHALL divide two Q23.8 values with division-by-zero and overflow detection.
  - `test_dsp_sat_16x2_coverage`, `test_dsp_signed_saturate_8_basic`, `test_dspixed_div_q8_null`
  - `test_dspixed_mul_q8_basic`, `test_dspixed_mul_q8_null`

- `DSP_012` -- `si32_dsp_iir_step_q16_f` SHALL compute one step of a first-order IIR filter in Q16.
  - `test_dsp_dead_zone_basic`, `test_dsp_iir_step_q16_null`, `test_dsp_rate_limit_basic`
  - `test_dsp_signal_conditioning`, `test_dsp_simd_8x4_ops`, `test_embedded_neg_overflow`
  - `test_embedded_scale_neg_overflow`

- `DSP_013` -- `si32_dsp_binary_to_onehot_f` SHALL set exactly the bit at position pos (0..31).
  - `test_dsp_binary_to_onehot_neg`, `test_dsp_binary_to_onehot_null`
  - `test_dsp_binary_to_thermometer_basic`, `test_dsp_onehot_to_binary_basic`
  - `test_emb_binary_to_onehot_pos_32`, `test_emb_is_onehot_false`, `test_emb_is_onehot_zero`

- `DSP_014` -- `si32_dsp_is_onehot_f` SHALL return `SI32_TRUE` if and only if exactly one bit is set in mask.
  - `test_dsp_binary_to_onehot_basic`, `test_dsp_binary_to_onehot_null`, `test_emb_deadzone_neg`
  - `test_emb_deadzone_neg_in_band`, `test_emb_is_onehot_false`, `test_emb_is_onehot_true`

- `DSP_015` -- `si32_dsp_pwm_duty_f` SHALL compute the PWM compare value from period and duty cycle percentage.
  - `test_dsp_fixed_ceil_negative_fraction_exact`, `test_dsp_hadd_8x4_basic`
  - `test_dsp_pwm_duty_null`, `test_dsp_sad_8x4_basic`
  - `test_dsp_unpack_8_invalid_index_returns_zero_exact`

- `DSP_016` -- `si32_dsp_timer_prescaler_f` SHALL compute the timer prescaler from input clock and target frequency.
  - `test_dsp_pwm_duty_basic`, `test_dsp_pwm_duty_boundary_exact_values`, `test_dsp_pwm_duty_null`
  - `test_dsp_timer_prescaler_null`, `test_dsp_unpack_8_invalid_index_returns_zero_exact`

- `DSP_017` -- `si32_dsp_moving_avg_step_f` SHALL compute one step of a simple moving average over n samples.
  - `test_dsp_moving_avg_step_null`, `test_dsp_pwm_duty_boundary_exact_values`
  - `test_dsp_timer_prescaler_basic`, `test_dsp_timer_prescaler_error_and_exact_division`
  - `test_dsp_timer_prescaler_null`

- `DSP_019` -- `si32_dsp_fixed_from_int_q16_f` SHALL scale an integer value to Q16 fixed-point representation.
  - (none)

- `DSP_021` -- `si32_dsp_crc8_step_f` SHALL accumulate one byte into the running CRC-8 state.
  - `test_dsp_fixed_from_frac`, `test_dsp_scale_q`

- `DSP_022` -- `si32_dsp_pack_16x2_f` SHALL pack two 16-bit half-words into a single 32-bit word.
  - `test_dsp_crcs`, `test_dsp_pack_16x2`, `test_dsp_pack_8x4`, `test_dsp_scale_q`

- `DSP_023` -- `si32_dsp_unpack_16_lo_f` SHALL extract the lower 16-bit half-word from a packed 32-bit value.
  - `test_dsp_crcs`, `test_dsp_fixed_div_q16_overflow`, `test_dsp_pack_8x4`, `test_dsp_scale_q`
  - `test_dsp_scale_q_out_of_range`

- `DSP_025` -- `si32_dsp_sat_add_16x2_f` SHALL perform saturating addition on two packed 16x2 words lane-wise.
  - `test_dsp_iir_debounce_priority`, `test_dsp_pack_16x2`, `test_dsp_pack_8x4`
  - `test_dsp_signal_conditioning`, `test_dsp_signed_saturate_16_basic`
  - `test_dsp_signed_saturate_8_basic`

- `DSP_031` -- `si32_dsp_fixed_frac_q16_f` SHALL return the fractional part of a Q16 fixed-point value.
  - (none)

- `DSP_035` -- `si32_dsp_add_16x2_f` SHALL add two packed 16x2 words lane-wise (wrapping).
  - `test_dsp_fixed_from_frac_overflow`, `test_dsp_q8_operations`, `test_dspixed_to_int_q8_basic`
  - `test_dspixedrom_int_q8_basic`

- `DSP_036` -- `si32_dsp_sub_16x2_f` SHALL subtract two packed 16x2 words lane-wise (wrapping).
  - `test_dsp_add_16x2_basic`, `test_dsp_fixed_from_frac_overflow`, `test_dsp_q8_operations`
  - `test_dspixed_to_int_q8_basic`

- `DSP_037` -- `si32_dsp_sat_add_8x4_f` SHALL perform saturating addition on two packed 8x4 bytes lane-wise.
  - `test_dsp_add_8x4_basic`, `test_dsp_simd_16x2_ops`, `test_dsp_sub_8x4_basic`

- `DSP_038` -- `si32_dsp_sat_sub_8x4_f` SHALL perform saturating subtraction on two packed 8x4 bytes lane-wise.
  - `test_dsp_sat_add_8x4_basic`, `test_dsp_simd_16x2_ops`, `test_dsp_sub_8x4_basic`

- `DSP_039` -- `si32_dsp_min_8x4_f` SHALL return the lane-wise minimum of two packed 8x4 bytes.
  - `test_dsp_avg_8x4_basic`, `test_dsp_max_8x4_basic`, `test_dsp_q8_operations`
  - `test_dsp_simd_16x2_ops`

- `DSP_040` -- `si32_dsp_dead_zone_f` SHALL suppress values within a symmetric dead zone around zero.
  - `test_dsp_max_8x4_basic`, `test_dsp_min_8x4_basic`, `test_dsp_simd_16x2_ops`
  - `test_dsp_simd_8x4_ops`, `test_emb_deadzone_neg`, `test_embedded_iir_overflow`
  - `test_embedded_scale_neg_overflow`

- `DSP_042` -- `si32_dsp_debounce_shift_f` SHALL shift the debounce register by one bit and return the current state.
  - `test_dsp_iir_step_q16_basic`, `test_dsp_iir_step_q16_null`, `test_dsp_signal_conditioning`
  - `test_dsp_simd_8x4_ops`

- `DSP_043` -- `si32_dsp_binary_to_thermometer_f` SHALL convert a binary count n to a thermometer code with the lowest n bits set.
  - `test_dsp_priority_encode_basic`, `test_dsp_thermometer_to_binary_basic`

- `DSP_044` -- `si32_dsp_onehot_to_binary_f` SHALL convert a one-hot encoded value to its binary bit-position index.
  - `test_dsp_binary_to_thermometer_basic`, `test_dsp_thermometer_to_binary_basic`

- `DSP_045` -- `si32_dsp_abs_8x4_f` SHALL compute the lane-wise absolute value of four signed bytes in a packed 8x4 word.
  - `test_dsp_abs_16x2_basic`, `test_dsp_mul_16x2_basic`

- `DSP_046` -- `si32_dsp_hadd_16x2_f` SHALL compute the horizontal sum of two sign-extended 16-bit half-words.
  - `test_dsp_abs_16x2_basic`, `test_dsp_abs_8x4_basic`

- `DSP_048` -- `si32_dsp_fixed_to_int_q16_f` SHALL truncate a Q16 fixed-point value to an integer (floor toward negative infinity).
  - (none)

- `DSP_049` -- `si32_dsp_fixed_round_q16_f` SHALL round a Q16 fixed-point value to the nearest integer.
  - (none)

- `DSP_050` -- `si32_dsp_crc16_step_f` SHALL accumulate one byte into the running CRC-16/CCITT-FALSE state.
  - `test_dsp_fixed_from_frac`, `test_dsp_scale_q`

- `DSP_051` -- `si32_dsp_fletcher16_step_f` SHALL accumulate one byte into the running Fletcher-16 checksum state.
  - `test_dsp_fixed_from_frac`, `test_dsp_scale_q`

- `DSP_052` -- `si32_dsp_unpack_16_hi_f` SHALL extract the upper 16-bit half-word from a packed 32-bit value.
  - `test_dsp_crcs`, `test_dsp_fixed_div_q16_overflow`, `test_dsp_pack_8x4`, `test_dsp_scale_q`
  - `test_dsp_scale_q_out_of_range`

- `DSP_053` -- `si32_dsp_pack_8x4_f` SHALL pack four byte values into a single 32-bit word.
  - `test_dsp_crcs`, `test_dsp_pack_16x2`

- `DSP_054` -- `si32_dsp_sat_sub_16x2_f` SHALL perform saturating subtraction on two packed 16x2 words lane-wise.
  - `test_dsp_iir_debounce_priority`, `test_dsp_pack_16x2`, `test_dsp_pack_8x4`
  - `test_dsp_signal_conditioning`, `test_dsp_signed_saturate_16_basic`
  - `test_dsp_signed_saturate_8_basic`

- `DSP_055` -- `si32_dsp_clz_to_shift_f` SHALL return the left-shift count needed to left-justify the most-significant set bit.
  - `test_dsp_pack_8x4`, `test_dsp_sat_16x2`, `test_dsp_scale_q_out_of_range`
  - `test_dsp_unpack_16_sign_ext`

- `DSP_056` -- `si32_dsp_fixed_floor_q16_f` SHALL return the largest integer not exceeding a Q16 fixed-point value.
  - `test_dsp_binary_to_onehot_32`, `test_dsp_fixed_mul_q8_negative_overflow`

- `DSP_057` -- `si32_dsp_fixed_ceil_q16_f` SHALL return the smallest integer not less than a Q16 fixed-point value.
  - `test_dsp_fixed_abs_q16_edge`, `test_dsp_fixed_add_q16_overflow`
  - `test_dsp_fixed_floor_negative_fraction_exact`, `test_dsp_fixed_mul_q8_negative_overflow`

- `DSP_058` -- `si32_dsp_fixed_from_int_q8_f` SHALL scale an integer value to Q23.8 fixed-point representation.
  - `test_dsp_fixed_ceil_no_frac`, `test_dsp_fixed_from_frac_overflow`, `test_dspixed_div_q8_basic`
  - `test_dspixed_div_q8_null`

- `DSP_059` -- `si32_dsp_fixed_to_int_q8_f` SHALL truncate a Q23.8 fixed-point value to an integer by discarding 8 fractional bits.
  - `test_dsp_fixed_ceil_no_frac`, `test_dsp_fixed_from_frac_overflow`, `test_dspixed_div_q8_basic`
  - `test_dspixedrom_int_q8_basic`

- `DSP_060` -- `si32_dsp_add_8x4_f` SHALL add two packed 8x4 bytes lane-wise (wrapping).
  - `test_dsp_add_16x2_basic`, `test_dsp_sub_16x2_basic`

- `DSP_061` -- `si32_dsp_sub_8x4_f` SHALL subtract two packed 8x4 bytes lane-wise (wrapping).
  - `test_dsp_add_8x4_basic`, `test_dsp_sub_16x2_basic`

- `DSP_062` -- `si32_dsp_avg_8x4_f` SHALL compute the lane-wise unsigned average of two packed 8x4 bytes.
  - `test_dsp_q8_operations`, `test_dsp_sat_add_8x4_basic`, `test_dsp_sat_sub_8x4_basic`
  - `test_dsp_simd_16x2_ops`

- `DSP_063` -- `si32_dsp_max_8x4_f` SHALL return the lane-wise maximum of two packed 8x4 bytes.
  - `test_dsp_avg_8x4_basic`, `test_dsp_sat_sub_8x4_basic`, `test_dsp_simd_16x2_ops`

- `DSP_064` -- `si32_dsp_rate_limit_f` SHALL limit the change per step between consecutive values to a maximum rate.
  - `test_dsp_dead_zone_basic`, `test_dsp_min_8x4_basic`, `test_dsp_moving_avg_step_exact_update`
  - `test_dsp_simd_16x2_ops`, `test_dsp_simd_8x4_ops`
  - `test_dsp_timer_prescaler_error_and_exact_division`

- `DSP_065` -- `si32_dsp_priority_encode_f` SHALL return the bit position of the highest set bit, or -1 if mask is zero.
  - `test_dsp_debounce_shift_basic`, `test_dsp_iir_step_q16_basic`, `test_dsp_signal_conditioning`
  - `test_dsp_simd_8x4_ops`

- `DSP_066` -- `si32_dsp_thermometer_to_binary_f` SHALL count the number of contiguous low bits set in a thermometer code.
  - `test_dsp_debounce_shift_basic`, `test_dsp_priority_encode_basic`

- `DSP_067` -- `si32_dsp_mul_16x2_f` SHALL multiply two packed 16x2 half-words lane-wise.
  - `test_dsp_binary_to_onehot_basic`, `test_dsp_is_onehot_basic`

- `DSP_068` -- `si32_dsp_abs_16x2_f` SHALL compute the lane-wise absolute value of two sign-extended 16-bit half-words.
  - `test_dsp_is_onehot_basic`, `test_dsp_mul_16x2_basic`

- `DSP_069` -- `si32_dsp_hadd_8x4_f` SHALL compute the sum of all four unsigned byte lanes of a packed 8x4 word.
  - `test_dsp_abs_8x4_basic`, `test_dsp_hadd_16x2_basic`

- `DSP_070` -- `si32_dsp_sad_8x4_f` SHALL compute the sum of absolute differences across all four byte lanes of two packed 8x4 words.
  - `test_dsp_hadd_16x2_basic`, `test_dsp_hadd_8x4_basic`

- `DSP_071` -- `si32_dsp_signed_saturate_16_f` SHALL clamp a 32-bit value to the signed 16-bit range [-32768, 32767].
  - `test_dsp_moving_avg_step_basic`, `test_dsp_moving_avg_step_null`

- `DSP_072` -- `si32_dsp_signed_saturate_8_f` SHALL clamp a 32-bit value to the signed 8-bit range [-128, 127].
  - `test_dsp_moving_avg_step_basic`, `test_dsp_signed_saturate_16_basic`

### si32_endian

**Test file:** `test_si32_endian.c` -- **38 tests**

#### Requirement Coverage -- si32_endian

- `END_001` -- Correct computation for valid inputs
  - `test_end_be_to_u16`, `test_end_be_to_u16_be_to_u32_bswap16_bswap32_mixed`, `test_end_be_to_u32`
  - `test_end_bswap16_basic`, `test_end_bswap16_ff`, `test_end_bswap16_involution`
  - `test_end_bswap32_basic`, `test_end_bswap32_involution`, `test_end_host_is_le`
  - `test_end_hton32`, `test_end_hton32_exact_bswap_behavior`, `test_end_le_to_u16`
  - `test_end_le_to_u32`, `test_end_ntoh32`, `test_end_ntoh32_exact_bswap_behavior`
  - `test_end_u16_roundtrip_le`, `test_end_u16_to_be`, `test_end_u16_to_le`
  - `test_end_u32_roundtrip_be`, `test_end_u32_to_be`, `test_end_u32_to_le`

- `END_002` -- NULL pointer rejection
  - `test_end_be_to_u16_null`, `test_end_be_to_u16_null_result`, `test_end_be_to_u32_null`
  - `test_end_be_to_u32_null_result`, `test_end_bswap16_null`, `test_end_bswap32_null`
  - `test_end_hton32_null`, `test_end_le_to_u16_null_in`, `test_end_le_to_u16_null_out`
  - `test_end_le_to_u32_null`, `test_end_le_to_u32_null_bv2`, `test_end_le_to_u32_null_result`
  - `test_end_ntoh32_null`, `test_end_u16_to_le_null`

- `END_003` -- Overflow/error detection
  - `test_end_bswap16_zero`

- `END_004` -- Boundary value correctness
  - `test_end_u16_roundtrip_be_edge`, `test_end_u32_roundtrip_le_edge`

#### Function-Level Requirement Coverage -- si32_endian

- `END_005` -- `si32_end_le_to_u16_f` SHALL decode a 2-byte little-endian buffer to a 16-bit unsigned value.
  - `test_end_be_to_u16`, `test_end_bswap32_involution`, `test_end_hton32`, `test_end_le_to_u16`
  - `test_end_le_to_u16_null_in`, `test_end_ntoh32_null`, `test_end_u16_to_be`
  - `test_end_u16_to_le_null`

- `END_006` -- `si32_end_be_to_u16_f` SHALL decode a 2-byte big-endian buffer to a 16-bit unsigned value.
  - `test_end_be_to_u32_null`, `test_end_be_to_u32_null_result`, `test_end_bswap16_involution`
  - `test_end_bswap32_involution`, `test_end_le_to_u16`, `test_end_le_to_u32_null_bv2`
  - `test_end_u16_to_le_null`, `test_end_u32_roundtrip_be`

- `END_007` -- `si32_end_u32_to_le_f` SHALL encode a 32-bit value into a 4-byte little-endian buffer.
  - `test_end_bswap16_involution`, `test_end_bswap32_involution`, `test_end_le_to_u16_null_in`
  - `test_end_le_to_u16_null_out`, `test_end_u16_roundtrip_be_edge`

- `END_008` -- `si32_end_u32_to_be_f` SHALL encode a 32-bit value into a 4-byte big-endian buffer.
  - `test_end_bswap32_involution`, `test_end_le_to_u16_null_out`, `test_end_ntoh32_null`
  - `test_end_u16_roundtrip_le`, `test_end_u32_to_le`

- `END_009` -- `si32_end_le_to_u32_f` SHALL decode a 4-byte little-endian buffer to a 32-bit unsigned value.
  - `test_end_be_to_u16_null`, `test_end_be_to_u16_null_result`, `test_end_be_to_u32`
  - `test_end_be_to_u32_null`, `test_end_bswap16_involution`, `test_end_bswap32_involution`
  - `test_end_le_to_u32`, `test_end_u16_roundtrip_be_edge`, `test_end_u32_to_be`
  - `test_end_u32_to_le`

- `END_010` -- `si32_end_be_to_u32_f` SHALL decode a 4-byte big-endian buffer to a 32-bit unsigned value.
  - `test_end_be_to_u16_null`, `test_end_be_to_u16_null_result`, `test_end_bswap32_involution`
  - `test_end_le_to_u32`, `test_end_le_to_u32_null_bv2`, `test_end_le_to_u32_null_result`
  - `test_end_ntoh32_null`, `test_end_u16_roundtrip_le`, `test_end_u32_roundtrip_be`
  - `test_end_u32_to_be`

- `END_011` -- `si32_end_ntoh32_f` SHALL convert a 32-bit value from network byte order (big-endian) to host byte order.
  - `test_end_bswap32_involution`, `test_end_host_is_le`, `test_end_hton32`
  - `test_end_le_to_u32_null`, `test_end_ntoh32`, `test_end_u16_roundtrip_be_edge`
  - `test_end_u32_roundtrip_le_edge`

- `END_012` -- `si32_end_hton32_f` SHALL convert a 32-bit value from host byte order to network byte order (big-endian).
  - `test_end_bswap32_involution`, `test_end_host_is_le`, `test_end_hton32_exact_bswap_behavior`
  - `test_end_ntoh32`, `test_end_ntoh32_exact_bswap_behavior`, `test_end_u32_roundtrip_le_edge`

- `END_016` -- `si32_end_host_is_le_f` SHALL return `SI32_TRUE` if the host byte order is little-endian, `SI32_FALSE` otherwise.
  - `test_end_be_to_u32`, `test_end_bswap32_involution`, `test_end_host_is_le`
  - `test_end_le_to_u32_null`

### si32_error_coding

**Test file:** `test_si32_error_coding.c` -- **59 tests**

#### Requirement Coverage -- si32_error_coding

- `COD_001` -- Correct computation for valid inputs
  - `test_cod_adler32_deterministic`, `test_cod_adler32_single_byte`, `test_cod_branch_coverage`
  - `test_cod_crc16_combine_basic`, `test_cod_crc16_combine_xor_nonzero_length_exact`
  - `test_cod_crc16_deterministic`, `test_cod_crc16_single_byte`, `test_cod_crc32_combine_two_bytes`
  - `test_cod_crc32_combine_xor_nonzero_length_exact`, `test_cod_crc32_deterministic`
  - `test_cod_crc32_empty`, `test_cod_crc32_multi_byte`, `test_cod_crc32_residue_ok_match`
  - `test_cod_crc32_residue_ok_mismatch`, `test_cod_crc32_single_byte`
  - `test_cod_crc32c_differs_from_crc32`, `test_cod_crc32c_single_byte`
  - `test_cod_deinterleave_block_index_golay24_parity_golay24_syndrome_7_4_mixed`
  - `test_cod_deinterleave_bytes_basic`, `test_cod_deinterleave_bytes_exact_pattern`
  - `test_cod_fletcher32_deterministic`, `test_cod_fletcher32_single_word`
  - `test_cod_hamming_syndrome_valid`, `test_cod_interleave_block_index_basic`
  - `test_cod_interleave_bytes_basic`, `test_cod_interleave_bytes_exact_pattern`
  - `test_cod_interleave_deinterleave_roundtrip`, `test_cod_inverted_copy_check_valid`
  - `test_cod_longitudinal_parity_single`, `test_cod_longitudinal_parity_xor`
  - `test_cod_rs_gf256_mul_identity`, `test_cod_rs_poly_eval_constant`
  - `test_ecc_deinterleave_block_index_deinterleave_bytes_et_al_mixed`
  - `test_secd_deinterleave_bytes_golay24_syndrome_et_al_mixed`

- `COD_002` -- NULL pointer rejection
  - `test_cod_crc16_combine_null`, `test_cod_crc32_combine_null`
  - `test_cod_deinterleave_block_index_null`, `test_cod_deinterleave_bytes_null`
  - `test_cod_golay24_parity_null`, `test_cod_golay24_syndrome_null`
  - `test_cod_hamming_syndrome_null`, `test_cod_interleave_block_index_null`
  - `test_cod_interleave_bytes_null`, `test_cod_longitudinal_parity_null_result`
  - `test_cod_longitudinal_parity_null_words`, `test_cod_null_errors`, `test_cod_rs_gf256_mul_null`
  - `test_cod_rs_poly_eval_null_coeffs`, `test_cod_rs_poly_eval_null_result`

- `COD_003` -- Overflow/error detection
  - `test_cod_crc32_combine_neg_length`, `test_cod_crc32_combine_zero_length`
  - `test_cod_golay24_constructed_word_has_zero_syndrome`, `test_cod_golay24_parity_zero`
  - `test_cod_golay24_syndrome_zero`, `test_cod_inverted_copy_check_invalid`
  - `test_cod_rs_gf256_mul_zero`, `test_cod_rs_poly_eval_count_zero_out_of_range`
  - `test_erc_hamming_syndrome_zero`

- `COD_004` -- Boundary value correctness
  - `test_cod_edge_paths`

#### Function-Level Requirement Coverage -- si32_error_coding

- `COD_005` -- `si32_cod_rs_gf256_mul_f` SHALL multiply two elements in GF(2^8) using the standard CRC-8/RS irreducible polynomial.
  - `test_cod_crc16_combine_basic`, `test_cod_hamming_syndrome_null`
  - `test_cod_hamming_syndrome_valid`, `test_cod_rs_gf256_mul_null`, `test_cod_rs_gf256_mul_zero`

- `COD_006` -- `si32_cod_rs_poly_eval_f` SHALL evaluate a polynomial over GF(2^8) at a given point using Horner's method.
  - `test_cod_crc16_combine_basic`, `test_cod_deinterleave_bytes_exact_pattern`
  - `test_cod_interleave_bytes_exact_pattern`, `test_cod_rs_gf256_mul_identity`
  - `test_cod_rs_gf256_mul_zero`, `test_cod_rs_poly_eval_null_coeffs`
  - `test_cod_rs_poly_eval_null_result`

- `COD_007` -- `si32_cod_crc16_combine_f` SHALL combine two CRC-16 values representing consecutive data segments.
  - `test_cod_crc16_combine_basic`, `test_cod_crc16_combine_null`
  - `test_cod_crc32_combine_neg_length`, `test_cod_crc32_combine_two_bytes`
  - `test_cod_deinterleave_bytes_basic`, `test_cod_deinterleave_bytes_null`

- `COD_008` -- `si32_cod_crc32_residue_ok_f` SHALL return `SI32_TRUE` if the CRC-32 residue equals the expected magic residue constant.
  - `test_cod_crc32_residue_ok_match`, `test_cod_rs_poly_eval_constant`
  - `test_cod_rs_poly_eval_null_result`

- `COD_009` -- `si32_cod_interleave_block_index_f` SHALL compute the interleaved matrix index for a row-major linear index.
  - `test_cod_crc32_residue_ok_match`, `test_cod_crc32_residue_ok_mismatch`
  - `test_cod_deinterleave_block_index_null`, `test_cod_interleave_block_index_basic`
  - `test_cod_interleave_block_index_null`

- `COD_010` -- `si32_cod_deinterleave_block_index_f` SHALL compute the de-interleaved linear index from an interleaved matrix index.
  - `test_cod_deinterleave_block_index_null`, `test_cod_interleave_block_index_basic`
  - `test_cod_interleave_block_index_null`

- `COD_011` -- `si32_cod_golay24_syndrome_f` SHALL compute the 12-bit Golay syndrome for a 24-bit codeword.
  - `test_cod_deinterleave_block_index_null`, `test_cod_deinterleave_bytes_exact_pattern`
  - `test_cod_golay24_syndrome_null`, `test_cod_interleave_deinterleave_roundtrip`
  - `test_cod_rs_poly_eval_count_zero_out_of_range`

- `COD_012` -- `si32_cod_golay24_parity_f` SHALL compute the 12-bit Golay parity field from 12 data bits.
  - `test_cod_deinterleave_bytes_exact_pattern`, `test_cod_golay24_parity_null`
  - `test_cod_golay24_syndrome_null`, `test_cod_golay24_syndrome_zero`
  - `test_cod_rs_poly_eval_count_zero_out_of_range`

- `COD_013` -- `si32_cod_inverted_copy_check_f` SHALL verify that a value equals the bitwise complement of its redundant copy.
  - `test_cod_golay24_parity_null`, `test_cod_golay24_parity_zero`
  - `test_cod_inverted_copy_check_valid`

- `COD_014` -- `si32_cod_longitudinal_parity_f` SHALL compute the longitudinal XOR parity of an array of 32-bit words.
  - `test_cod_inverted_copy_check_invalid`, `test_cod_inverted_copy_check_valid`
  - `test_cod_longitudinal_parity_null_result`, `test_cod_longitudinal_parity_null_words`
  - `test_cod_longitudinal_parity_single`

- `COD_015` -- `si32_cod_crc32_finalize_f` SHALL finalize a CRC-32 computation by inverting the accumulated state.
  - `test_cod_crc16_combine_basic`, `test_cod_crc32_deterministic`, `test_cod_crc32_empty`
  - `test_cod_crc32_single_byte`, `test_cod_crc32c_single_byte`, `test_cod_rs_poly_eval_constant`
  - `test_cod_rs_poly_eval_null_result`

- `COD_017` -- `si32_cod_crc32c_finalize_f` SHALL finalize a CRC-32C computation by inverting the accumulated state.
  - `test_cod_crc32_deterministic`, `test_cod_crc32_multi_byte`, `test_cod_crc32c_single_byte`

- `COD_019` -- `si32_cod_crc16_finalize_f` SHALL finalize a CRC-16 computation.
  - `test_cod_crc16_combine_basic`, `test_cod_crc16_combine_null`
  - `test_cod_crc32c_differs_from_crc32`, `test_cod_crc32c_single_byte`

- `COD_024` -- `si32_cod_adler32_step_f` SHALL accumulate one byte into the running Adler-32 checksum state.
  - `test_cod_adler32_single_byte`, `test_cod_crc16_combine_basic`, `test_cod_crc16_combine_null`
  - `test_cod_crc16_deterministic`, `test_cod_crc16_single_byte`

- `COD_025` -- `si32_cod_fletcher32_step_f` SHALL accumulate one half-word into the running Fletcher-32 state.
  - `test_cod_adler32_deterministic`, `test_cod_adler32_single_byte`, `test_cod_crc16_combine_basic`
  - `test_cod_fletcher32_single_word`

- `COD_026` -- `si32_cod_crc16_step_f` SHALL accumulate one byte into the running CRC-16/CCITT state.
  - `test_cod_crc16_single_byte`, `test_cod_crc32c_differs_from_crc32`
  - `test_cod_crc32c_single_byte`

- `COD_027` -- `si32_cod_fletcher32_finalize_f` SHALL finalize a Fletcher-32 computation.
  - `test_cod_adler32_deterministic`, `test_cod_adler32_single_byte`

- `COD_028` -- `si32_cod_adler32_finalize_f` SHALL finalize an Adler-32 computation.
  - `test_cod_crc16_combine_basic`, `test_cod_crc16_deterministic`, `test_cod_crc16_single_byte`

- `COD_029` -- `si32_cod_crc32_step_f` SHALL accumulate one byte into the running CRC-32 state.
  - `test_cod_crc32_deterministic`, `test_cod_crc32_empty`, `test_cod_crc32_multi_byte`
  - `test_cod_crc32_single_byte`, `test_cod_crc32c_single_byte`, `test_cod_rs_poly_eval_constant`
  - `test_cod_rs_poly_eval_null_result`

- `COD_030` -- `si32_cod_crc32c_step_f` SHALL accumulate one byte into the running CRC-32C state.
  - `test_cod_crc32_deterministic`, `test_cod_crc32_multi_byte`, `test_cod_crc32c_single_byte`

### si32_eventlog

**Test file:** `test_si32_eventlog.c` -- **40 tests**

#### Requirement Coverage -- si32_eventlog

- `EVL_001` -- Correct computation for valid inputs
  - `test_evl_count_basic`, `test_evl_count_capped`, `test_evl_count_null2`
  - `test_evl_freeze_gate_cases`, `test_evl_freeze_gate_not_full`, `test_evl_freeze_gate_wrapped`
  - `test_evl_hwm_update_higher`, `test_evl_hwm_update_lower`, `test_evl_push_basic`
  - `test_evl_push_filtered_above_threshold`, `test_evl_push_filtered_below_threshold`
  - `test_evl_push_filtered_equal_threshold_pushes`, `test_evl_read_most_recent`
  - `test_evl_read_older`, `test_evl_window_hash_deterministic`
  - `test_evl_window_hash_single_entry_exact`, `test_evl_wrapped_false`, `test_evl_wrapped_true`

- `EVL_002` -- NULL pointer rejection
  - `test_evl_count_null`, `test_evl_hwm_null`, `test_evl_hwm_update_null`
  - `test_evl_push_filtered_null`, `test_evl_push_null`, `test_evl_push_null_buf`
  - `test_evl_push_null_head`, `test_evl_read_null`, `test_evl_read_null_buf`
  - `test_evl_read_null_result`, `test_evl_window_hash_null`, `test_evl_window_hash_null_buf`
  - `test_evl_window_hash_null_result`

- `EVL_003` -- Overflow/error detection
  - `test_eventlog_push_neg_capacity`, `test_eventlog_read_age_overflow`
  - `test_eventlog_wrapped_neg_cap`, `test_evl_count_invalid`, `test_evl_read_invalid`

- `EVL_004` -- Boundary value correctness
  - `test_evl_count_full_capacity_boundary`, `test_evl_push_wrap`
  - `test_evl_push_wrap_exact_slot_and_head`, `test_evl_read_after_wrap_exact_ages`

#### Function-Level Requirement Coverage -- si32_eventlog

- `EVL_005` -- `si32_evl_wrapped_f` SHALL return SI32_TRUE if the log has wrapped around.
  - `test_eventlog_push_neg_capacity`, `test_eventlog_read_age_overflow`
  - `test_evl_push_filtered_above_threshold`, `test_evl_push_filtered_below_threshold`
  - `test_evl_wrapped_false`

- `EVL_006` -- `si32_evl_hwm_update_f` SHALL update the high-water-mark counter to reflect the maximum observed occupancy.
  - `test_evl_count_capped`, `test_evl_hwm_update_higher`, `test_evl_hwm_update_null`
  - `test_evl_push_filtered_null`, `test_evl_wrapped_false`, `test_evl_wrapped_true`

- `EVL_007` -- `si32_evl_freeze_gate_f` SHALL return SI32_TRUE if the log has free space (head < capacity), SI32_FALSE otherwise.
  - `test_evl_freeze_gate_not_full`, `test_evl_hwm_null`, `test_evl_hwm_update_higher`
  - `test_evl_hwm_update_lower`, `test_evl_push_filtered_null`

- `EVL_008` -- `si32_evl_window_hash_f` SHALL compute a deterministic XOR fold over a window of recent log entries for tamper detection.
  - `test_evl_freeze_gate_cases`, `test_evl_freeze_gate_not_full`, `test_evl_freeze_gate_wrapped`
  - `test_evl_hwm_null`, `test_evl_push_filtered_equal_threshold_pushes`
  - `test_evl_read_after_wrap_exact_ages`, `test_evl_window_hash_null_buf`
  - `test_evl_window_hash_null_result`

### si32_fault

**Test file:** `test_si32_fault.c` -- **95 tests**

#### Requirement Coverage -- si32_fault

- `FLT_001` -- Correct computation for valid inputs
  - `test_fault_backoff_cap`, `test_flt_age_step_decrement`, `test_flt_age_step_decrements`
  - `test_flt_age_step_expired`, `test_flt_age_step_expires`, `test_flt_backoff_capped`
  - `test_flt_backoff_negative_retries_returns_base`, `test_flt_backoff_step_basic`
  - `test_flt_backoff_step_capped`, `test_flt_backoff_step_edges`, `test_flt_code_pack_bad_code`
  - `test_flt_code_pack_exact_word_layout`, `test_flt_code_pack_range`, `test_flt_code_pack_unpack`
  - `test_flt_code_pack_unpack_roundtrip`, `test_flt_counter_asserted_at_threshold`
  - `test_flt_counter_decrement`, `test_flt_counter_decrement_floor`
  - `test_flt_counter_step_decrement`, `test_flt_counter_step_edges`
  - `test_flt_counter_step_increment`, `test_flt_freeze_frame_priority_basic`
  - `test_flt_freeze_frame_priority_exact_linear`, `test_flt_inhibit_guard_inhibited`
  - `test_flt_inhibit_guard_no_fault`, `test_flt_inhibit_guard_real_fault`, `test_flt_is_fatal`
  - `test_flt_is_fatal_success`, `test_flt_is_retryable`, `test_flt_is_retryable_explicit_set`
  - `test_flt_is_retryable_success`, `test_flt_isolation_mask_exact_bitwise_and`
  - `test_flt_isolation_mask_no_failure`, `test_flt_isolation_mask_with_deps`
  - `test_flt_latch_clear`, `test_flt_latch_hold`, `test_flt_latch_step_asserts`
  - `test_flt_latch_step_clear`, `test_flt_latch_step_clear2`, `test_flt_latch_step_stays_latched`
  - `test_flt_recovery_window_ok`, `test_flt_recovery_window_ok_enough_time`
  - `test_flt_recovery_window_ok_not_enough`, `test_flt_severity_all`
  - `test_flt_severity_out_of_range`, `test_flt_severity_success`, `test_flt_severity_success_bv2`
  - `test_flt_severity_unknown`, `test_flt_severity_warning_default_exact`
  - `test_flt_trip_step_at_threshold`, `test_flt_trip_step_below_threshold`
  - `test_flt_trip_step_not_asserted_even_above_threshold`, `test_flt_trip_step_tripped`

- `FLT_002` -- NULL pointer rejection
  - `test_flt_age_step_null_age`, `test_flt_age_step_null_expired`, `test_flt_backoff_step_null`
  - `test_flt_code_pack_null`, `test_flt_code_unpack_null_code`, `test_flt_code_unpack_null_domain`
  - `test_flt_code_unpack_null_severity`, `test_flt_counter_step_null`
  - `test_flt_domain_classify_null`, `test_flt_escalate_null`, `test_flt_freeze_frame_priority_null`
  - `test_flt_latch_step_null`, `test_flt_severity_null`, `test_flt_trip_step_null`

- `FLT_003` -- Overflow/error detection
  - `test_fault_freeze_frame_domain`, `test_flt_age_step_zero`, `test_flt_backoff_step_zero_retries`
  - `test_flt_counter_invalid_args`, `test_flt_counter_step_floor_zero`
  - `test_flt_domain_classify_basic`, `test_flt_domain_classify_exact_nibbles`
  - `test_flt_domain_classify_high`, `test_flt_domain_classify_high_bv2`
  - `test_flt_escalate_invalid`, `test_flt_freeze_frame_priority_domain`
  - `test_flt_freeze_priority_neg_age`, `test_flt_freeze_priority_neg_severity`
  - `test_flt_freeze_priority_zero_max_age`, `test_flt_priority_neg_age`
  - `test_flt_severity_div_zero`, `test_flt_severity_domain`, `test_flt_severity_overflow`
  - `test_flt_trip_step_invalid`

- `FLT_004` -- Boundary value correctness
  - `test_flt_counter_saturated`, `test_flt_escalate_above_limit`, `test_flt_escalate_at_limit`
  - `test_flt_escalate_at_limit_exact_increment`, `test_flt_escalate_below_limit`
  - `test_flt_escalate_below_limit_bv2`, `test_flt_escalate_limit_with_fatal_input`
  - `test_flt_priority_age_exceeds_max`, `test_flt_recovery_window_equal_boundary_true`

#### Function-Level Requirement Coverage -- si32_fault

- `FLT_005` -- `si32_flt_latch_step_f` SHALL update a latched-fault state with an optional clear request.
  - `test_flt_counter_decrement_floor`, `test_flt_counter_invalid_args`
  - `test_flt_counter_saturated`, `test_flt_counter_step_decrement`, `test_flt_counter_step_edges`
  - `test_flt_counter_step_floor_zero`, `test_flt_is_fatal`, `test_flt_latch_step_asserts`
  - `test_flt_latch_step_null`, `test_flt_latch_step_stays_latched`, `test_flt_severity_success_bv2`

- `FLT_006` -- `si32_flt_trip_step_f` SHALL determine whether a fault trips based on the counter value and trip threshold.
  - `test_flt_counter_step_edges`, `test_flt_freeze_priority_neg_age`
  - `test_flt_freeze_priority_zero_max_age`, `test_flt_latch_step_clear`
  - `test_flt_latch_step_clear2`, `test_flt_latch_step_stays_latched`
  - `test_flt_trip_step_at_threshold`, `test_flt_trip_step_below_threshold`
  - `test_flt_trip_step_null`

- `FLT_007` -- `si32_flt_backoff_step_f` SHALL compute a capped retry backoff delay.
  - `test_flt_age_step_expired`, `test_flt_age_step_zero`, `test_flt_backoff_step_null`
  - `test_flt_backoff_step_zero_retries`, `test_flt_counter_saturated`
  - `test_flt_domain_classify_high`, `test_flt_escalate_invalid`
  - `test_flt_is_retryable_explicit_set`, `test_flt_latch_hold`, `test_flt_latch_step_clear2`
  - `test_flt_severity_warning_default_exact`, `test_flt_trip_step_at_threshold`
  - `test_flt_trip_step_invalid`, `test_flt_trip_step_not_asserted_even_above_threshold`

- `FLT_008` -- `si32_flt_code_pack_f` SHALL pack domain, code, and severity into a single diagnostic word.
  - `test_flt_backoff_capped`, `test_flt_backoff_negative_retries_returns_base`
  - `test_flt_backoff_step_capped`, `test_flt_backoff_step_edges`
  - `test_flt_backoff_step_zero_retries`, `test_flt_code_pack_null`
  - `test_flt_escalate_below_limit_bv2`, `test_flt_freeze_frame_priority_domain`
  - `test_flt_is_retryable_explicit_set`, `test_flt_latch_hold`, `test_flt_trip_step_invalid`

- `FLT_009` -- `si32_flt_code_unpack_f` SHALL unpack domain, code, and severity from a diagnostic word.
  - `test_flt_backoff_step_capped`, `test_flt_code_pack_null`, `test_flt_code_pack_unpack_roundtrip`
  - `test_flt_code_unpack_null_code`, `test_flt_counter_asserted_at_threshold`
  - `test_flt_escalate_below_limit_bv2`, `test_flt_freeze_frame_priority_domain`
  - `test_flt_severity_domain`

- `FLT_010` -- `si32_flt_escalate_f` SHALL escalate fault severity after repeated occurrences according to the configured policy.
  - `test_flt_backoff_capped`, `test_flt_backoff_negative_retries_returns_base`
  - `test_flt_backoff_step_edges`, `test_flt_code_pack_bad_code`
  - `test_flt_code_pack_exact_word_layout`, `test_flt_code_pack_range`
  - `test_flt_code_pack_unpack_roundtrip`, `test_flt_code_unpack_null_domain`
  - `test_flt_counter_invalid_args`, `test_flt_escalate_at_limit`, `test_flt_escalate_below_limit`
  - `test_flt_escalate_null`, `test_flt_latch_clear`

- `FLT_011` -- `si32_flt_recovery_window_ok_f` SHALL return SI32_TRUE when enough quiet time has elapsed to permit recovery.
  - `test_flt_code_pack_exact_word_layout`, `test_flt_escalate_above_limit`
  - `test_flt_escalate_at_limit`, `test_flt_escalate_at_limit_exact_increment`
  - `test_flt_escalate_below_limit`, `test_flt_escalate_limit_with_fatal_input`
  - `test_flt_recovery_window_ok_enough_time`

- `FLT_012` -- `si32_flt_domain_classify_f` SHALL classify a fault into its corresponding domain category.
  - `test_flt_code_pack_range`, `test_flt_domain_classify_null`
  - `test_flt_escalate_at_limit_exact_increment`, `test_flt_escalate_invalid`
  - `test_flt_escalate_limit_with_fatal_input`, `test_flt_recovery_window_equal_boundary_true`
  - `test_flt_recovery_window_ok`, `test_flt_recovery_window_ok_enough_time`
  - `test_flt_recovery_window_ok_not_enough`

- `FLT_013` -- `si32_flt_inhibit_guard_f` SHALL suppress fault recording during deliberate test mode when inhibition is active.
  - `test_flt_domain_classify_basic`, `test_flt_domain_classify_null`
  - `test_flt_inhibit_guard_inhibited`, `test_flt_inhibit_guard_real_fault`

- `FLT_014` -- `si32_flt_freeze_frame_priority_f` SHALL compute the priority for capturing a fault freeze-frame record.
  - `test_fault_backoff_cap`, `test_flt_age_step_zero`, `test_flt_backoff_step_basic`
  - `test_flt_code_unpack_null_code`, `test_flt_code_unpack_null_severity`
  - `test_flt_domain_classify_exact_nibbles`, `test_flt_domain_classify_high`
  - `test_flt_escalate_below_limit_bv2`, `test_flt_freeze_frame_priority_null`
  - `test_flt_freeze_priority_neg_age`, `test_flt_freeze_priority_neg_severity`
  - `test_flt_inhibit_guard_inhibited`, `test_flt_inhibit_guard_no_fault`, `test_flt_latch_clear`
  - `test_flt_priority_neg_age`, `test_flt_recovery_window_equal_boundary_true`

- `FLT_015` -- `si32_flt_age_step_f` SHALL age a fault counter by one step according to the configured decay rule.
  - `test_flt_age_step_decrement`, `test_flt_age_step_decrements`, `test_flt_age_step_expired`
  - `test_flt_age_step_null_age`, `test_flt_age_step_null_expired`
  - `test_flt_freeze_frame_priority_basic`, `test_flt_freeze_frame_priority_null`
  - `test_flt_priority_age_exceeds_max`, `test_flt_priority_neg_age`

- `FLT_020` -- `si32_flt_isolation_mask_f` SHALL return a bitmask of faults contributing to a given isolation target.
  - `test_flt_age_step_decrements`, `test_flt_age_step_expires`
  - `test_flt_domain_classify_exact_nibbles`, `test_flt_freeze_frame_priority_exact_linear`
  - `test_flt_isolation_mask_no_failure`

### si32_fixed

**Test file:** `test_si32_fixed.c` -- **178 tests**

#### Requirement Coverage -- si32_fixed

- `FIX_001` -- Correct computation for valid inputs
  - `test_fix_acos_out_of_range`, `test_fix_acos_q16_asin_q16_atan2_full_q16_bilinear_q16_mixed`
  - `test_fix_acos_q16_asin_q16_atan2_full_q16_bilinear_q16_mixed_2`, `test_fix_acos_q16_basic`
  - `test_fix_acos_q16_bilinear_q16_cosh_q16_exp2_q16_mixed`, `test_fix_asin_out_of_range`
  - `test_fix_asin_q16_basic`, `test_fix_asin_q16_cosh_q16_exp2_q16_lerp_q16_mixed`
  - `test_fix_atan2_full_q16`, `test_fix_atan2_negx`, `test_fix_atan2_quadrants`
  - `test_fix_bilinear_q16_basic`, `test_fix_cosh_q16_basic`, `test_fix_deg_q16rad`
  - `test_fix_exp2_q16_basic`, `test_fix_exp2_q16_large`, `test_fix_exp2_q16_moderate`
  - `test_fix_exp2_underflow`, `test_fix_exp_q16_basic`, `test_fix_hysteresis_q16_basic`
  - `test_fix_lerp_q16_basic`, `test_fix_ln_coverage`, `test_fix_ln_negative`, `test_fix_ln_one`
  - `test_fix_ln_q16_basic`, `test_fix_log10_q16_basic`, `test_fix_log2_q16_basic`
  - `test_fix_mac_q15`, `test_fix_mul_q15`, `test_fix_normalize_q15`, `test_fix_normalize_q15_basic`
  - `test_fix_pid_step_q16_basic`, `test_fix_pow_q16_basic`, `test_fix_q16_to_q24`
  - `test_fix_q16_to_q8`, `test_fix_q24_to_q16`, `test_fix_q8_to_q16`, `test_fix_qconv`
  - `test_fix_qconv_q_in_negative`, `test_fix_qconv_q_in_over30`, `test_fix_qconv_q_out_gt_30`
  - `test_fix_qconv_q_out_negative`, `test_fix_qconv_q_out_over30`, `test_fix_qconv_right_shift`
  - `test_fix_recip_q16`, `test_fix_rsqrt_negative`, `test_fix_rsqrt_q16_basic`
  - `test_fix_sincos_default_case`, `test_fix_sincos_q0`, `test_fix_sincos_q1`
  - `test_fix_sincos_q16`, `test_fix_sincos_q16_quadrant0`, `test_fix_sincos_q16_quadrant1`
  - `test_fix_sincos_q16_quadrant2`, `test_fix_sincos_q16_quadrant3`, `test_fix_sincos_q2`
  - `test_fix_sincos_q3`, `test_fix_sincos_quadrant2`, `test_fix_sincos_quadrant3`
  - `test_fix_sincos_quadrants`, `test_fix_sinh_q16_basic`, `test_fix_slope_q16_basic`
  - `test_fix_smooth_step_bounds`, `test_fix_smooth_step_q16_basic`, `test_fix_sqrt_negative`
  - `test_fix_sqrt_q16`, `test_fix_tan_near_90`, `test_fix_tan_q16_basic`, `test_fix_tanh_q16_basic`

- `FIX_002` -- NULL pointer rejection
  - `test_fix_acos_q16_null`, `test_fix_asin_q16_null`, `test_fix_bilinear_q16_null`
  - `test_fix_clamp_mag_q16_null`, `test_fix_clamp_q16_null`, `test_fix_cosh_q16_null`
  - `test_fix_exp2_q16_null`, `test_fix_exp_q16_null`, `test_fix_lerp_q16_null`
  - `test_fix_lerp_q16_null_simple`, `test_fix_ln_q16_null`, `test_fix_log10_q16_null`
  - `test_fix_log2_q16_null`, `test_fix_normalize_q15_null`, `test_fix_pid_null_integral`
  - `test_fix_pid_null_output`, `test_fix_pid_null_prev_error`, `test_fix_pid_null_state`
  - `test_fix_pid_step_q16_null`, `test_fix_pow_q16_null`, `test_fix_rsqrt_q16_null`
  - `test_fix_sincos_null_cos`, `test_fix_sincos_null_sin`, `test_fix_sinh_q16_null`
  - `test_fix_slope_q16_null`, `test_fix_smooth_step_q16_null`, `test_fix_tan_q16_null`
  - `test_fix_tanh_q16_null`, `test_fix_wrap_unit_q16_null`

- `FIX_003` -- Overflow/error detection
  - `test_fix_acos_domain`, `test_fix_asin_domain`, `test_fix_asin_neg_out_of_range`
  - `test_fix_atan2_zero_zero`, `test_fix_bilinear_overflow`
  - `test_fix_bilinear_q16_cosh_q16_exp2_q16_hysteresis_q16_overflow`, `test_fix_clamp_domain`
  - `test_fix_conv_overflow`, `test_fix_cosh_overflow`, `test_fix_cosh_overflow_bv2`
  - `test_fix_error_paths`, `test_fix_exp2_overflow`, `test_fix_exp2_overflow_bv2`
  - `test_fix_exp2_zero`, `test_fix_exp_overflow`, `test_fix_exp_q16_overflow_negative_extreme`
  - `test_fix_lerp_overflow`, `test_fix_lerp_overflow_bv2`, `test_fix_lerp_q16_clamp_t_neg`
  - `test_fix_ln_domain`, `test_fix_ln_zero`, `test_fix_log10_domain`, `test_fix_log2_domain`
  - `test_fix_mac_q15_neg_saturation`, `test_fix_mul_q15_neg_neg`, `test_fix_negate_overflow`
  - `test_fix_normalize_zero`, `test_fix_pid_integral_saturate_neg`
  - `test_fix_pid_step_q16_overflow`, `test_fix_pow_domain`, `test_fix_pow_neg_base`
  - `test_fix_pow_overflow`, `test_fix_pow_overflow_neg`, `test_fix_pow_q16_overflow`
  - `test_fix_pow_q16_overflow_negative_extreme`, `test_fix_pow_zero_base`
  - `test_fix_q16_to_q24_overflow`, `test_fix_q16_to_q8_overflow`, `test_fix_qconv_overflow`
  - `test_fix_qconv_overflow_left`, `test_fix_qconv_overflow_neg`, `test_fix_qconv_q_in_neg`
  - `test_fix_recip_divzero`, `test_fix_recip_overflow_neg`, `test_fix_recip_zero`
  - `test_fix_rsqrt_domain`, `test_fix_rsqrt_zero`, `test_fix_sinh_overflow`
  - `test_fix_sinh_overflow_bv2`, `test_fix_slope_divzero`, `test_fix_slope_dx_zero`
  - `test_fix_slope_overflow`, `test_fix_slope_overflow_bv2`, `test_fix_slope_overflow_neg`
  - `test_fix_slope_q16_overflow_neg`, `test_fix_slope_q16_overflow_pos`
  - `test_fix_smooth_step_overflow`, `test_fix_sqrt_domain`, `test_fix_sqrt_zero`
  - `test_fix_tan_divzero`, `test_fix_tan_divzero2`, `test_fix_tan_overflow`
  - `test_fix_tanh_overflow`, `test_fix_tanh_overflow_bv2`, `test_fix_wrap_unit_overflow`

- `FIX_004` -- Boundary value correctness
  - `test_fix_asin_q16_bilinear_q16_clamp_mag_q16_cosh_q16_coverage`, `test_fix_bilinear_edge`
  - `test_fix_clamp_mag_negative`, `test_fix_clamp_mag_paths`, `test_fix_clamp_mag_q16_basic`
  - `test_fix_clamp_q16_basic`, `test_fix_clamp_q16_paths`, `test_fix_mul_q15_negative_saturation`
  - `test_fix_mul_q15_positive_saturation`, `test_fix_mul_q15_saturate_pos`
  - `test_fix_mul_q15_saturation`, `test_fix_wrap_unit`, `test_fix_wrap_unit_q16_basic`
  - `test_fix_wrap_unit_q16_edge_two_turns_exact`, `test_fixed_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_fixed

- `FIX_005` -- `si32_fix_atan2_full_q16_f` SHALL compute full-circle atan2 in Q16 fixed-point.
  - `test_fix_atan2_zero_zero`, `test_fix_q24_to_q16`, `test_fix_qconv`
  - `test_fix_sincos_default_case`, `test_fix_sincos_quadrants`, `test_fix_tan_divzero`
  - `test_fix_tan_divzero2`

- `FIX_006` -- `si32_fix_exp2_q16_f` SHALL compute the base-2 exponential in Q16 fixed-point.
  - `test_fix_acos_domain`, `test_fix_acos_q16_basic`, `test_fix_asin_domain`
  - `test_fix_exp2_q16_large`, `test_fix_exp2_q16_null`, `test_fix_pid_integral_saturate_neg`
  - `test_fix_pid_step_q16_overflow`, `test_fix_pow_overflow_neg`, `test_fix_qconv_overflow_left`
  - `test_fix_qconv_right_shift`, `test_fix_sincos_null_cos`, `test_fix_slope_q16_overflow_pos`
  - `test_fix_tan_overflow`

- `FIX_007` -- `si32_fix_ln_q16_f` SHALL compute the natural logarithm in Q16 fixed-point.
  - `test_fix_acos_domain`, `test_fix_atan2_negx`, `test_fix_conv_overflow`
  - `test_fix_exp2_overflow`, `test_fix_exp2_overflow_bv2`, `test_fix_exp2_q16_basic`
  - `test_fix_exp2_zero`, `test_fix_ln_q16_null`, `test_fix_ln_zero`, `test_fix_qconv_right_shift`
  - `test_fix_smooth_step_bounds`, `test_fix_tan_overflow`

- `FIX_008` -- `si32_fix_log2_q16_f` SHALL compute the base-2 logarithm in Q16 fixed-point.
  - `test_fix_exp2_overflow`, `test_fix_ln_domain`, `test_fix_ln_q16_basic`
  - `test_fix_log2_q16_null`, `test_fix_smooth_step_bounds`

- `FIX_009` -- `si32_fix_exp_q16_f` SHALL compute the natural exponential in Q16 fixed-point.
  - `test_fix_clamp_mag_paths`, `test_fix_exp2_q16_moderate`, `test_fix_exp_q16_null`
  - `test_fix_log10_domain`, `test_fix_log10_q16_basic`, `test_fix_log2_domain`
  - `test_fix_pow_q16_overflow`, `test_fix_smooth_step_bounds`

- `FIX_010` -- `si32_fix_sqrt_q16_f` SHALL compute the square root in Q16 fixed-point.
  - `test_fix_atan2_full_q16`, `test_fix_exp2_zero`, `test_fix_exp_overflow`, `test_fix_ln_negative`
  - `test_fix_ln_one`, `test_fix_ln_zero`, `test_fix_log10_domain`, `test_fix_sincos_q16`

- `FIX_011` -- `si32_fix_recip_q16_f` SHALL compute the reciprocal in Q16 fixed-point.
  - `test_fix_exp_overflow`, `test_fix_ln_negative`, `test_fix_mul_q15`
  - `test_fix_qconv_overflow_neg`, `test_fix_qconv_q_in_neg`, `test_fix_smooth_step_bounds`
  - `test_fix_sqrt_domain`, `test_fix_sqrt_negative`, `test_fix_sqrt_q16`

- `FIX_012` -- `si32_fix_rsqrt_q16_f` SHALL compute the reciprocal square root in Q16 fixed-point.
  - `test_fix_exp_q16_basic`, `test_fix_mac_q15`, `test_fix_recip_divzero`, `test_fix_recip_zero`
  - `test_fix_rsqrt_q16_null`, `test_fix_rsqrt_zero`, `test_fix_smooth_step_bounds`
  - `test_fix_sqrt_domain`, `test_fix_sqrt_negative`

- `FIX_013` -- `si32_fix_normalize_q15_f` SHALL normalize a Q15 value to the range [16384, 32767].
  - `test_fix_conv_overflow`, `test_fix_ln_coverage`, `test_fix_mac_q15`
  - `test_fix_normalize_q15_null`, `test_fix_pow_q16_basic`, `test_fix_slope_dx_zero`
  - `test_fix_slope_overflow_bv2`

- `FIX_014` -- `si32_fix_pid_step_q16_f` SHALL perform one PID controller step in Q16 fixed-point.
  - `test_fix_cosh_overflow_bv2`, `test_fix_mac_q15`, `test_fix_normalize_q15_basic`
  - `test_fix_pid_null_integral`, `test_fix_pid_null_prev_error`, `test_fix_pid_step_q16_null`
  - `test_fix_qconv_q_in_negative`, `test_fix_qconv_q_in_over30`, `test_fix_recip_overflow_neg`
  - `test_fix_slope_overflow_neg`, `test_fix_slope_q16_overflow_neg`
  - `test_fix_slope_q16_overflow_pos`, `test_fix_tanh_overflow_bv2`

- `FIX_015` -- `si32_fix_slope_q16_f` SHALL compute the slope in Q16 fixed-point.
  - `test_fix_lerp_overflow`, `test_fix_mac_q15`, `test_fix_mul_q15_saturation`
  - `test_fix_pid_null_state`, `test_fix_pid_step_q16_basic`, `test_fix_qconv_overflow_neg`
  - `test_fix_recip_overflow_neg`, `test_fix_sincos_q16_quadrant0`, `test_fix_sincos_q16_quadrant3`
  - `test_fix_slope_divzero`, `test_fix_slope_dx_zero`, `test_fix_slope_q16_null`
  - `test_fix_slope_q16_overflow_neg`, `test_fix_tanh_overflow_bv2`

- `FIX_016` -- `si32_fix_tan_q16_f` SHALL compute the tangent in Q16 fixed-point and guard the cos==0 domain case.
  - `test_fix_acos_out_of_range`, `test_fix_asin_neg_out_of_range`, `test_fix_q16_to_q8_overflow`
  - `test_fix_sincos_default_case`, `test_fix_sincos_null_cos`, `test_fix_sincos_null_sin`
  - `test_fix_sincos_quadrants`, `test_fix_tanh_q16_basic`

- `FIX_017` -- `si32_fix_asin_q16_f` SHALL compute the arc sine in Q16 fixed-point.
  - `test_fix_asin_out_of_range`, `test_fix_atan2_quadrants`, `test_fix_atan2_zero_zero`
  - `test_fix_clamp_mag_paths`, `test_fix_pow_neg_base`, `test_fix_pow_zero_base`
  - `test_fix_smooth_step_bounds`

- `FIX_018` -- `si32_fix_acos_q16_f` SHALL compute the arc cosine in Q16 fixed-point.
  - `test_fix_acos_q16_null`, `test_fix_asin_domain`, `test_fix_asin_neg_out_of_range`
  - `test_fix_asin_out_of_range`, `test_fix_atan2_quadrants`, `test_fix_clamp_mag_paths`
  - `test_fix_smooth_step_bounds`

- `FIX_019` -- `si32_fix_pow_q16_f` SHALL compute the power function in Q16 fixed-point.
  - `test_fix_exp2_q16_large`, `test_fix_exp2_q16_moderate`
  - `test_fix_exp_q16_overflow_negative_extreme`, `test_fix_ln_one`, `test_fix_mac_q15`
  - `test_fix_pid_integral_saturate_neg`, `test_fix_pid_null_output`, `test_fix_pid_null_prev_error`
  - `test_fix_pow_q16_null`, `test_fix_pow_q16_overflow`, `test_fix_pow_zero_base`
  - `test_fix_recip_divzero`, `test_fix_rsqrt_domain`, `test_fix_rsqrt_q16_basic`
  - `test_fix_slope_overflow_neg`, `test_fix_smooth_step_bounds`, `test_fix_sqrt_zero`

- `FIX_020` -- `si32_fix_q24_to_q16_f` SHALL convert Q24 to Q16 fixed-point.
  - `test_fix_q16_to_q24`, `test_fix_q8_to_q16`

- `FIX_021` -- `si32_fix_q16rad_to_deg_f` SHALL convert Q16 radians to integer degrees.
  - `test_fix_qconv`, `test_fix_sincos_q16`

- `FIX_022` -- `si32_fix_mul_q15_f` SHALL compute a Q15 multiply.
  - `test_fix_acos_out_of_range`, `test_fix_atan2_full_q16`, `test_fix_clamp_mag_negative`
  - `test_fix_deg_q16rad`, `test_fix_mul_q15_negative_saturation`, `test_fix_mul_q15_saturate_pos`
  - `test_fix_pow_domain`, `test_fix_rsqrt_domain`, `test_fix_tan_near_90`
  - `test_fix_wrap_unit_overflow`

- `FIX_023` -- `si32_fix_tanh_q16_f` SHALL compute the hyperbolic tangent in Q16 fixed-point.
  - `test_fix_cosh_overflow`, `test_fix_cosh_overflow_bv2`, `test_fix_cosh_q16_basic`
  - `test_fix_mac_q15`, `test_fix_sinh_overflow`, `test_fix_sinh_overflow_bv2`
  - `test_fix_tanh_q16_null`

- `FIX_024` -- `si32_fix_log10_q16_f` SHALL compute the base-10 logarithm in Q16 fixed-point.
  - `test_fix_ln_domain`, `test_fix_log10_q16_null`, `test_fix_log2_domain`
  - `test_fix_log2_q16_basic`, `test_fix_smooth_step_bounds`

- `FIX_025` -- `si32_fix_lerp_q16_f` SHALL compute linear interpolation in Q16 fixed-point.
  - `test_fix_hysteresis_q16_basic`, `test_fix_lerp_q16_clamp_t_neg`
  - `test_fix_lerp_q16_null_simple`, `test_fix_mac_q15`, `test_fix_mac_q15_neg_saturation`
  - `test_fix_mul_q15_positive_saturation`, `test_fix_mul_q15_saturation`, `test_fix_pow_domain`
  - `test_fix_rsqrt_negative`, `test_fix_rsqrt_zero`

- `FIX_026` -- `si32_fix_smooth_step_q16_f` SHALL compute smooth-step interpolation in Q16 fixed-point.
  - `test_fix_clamp_mag_paths`, `test_fix_clamp_q16_paths`, `test_fix_lerp_overflow_bv2`
  - `test_fix_lerp_q16_basic`, `test_fix_mac_q15`, `test_fix_rsqrt_negative`
  - `test_fix_smooth_step_q16_null`

- `FIX_027` -- `si32_fix_clamp_mag_q16_f` SHALL clamp the magnitude of a Q16 value.
  - `test_fix_clamp_domain`, `test_fix_clamp_mag_q16_null`, `test_fix_clamp_q16_basic`
  - `test_fix_clamp_q16_paths`, `test_fix_mac_q15`, `test_fix_normalize_zero`
  - `test_fix_smooth_step_bounds`, `test_fix_tanh_overflow`

- `FIX_028` -- `si32_fix_bilinear_q16_f` SHALL compute bilinear interpolation in Q16 fixed-point.
  - `test_fix_bilinear_q16_null`, `test_fix_clamp_mag_q16_basic`, `test_fix_lerp_overflow_bv2`
  - `test_fix_ln_coverage`, `test_fix_mac_q15`, `test_fix_smooth_step_bounds`
  - `test_fix_smooth_step_overflow`

- `FIX_029` -- `si32_fix_wrap_unit_q16_f` SHALL wrap a Q16 value to the unit interval [-65536, +65536).
  - `test_fix_bilinear_q16_basic`, `test_fix_clamp_domain`, `test_fix_clamp_mag_negative`
  - `test_fix_exp_q16_overflow_negative_extreme`, `test_fix_mac_q15`
  - `test_fix_pow_q16_overflow_negative_extreme`, `test_fix_slope_divzero`
  - `test_fix_slope_overflow`, `test_fix_wrap_unit_q16_null`

- `FIX_030` -- `si32_fix_q16_to_q24_f` SHALL convert Q16 to Q24 fixed-point.
  - `test_fix_negate_overflow`, `test_fix_q16_to_q8`, `test_fix_q8_to_q16`
  - `test_fix_qconv_overflow`, `test_fix_sincos_quadrant3`

- `FIX_031` -- `si32_fix_deg_to_q16rad_f` SHALL convert integer degrees to Q16 radians.
  - `test_fix_qconv`, `test_fix_sincos_q16`

- `FIX_032` -- `si32_fix_mac_q15_f` SHALL compute a Q15 multiply-accumulate.
  - `test_fix_deg_q16rad`, `test_fix_mul_q15_negative_saturation`
  - `test_fix_mul_q15_positive_saturation`, `test_fix_sqrt_q16`

- `FIX_033` -- `si32_fix_hysteresis_q16_f` SHALL implement a hysteresis comparator in Q16 fixed-point.
  - `test_fix_mac_q15`, `test_fix_slope_q16_basic`

- `FIX_034` -- `si32_fix_clamp_q16_f` SHALL clamp a Q16 value to a given range.
  - `test_fix_clamp_q16_null`, `test_fix_cosh_overflow`, `test_fix_mac_q15`
  - `test_fix_normalize_zero`, `test_fix_slope_overflow_bv2`, `test_fix_smooth_step_q16_basic`
  - `test_fix_tanh_overflow`

- `FIX_035` -- `si32_fix_sinh_q16_f` SHALL compute the hyperbolic sine in Q16 fixed-point.
  - `test_fix_bilinear_overflow`, `test_fix_mac_q15`, `test_fix_sinh_q16_null`
  - `test_fix_slope_overflow`, `test_fix_smooth_step_overflow`, `test_fix_wrap_unit`
  - `test_fix_wrap_unit_q16_basic`

- `FIX_036` -- `si32_fix_cosh_q16_f` SHALL compute the hyperbolic cosine in Q16 fixed-point.
  - `test_fix_bilinear_overflow`, `test_fix_cosh_q16_null`, `test_fix_mac_q15`
  - `test_fix_sinh_overflow`, `test_fix_sinh_overflow_bv2`, `test_fix_sinh_q16_basic`
  - `test_fix_wrap_unit`

### si32_fsm

**Test file:** `test_si32_fsm.c` -- **103 tests**

#### Requirement Coverage -- si32_fsm

- `FSM_001` -- Correct computation for valid inputs
  - `test_fsm_audit_step_deterministic`, `test_fsm_audit_step_differs_for_different_events`
  - `test_fsm_concurrent_count_all`, `test_fsm_concurrent_count_none`
  - `test_fsm_concurrent_count_some`, `test_fsm_concurrent_count_sparse_bits`
  - `test_fsm_cyclomatic_bound_basic`
  - `test_fsm_cyclomatic_bound_history_save_is_valid_event_reachable_mixed`
  - `test_fsm_debounce_pending_matches`, `test_fsm_debounce_threshold_reached`
  - `test_fsm_entry_debounce_commit`, `test_fsm_entry_debounce_match_complete`
  - `test_fsm_entry_debounce_step_confirms`
  - `test_fsm_entry_debounce_step_event_count_step_et_al_mixed`
  - `test_fsm_entry_debounce_step_pending_below`, `test_fsm_entry_debounce_step_same_state`
  - `test_fsm_entry_debounce_transition`, `test_fsm_entry_id_basic`
  - `test_fsm_entry_id_different_states`, `test_fsm_event_count_different_event`
  - `test_fsm_event_count_negative_threshold_always_trips`, `test_fsm_event_count_step_match`
  - `test_fsm_event_count_step_matching_event`, `test_fsm_event_count_step_non_matching`
  - `test_fsm_event_count_step_trips`, `test_fsm_event_count_tripped`
  - `test_fsm_force_safe_state_not_triggered`, `test_fsm_force_safe_state_triggered`
  - `test_fsm_history_restore_oor`, `test_fsm_history_restore_out_of_range`
  - `test_fsm_history_save_and_restore`, `test_fsm_is_valid_event_basic`
  - `test_fsm_is_valid_event_match`, `test_fsm_is_valid_event_same_state_wrong_event`
  - `test_fsm_is_valid_event_wrong_state`, `test_fsm_outgoing_count_state0`
  - `test_fsm_outgoing_count_state1`, `test_fsm_reachable_basic`, `test_fsm_reachable_connected`
  - `test_fsm_reachable_disconnected`, `test_fsm_reachable_from_state_too_large`
  - `test_fsm_reachable_negative_to_state_maps_bit31`, `test_fsm_reachable_not_reachable`
  - `test_fsm_reachable_out_of_bounds`, `test_fsm_safe_entry_allowed_all_met`
  - `test_fsm_safe_entry_allowed_not_met`, `test_fsm_safe_entry_not_allowed`
  - `test_fsm_state_timeout_different`, `test_fsm_state_timeout_reset`
  - `test_fsm_state_timeout_step_increments`, `test_fsm_state_timeout_step_trips`
  - `test_fsm_timeout_state_changed`, `test_fsm_timeout_tripped`, `test_fsm_transition_found`
  - `test_fsm_transition_negative_count_not_found_exact`, `test_fsm_transition_no_match`
  - `test_fsm_transition_not_found`

- `FSM_002` -- NULL pointer rejection
  - `test_fsm_audit_step_null`, `test_fsm_cyclomatic_bound_null`, `test_fsm_cyclomatic_null_result`
  - `test_fsm_dwell_null_ticks`, `test_fsm_dwell_null_tripped`
  - `test_fsm_entry_debounce_step_null_counter`, `test_fsm_entry_debounce_step_null_result`
  - `test_fsm_event_count_null_count`, `test_fsm_event_count_null_tripped`
  - `test_fsm_event_count_step_null_count`, `test_fsm_force_safe_state_null`
  - `test_fsm_hist_restore_null_history`, `test_fsm_hist_restore_null_result`
  - `test_fsm_hist_save_null_head`, `test_fsm_hist_save_null_history`
  - `test_fsm_history_restore_null`, `test_fsm_history_save_null_head`
  - `test_fsm_history_save_null_history`, `test_fsm_max_dwell_step_null_ticks`
  - `test_fsm_max_dwell_step_null_tripped`, `test_fsm_null_errors`, `test_fsm_outgoing_count_null`
  - `test_fsm_state_timeout_step_null_ticks`, `test_fsm_state_timeout_step_null_tripped`
  - `test_fsm_transition_null_action`, `test_fsm_transition_null_next`
  - `test_fsm_transition_null_table`

- `FSM_003` -- Overflow/error detection
  - `test_fsm_cyclomatic_neg_events`, `test_fsm_cyclomatic_neg_states`
  - `test_fsm_entry_debounce_zero_hold_commits_immediately`, `test_fsm_history_restore_zero_depth`
  - `test_fsm_is_valid_event_neg_count`, `test_fsm_max_dwell_zero_max_ticks_trips_immediately`
  - `test_fsm_outgoing_negative_count_returns_zero`, `test_fsm_reachable_neg_state_count`

- `FSM_004` -- Boundary value correctness
  - `test_fsm_entry_debounce_saturated`, `test_fsm_event_count_at_max`
  - `test_fsm_event_count_saturated`, `test_fsm_history_save_wrap_exact_head_slot`
  - `test_fsm_max_dwell_reset`, `test_fsm_max_dwell_saturated`, `test_fsm_max_dwell_state_change`
  - `test_fsm_max_dwell_step_same_state`, `test_fsm_max_dwell_step_state_change`
  - `test_fsm_max_dwell_step_trips`, `test_fsm_state_timeout_saturated`

#### Function-Level Requirement Coverage -- si32_fsm

- `FSM_005` -- `si32_fsm_force_safe_state_f` SHALL force a transition to known-safe state when trigger is SI32_TRUE.
  - `test_fsm_force_safe_state_null`, `test_fsm_is_valid_event_basic`
  - `test_fsm_max_dwell_step_same_state`, `test_fsm_max_dwell_step_state_change`
  - `test_fsm_max_dwell_step_trips`, `test_fsm_reachable_basic`

- `FSM_006` -- `si32_fsm_audit_step_f` SHALL update the FSM audit-trail hash with one (state, event, next) triple.
  - `test_fsm_audit_step_null`, `test_fsm_force_safe_state_not_triggered`
  - `test_fsm_force_safe_state_null`, `test_fsm_force_safe_state_triggered`

- `FSM_007` -- `si32_fsm_entry_debounce_step_f` SHALL hold the FSM in current state until a pending transition is stable for hold_ticks ticks.
  - `test_fsm_audit_step_deterministic`, `test_fsm_audit_step_differs_for_different_events`
  - `test_fsm_audit_step_null`, `test_fsm_debounce_pending_matches`
  - `test_fsm_entry_debounce_commit`, `test_fsm_entry_debounce_step_null_counter`
  - `test_fsm_entry_debounce_step_null_result`, `test_fsm_entry_debounce_step_same_state`
  - `test_fsm_hist_save_null_head`, `test_fsm_history_restore_oor`
  - `test_fsm_history_restore_zero_depth`, `test_fsm_is_valid_event_basic`
  - `test_fsm_is_valid_event_match`, `test_fsm_is_valid_event_wrong_state`
  - `test_fsm_max_dwell_reset`, `test_fsm_max_dwell_saturated`, `test_fsm_max_dwell_state_change`
  - `test_fsm_max_dwell_zero_max_ticks_trips_immediately`
  - `test_fsm_outgoing_negative_count_returns_zero`, `test_fsm_reachable_basic`

- `FSM_008` -- `si32_fsm_state_timeout_step_f` SHALL trip the tripped flag when the FSM remains in tracked_state for max_ticks ticks.
  - `test_fsm_entry_debounce_commit`, `test_fsm_entry_debounce_saturated`
  - `test_fsm_entry_debounce_step_confirms`, `test_fsm_entry_debounce_step_pending_below`
  - `test_fsm_entry_debounce_step_same_state`, `test_fsm_entry_debounce_transition`
  - `test_fsm_history_restore_out_of_range`, `test_fsm_is_valid_event_basic`
  - `test_fsm_max_dwell_reset`, `test_fsm_reachable_not_reachable`
  - `test_fsm_state_timeout_different`, `test_fsm_state_timeout_step_null_ticks`
  - `test_fsm_state_timeout_step_null_tripped`, `test_fsm_timeout_state_changed`

- `FSM_009` -- `si32_fsm_event_count_step_f` SHALL count target_event occurrences and trip at threshold.
  - `test_fsm_dwell_null_ticks`, `test_fsm_dwell_null_tripped`
  - `test_fsm_entry_debounce_match_complete`
  - `test_fsm_entry_debounce_zero_hold_commits_immediately`, `test_fsm_event_count_at_max`
  - `test_fsm_event_count_different_event`, `test_fsm_event_count_null_tripped`
  - `test_fsm_event_count_step_matching_event`, `test_fsm_event_count_step_null_count`
  - `test_fsm_is_valid_event_basic`, `test_fsm_max_dwell_state_change`
  - `test_fsm_max_dwell_zero_max_ticks_trips_immediately`, `test_fsm_state_timeout_different`
  - `test_fsm_state_timeout_saturated`, `test_fsm_state_timeout_step_increments`
  - `test_fsm_state_timeout_step_null_tripped`, `test_fsm_state_timeout_step_trips`
  - `test_fsm_timeout_state_changed`, `test_fsm_timeout_tripped`

- `FSM_010` -- `si32_fsm_safe_entry_allowed_f` SHALL return SI32_TRUE when all required_mask bits are set in condition_flags.
  - `test_fsm_event_count_saturated`, `test_fsm_event_count_step_matching_event`
  - `test_fsm_event_count_step_non_matching`, `test_fsm_event_count_step_trips`
  - `test_fsm_state_timeout_saturated`

- `FSM_011` -- `si32_fsm_reachable_f` SHALL return SI32_TRUE if to_state is directly reachable from from_state in the bitmask table.
  - `test_fsm_cyclomatic_bound_null`, `test_fsm_entry_debounce_match_complete`
  - `test_fsm_entry_debounce_zero_hold_commits_immediately`
  - `test_fsm_event_count_negative_threshold_always_trips`, `test_fsm_event_count_saturated`
  - `test_fsm_event_count_step_match`, `test_fsm_reachable_connected`
  - `test_fsm_reachable_from_state_too_large`, `test_fsm_reachable_neg_state_count`
  - `test_fsm_reachable_out_of_bounds`, `test_fsm_safe_entry_not_allowed`

- `FSM_012` -- `si32_fsm_history_save_f` SHALL push the current state onto the circular history log.
  - `test_fsm_entry_id_basic`, `test_fsm_entry_id_different_states`
  - `test_fsm_event_count_negative_threshold_always_trips`, `test_fsm_hist_restore_null_history`
  - `test_fsm_hist_restore_null_result`, `test_fsm_hist_save_null_history`
  - `test_fsm_history_save_null_history`, `test_fsm_is_valid_event_basic`
  - `test_fsm_reachable_negative_to_state_maps_bit31`, `test_fsm_safe_entry_allowed_not_met`

- `FSM_013` -- `si32_fsm_history_restore_f` SHALL retrieve the historical state from the circular history log.
  - `test_fsm_cyclomatic_neg_events`, `test_fsm_cyclomatic_null_result`
  - `test_fsm_entry_id_different_states`, `test_fsm_event_count_at_max`
  - `test_fsm_event_count_tripped`, `test_fsm_hist_restore_null_result`
  - `test_fsm_history_restore_oor`, `test_fsm_history_save_null_head`
  - `test_fsm_history_save_null_history`, `test_fsm_is_valid_event_basic`
  - `test_fsm_reachable_basic`, `test_fsm_reachable_from_state_too_large`
  - `test_fsm_reachable_not_reachable`

- `FSM_014` -- `si32_fsm_cyclomatic_bound_f` SHALL compute the McCabe complexity bound as state_count * event_count.
  - `test_fsm_concurrent_count_all`, `test_fsm_concurrent_count_some`
  - `test_fsm_concurrent_count_sparse_bits`, `test_fsm_cyclomatic_neg_events`
  - `test_fsm_cyclomatic_neg_states`, `test_fsm_event_count_null_count`
  - `test_fsm_event_count_null_tripped`

- `FSM_016` -- `si32_fsm_entry_id_f` SHALL compute the packed entry ID as state * 1000 + entry_count.
  - `test_fsm_event_count_step_trips`, `test_fsm_safe_entry_allowed_all_met`
  - `test_fsm_safe_entry_allowed_not_met`

- `FSM_019` -- `si32_fsm_concurrent_count_f` SHALL return the popcount of active_mask (number of active parallel regions).
  - `test_fsm_concurrent_count_none`, `test_fsm_concurrent_count_some`
  - `test_fsm_history_restore_null`, `test_fsm_history_save_and_restore`
  - `test_fsm_history_save_null_head`

### si32_geometry

**Test file:** `test_si32_geometry.c` -- **194 tests**

#### Requirement Coverage -- si32_geometry

- `GEO_001` -- Correct computation for valid inputs
  - `test_geo_aabb_union_basic`, `test_geo_bbox_line_clip`, `test_geo_circumradius_sq_basic`
  - `test_geo_circumradius_sq_line_intersection_q16_et_al_mixed`, `test_geo_clip_bottom`
  - `test_geo_clip_c0_nonzero`, `test_geo_clip_cohen_sutherland_bottom`
  - `test_geo_clip_cohen_sutherland_crossing`, `test_geo_clip_cohen_sutherland_inside`
  - `test_geo_clip_cohen_sutherland_left`, `test_geo_clip_cohen_sutherland_outside`
  - `test_geo_clip_cohen_sutherland_partial_clip`, `test_geo_clip_cohen_sutherland_right`
  - `test_geo_clip_cohen_sutherland_top`, `test_geo_clip_cs_bottom`, `test_geo_clip_cs_horizontal`
  - `test_geo_clip_cs_left`, `test_geo_clip_cs_outside`, `test_geo_clip_cs_right`
  - `test_geo_clip_cs_top`, `test_geo_clip_cs_vertical`, `test_geo_clip_fully_inside`
  - `test_geo_clip_fully_outside`, `test_geo_clip_left`, `test_geo_clip_right`
  - `test_geo_clip_segment_basic`, `test_geo_clip_segment_bottom`, `test_geo_clip_segment_coverage`
  - `test_geo_clip_segment_left`, `test_geo_clip_segment_loop_exhaustion_path`
  - `test_geo_clip_segment_partial_bottom`, `test_geo_clip_segment_partial_left`
  - `test_geo_clip_segment_partial_right`, `test_geo_clip_segment_partial_top`
  - `test_geo_clip_segment_right`, `test_geo_clip_segment_top`
  - `test_geo_clip_segment_trivial_reject`, `test_geo_clip_segment_visible`, `test_geo_clip_top`
  - `test_geo_clip_trivial_accept`, `test_geo_clip_trivially_rejected`, `test_geo_cohen_clip_bottom`
  - `test_geo_cohen_clip_left`, `test_geo_cohen_clip_right`, `test_geo_cohen_clip_top`
  - `test_geo_cohen_inside`, `test_geo_cohen_sutherland_ellipse_contains_q16_et_al_mixed`
  - `test_geo_convex_polygon`, `test_geo_convex_polygon_collinear`
  - `test_geo_convex_polygon_contains_basic`, `test_geo_convex_polygon_contains_inside`
  - `test_geo_convex_polygon_contains_outside`
  - `test_geo_convex_polygon_contains_segment_sq_et_al_mixed`
  - `test_geo_convex_polygon_not_contains`, `test_geo_convex_polygon_outside`
  - `test_geo_distance_point_segment_before`, `test_geo_distance_point_segment_beyond`
  - `test_geo_distance_point_segment_sq_basic`, `test_geo_distance_seg_coverage`
  - `test_geo_ellipse_contains_q16_basic`, `test_geo_is_convex_collinear`
  - `test_geo_is_convex_polygon_basic`, `test_geo_is_convex_polygon_concave`
  - `test_geo_is_convex_polygon_nonconvex`, `test_geo_line_intersection_q16_basic`
  - `test_geo_on_segment_true`, `test_geo_point_in_polygon_basic`
  - `test_geo_point_on_segment_collinear_above_vertical`
  - `test_geo_point_on_segment_collinear_below_vertical`
  - `test_geo_point_on_segment_collinear_left_outside`, `test_geo_point_on_segment_false`
  - `test_geo_point_on_segment_false_bv2`, `test_geo_point_on_segment_off`
  - `test_geo_point_on_segment_on`, `test_geo_point_on_segment_outside`
  - `test_geo_point_on_segment_true`, `test_geo_point_on_segment_true_bv2`
  - `test_geo_point_on_segment_yes`, `test_geo_polygon_area2`, `test_geo_polygon_area2_cw`
  - `test_geo_polygon_area2_triangle`, `test_geo_polygon_bbox_basic`
  - `test_geo_polygon_bbox_multi_vertex`, `test_geo_polygon_bbox_ordering`
  - `test_geo_polygon_bbox_varied`, `test_geo_polygon_centroid_degenerate`
  - `test_geo_polygon_centroid_q16_basic`, `test_geo_polygon_coverage`, `test_geo_polygon_errors`
  - `test_geo_polygon_winding_basic`, `test_geo_polygon_winding_cw`, `test_geo_polyline_length`
  - `test_geo_polyline_length_long`, `test_geo_polyline_length_normal`
  - `test_geo_polyline_length_q16_basic`, `test_geo_polyline_length_q16_unit_segment`
  - `test_geo_polyline_length_single`, `test_geo_project_before_segment`
  - `test_geo_project_before_start`, `test_geo_project_beyond_segment`
  - `test_geo_project_circumradius`, `test_geo_project_point_beyond_end`
  - `test_geo_project_point_degenerate`, `test_geo_project_point_line_q16_basic`
  - `test_geo_project_point_segment_q16_basic`, `test_geo_project_seg_coverage`
  - `test_geo_rect_area_basic`, `test_geo_rect_area_inverted`, `test_geo_rect_contains_basic`
  - `test_geo_rect_contains_false_right`, `test_geo_rect_contains_inside`
  - `test_geo_rect_contains_outside`, `test_geo_rect_contains_outside_bottom`
  - `test_geo_rect_contains_outside_left`, `test_geo_rect_contains_outside_x`
  - `test_geo_rect_contains_outside_y`, `test_geo_rect_contains_short_circuit_paths`
  - `test_geo_rect_intersect_no_overlap`, `test_geo_rect_intersect_overlap`
  - `test_geo_segment_intersect_axis_aligned_cross`
  - `test_geo_segment_intersect_axis_aligned_cross_reversed`
  - `test_geo_segment_intersect_b0_on_line_strict_false`, `test_geo_segment_intersect_collinear`
  - `test_geo_segment_intersect_cross`, `test_geo_segment_intersect_cross_reversed_orientation`
  - `test_geo_segment_intersect_crossing`, `test_geo_segment_intersect_crossing_bv2`
  - `test_geo_segment_intersect_false`, `test_geo_segment_intersect_no_cross`
  - `test_geo_segment_intersect_parallel`, `test_geo_segment_intersect_parallel_bv2`
  - `test_geo_segment_intersect_reverse`
  - `test_geo_segment_intersect_touching_endpoint_strict_false`, `test_geo_segment_intersect_true`
  - `test_geo_segment_intersection_q16_basic`, `test_geo_segment_parallel`
  - `test_geo_segments_actually_cross`, `test_geo_segments_intersect`
  - `test_geo_triangle_area2_basic`, `test_geo_winding_centroid`

- `GEO_002` -- NULL pointer rejection
  - `test_geo_aabb_union_null`, `test_geo_aabb_union_null_bv2`, `test_geo_aabb_union_null_rh`
  - `test_geo_aabb_union_null_rw`, `test_geo_aabb_union_null_rx`, `test_geo_aabb_union_null_ry_only`
  - `test_geo_clip_cohen_sutherland_null_out1`, `test_geo_convex_polygon_contains_null_result`
  - `test_geo_polygon_area2_null_result`, `test_geo_polygon_area2_null_verts`
  - `test_geo_polygon_bbox_null_max_x`, `test_geo_polygon_bbox_null_max_y`
  - `test_geo_polygon_bbox_null_min_x`, `test_geo_polygon_bbox_null_min_y`
  - `test_geo_polygon_bbox_null_result`, `test_geo_polygon_centroid_null_result`
  - `test_geo_polygon_winding_null_result`, `test_geo_rect_area_null`
  - `test_geo_rect_intersect_null`, `test_geo_rect_intersect_null_bv2`
  - `test_geo_rect_intersect_null_rh`, `test_geo_rect_intersect_null_rw`
  - `test_geo_rect_intersect_null_rx`, `test_geo_rect_intersect_null_ry`
  - `test_geo_segment_intersect_null`, `test_geo_triangle_area2_null`

- `GEO_003` -- Overflow/error detection
  - `test_geo_circumradius_sq_segment_sq_et_al_overflow`, `test_geo_ellipse_contains_ry_zero`
  - `test_geo_error_paths`, `test_geo_polygon_area2_overflow`, `test_geo_polygon_area2_overflow_neg`
  - `test_geo_polygon_winding_overflow_maps_to_domain`
  - `test_geo_polyline_length_zero_segment_and_large_delta`, `test_geo_project_zero_length`
  - `test_geo_rect_area_edge_inverted_returns_zero_exact`
  - `test_geo_segment_intersect_d3_neg_d4_zero_strict_false`
  - `test_geo_segment_intersect_d3_pos_d4_zero_strict_false`, `test_geo_triangle_area2_overflow`

- `GEO_004` -- Boundary value correctness
  - `test_geo_aabb_union_edge_exact_values`, `test_geo_clip_bottom_edge`, `test_geo_clip_left_edge`
  - `test_geo_clip_right_edge`, `test_geo_clip_top_edge`
  - `test_geo_convex_polygon_contains_edge_point_true_exact`
  - `test_geo_distance_point_segment_clamp_after`, `test_geo_distance_point_segment_clamp_before`
  - `test_geo_distance_point_segment_sq_edge_degenerate_exact`, `test_geo_edge_paths`
  - `test_geo_line_intersection_q16_edge_exact_center`
  - `test_geo_project_point_line_q16_edge_before_start_exact`
  - `test_geo_project_point_segment_q16_edge_degenerate_exact`, `test_geo_rect_contains_edge_x`
  - `test_geo_rect_contains_edge_y`, `test_geo_rect_contains_on_edge`

#### Function-Level Requirement Coverage -- si32_geometry

- `GEO_005` -- `si32_geo_rect_intersect_f` SHALL compute the intersection rectangle of two axis-aligned rectangles.
  - `test_geo_clip_c0_nonzero`, `test_geo_convex_polygon_contains_inside`
  - `test_geo_convex_polygon_contains_outside`, `test_geo_distance_point_segment_before`
  - `test_geo_polygon_area2_null_result`, `test_geo_polygon_area2_overflow_neg`
  - `test_geo_polygon_area2_triangle`, `test_geo_polygon_bbox_varied`
  - `test_geo_rect_intersect_null`, `test_geo_rect_intersect_null_rx`
  - `test_geo_rect_intersect_overlap`, `test_geo_segment_intersect_cross`
  - `test_geo_segment_intersect_no_cross`

- `GEO_006` -- `si32_geo_aabb_union_f` SHALL compute the bounding-box union of two axis-aligned rectangles.
  - `test_geo_aabb_union_null`, `test_geo_aabb_union_null_rx`
  - `test_geo_convex_polygon_contains_outside`
  - `test_geo_distance_point_segment_sq_edge_degenerate_exact`, `test_geo_point_on_segment_false`
  - `test_geo_point_on_segment_true`, `test_geo_polygon_bbox_varied`
  - `test_geo_rect_area_edge_inverted_returns_zero_exact`, `test_geo_rect_intersect_null_bv2`
  - `test_geo_rect_intersect_null_rh`, `test_geo_rect_intersect_null_rw`
  - `test_geo_rect_intersect_null_rx`, `test_geo_rect_intersect_null_ry`
  - `test_geo_segment_intersect_no_cross`

- `GEO_007` -- `si32_geo_project_point_segment_q16_f` SHALL project a point onto the closest position on a line segment in Q16.
  - `test_geo_clip_segment_bottom`, `test_geo_clip_segment_loop_exhaustion_path`
  - `test_geo_clip_segment_right`, `test_geo_line_intersection_q16_edge_exact_center`
  - `test_geo_polygon_bbox_ordering`, `test_geo_polyline_length_q16_unit_segment`
  - `test_geo_project_beyond_segment`, `test_geo_project_point_line_q16_basic`
  - `test_geo_segment_intersect_reverse`, `test_geo_segment_intersection_q16_basic`

- `GEO_008` -- `si32_geo_distance_point_segment_sq_f` SHALL compute the squared distance from a point to a line segment.
  - `test_geo_clip_segment_basic`, `test_geo_clip_segment_bottom`
  - `test_geo_convex_polygon_contains_basic`, `test_geo_distance_point_segment_beyond`
  - `test_geo_distance_point_segment_clamp_before`
  - `test_geo_line_intersection_q16_edge_exact_center`, `test_geo_project_before_segment`
  - `test_geo_project_beyond_segment`, `test_geo_project_point_beyond_end`
  - `test_geo_project_point_segment_q16_basic`
  - `test_geo_project_point_segment_q16_edge_degenerate_exact`
  - `test_geo_segment_intersection_q16_basic`

- `GEO_009` -- `si32_geo_is_convex_polygon_f` SHALL return SI32_TRUE when all vertex-triple cross products share the same sign.
  - `test_geo_clip_left_edge`, `test_geo_clip_trivially_rejected`
  - `test_geo_convex_polygon_contains_basic`, `test_geo_convex_polygon_contains_null_result`
  - `test_geo_distance_point_segment_sq_basic`, `test_geo_polygon_bbox_null_result`
  - `test_geo_polygon_errors`, `test_geo_polyline_length_normal`, `test_geo_polyline_length_single`
  - `test_geo_segment_parallel`

- `GEO_010` -- `si32_geo_polygon_winding_f` SHALL determine the winding direction of a polygon via area sign.
  - `test_geo_convex_polygon`, `test_geo_point_on_segment_collinear_above_vertical`
  - `test_geo_point_on_segment_collinear_below_vertical`, `test_geo_point_on_segment_false_bv2`
  - `test_geo_point_on_segment_true_bv2`, `test_geo_polygon_area2_cw`
  - `test_geo_polygon_area2_overflow`, `test_geo_polygon_bbox_basic`
  - `test_geo_polygon_centroid_q16_basic`, `test_geo_polygon_errors`

- `GEO_011` -- `si32_geo_polygon_centroid_q16_f` SHALL compute the polygon centroid in Q16 coordinates.
  - `test_geo_convex_polygon`, `test_geo_distance_point_segment_clamp_after`
  - `test_geo_distance_point_segment_clamp_before`, `test_geo_point_in_polygon_basic`
  - `test_geo_polygon_area2_cw`, `test_geo_polygon_bbox_basic`, `test_geo_polygon_errors`
  - `test_geo_polygon_winding_null_result`

- `GEO_012` -- `si32_geo_polygon_bbox_f` SHALL compute the axis-aligned bounding box of a polygon.
  - `test_geo_aabb_union_null_rh`, `test_geo_aabb_union_null_rw`, `test_geo_aabb_union_null_rx`
  - `test_geo_convex_polygon`, `test_geo_distance_point_segment_before`
  - `test_geo_distance_point_segment_beyond`, `test_geo_distance_point_segment_clamp_after`
  - `test_geo_line_intersection_q16_basic`, `test_geo_point_in_polygon_basic`
  - `test_geo_point_on_segment_false_bv2`, `test_geo_polygon_bbox_null_min_x`
  - `test_geo_polygon_bbox_null_min_y`, `test_geo_polygon_centroid_degenerate`
  - `test_geo_polygon_centroid_null_result`, `test_geo_polygon_winding_cw`
  - `test_geo_polygon_winding_null_result`, `test_geo_rect_intersect_null_rw`
  - `test_geo_winding_centroid`

- `GEO_013` -- `si32_geo_line_intersection_q16_f` SHALL compute the intersection point of two infinite lines in Q16.
  - `test_geo_clip_segment_loop_exhaustion_path`, `test_geo_distance_point_segment_sq_basic`
  - `test_geo_is_convex_polygon_basic`, `test_geo_rect_contains_short_circuit_paths`
  - `test_geo_winding_centroid`

- `GEO_014` -- `si32_geo_convex_polygon_contains_f` SHALL test whether a point lies inside a convex polygon using half-plane tests.
  - `test_geo_aabb_union_edge_exact_values`, `test_geo_circumradius_sq_basic`
  - `test_geo_clip_segment_basic`, `test_geo_convex_polygon_contains_inside`
  - `test_geo_convex_polygon_outside`, `test_geo_is_convex_collinear`
  - `test_geo_polygon_bbox_null_max_y`, `test_geo_polygon_bbox_null_min_x`
  - `test_geo_polygon_bbox_null_result`, `test_geo_polygon_centroid_null_result`
  - `test_geo_polyline_length_normal`, `test_geo_rect_area_edge_inverted_returns_zero_exact`
  - `test_geo_rect_contains_edge_x`, `test_geo_rect_contains_edge_y`, `test_geo_segment_parallel`

- `GEO_015` -- `si32_geo_project_point_line_q16_f` SHALL project a point onto an infinite line in Q16.
  - `test_geo_aabb_union_edge_exact_values`, `test_geo_clip_trivially_rejected`
  - `test_geo_convex_polygon_contains_edge_point_true_exact`, `test_geo_is_convex_polygon_nonconvex`
  - `test_geo_polygon_bbox_multi_vertex`, `test_geo_polygon_winding_cw`
  - `test_geo_polyline_length_q16_basic`, `test_geo_polyline_length_q16_unit_segment`
  - `test_geo_project_zero_length`, `test_geo_winding_centroid`

- `GEO_016` -- `si32_geo_polyline_length_q16_f` SHALL compute the total polyline length in Q16 using integer square root.
  - `test_geo_aabb_union_null_bv2`, `test_geo_ellipse_contains_ry_zero`
  - `test_geo_point_on_segment_collinear_above_vertical`, `test_geo_polygon_bbox_multi_vertex`
  - `test_geo_polygon_centroid_q16_basic`, `test_geo_polygon_winding_basic`
  - `test_geo_polygon_winding_overflow_maps_to_domain`, `test_geo_polyline_length_q16_basic`
  - `test_geo_polyline_length_single`, `test_geo_project_point_degenerate`
  - `test_geo_rect_area_inverted`, `test_geo_rect_intersect_null_bv2`

- `GEO_017` -- `si32_geo_rect_contains_f` SHALL return SI32_TRUE when px >= x && px < x+w && py >= y && py < y+h.
  - `test_geo_aabb_union_basic`, `test_geo_aabb_union_null`, `test_geo_clip_cs_outside`
  - `test_geo_clip_cs_vertical`, `test_geo_cohen_clip_left`, `test_geo_cohen_clip_right`
  - `test_geo_on_segment_true`, `test_geo_polygon_area2`
  - `test_geo_polygon_winding_overflow_maps_to_domain`
  - `test_geo_polyline_length_zero_segment_and_large_delta`, `test_geo_rect_contains_edge_x`
  - `test_geo_rect_contains_inside`, `test_geo_rect_contains_outside`
  - `test_geo_rect_contains_outside_left`, `test_geo_rect_contains_outside_x`
  - `test_geo_rect_contains_outside_y`, `test_geo_segment_intersect_false`
  - `test_geo_segment_intersect_true`

- `GEO_018` -- `si32_geo_clip_segment_cohen_sutherland_f` SHALL clip a segment to an axis-aligned rectangle using Cohen-Sutherland.
  - `test_geo_aabb_union_null_bv2`, `test_geo_circumradius_sq_basic`, `test_geo_clip_bottom`
  - `test_geo_clip_bottom_edge`, `test_geo_clip_cohen_sutherland_bottom`
  - `test_geo_clip_cohen_sutherland_crossing`, `test_geo_clip_cohen_sutherland_inside`
  - `test_geo_clip_cohen_sutherland_null_out1`, `test_geo_clip_cohen_sutherland_right`
  - `test_geo_clip_cohen_sutherland_top`, `test_geo_clip_cs_bottom`, `test_geo_clip_cs_horizontal`
  - `test_geo_clip_cs_left`, `test_geo_clip_cs_right`, `test_geo_clip_cs_top`
  - `test_geo_clip_cs_vertical`, `test_geo_clip_fully_inside`, `test_geo_clip_fully_outside`
  - `test_geo_clip_left`, `test_geo_clip_left_edge`, `test_geo_clip_right`
  - `test_geo_clip_right_edge`, `test_geo_clip_segment_left`, `test_geo_clip_segment_partial_bottom`
  - `test_geo_clip_segment_partial_right`, `test_geo_clip_segment_partial_top`
  - `test_geo_clip_segment_right`, `test_geo_clip_segment_top`
  - `test_geo_clip_segment_trivial_reject`, `test_geo_clip_segment_visible`, `test_geo_clip_top`
  - `test_geo_clip_top_edge`, `test_geo_clip_trivial_accept`, `test_geo_cohen_clip_bottom`
  - `test_geo_cohen_clip_right`, `test_geo_cohen_clip_top`, `test_geo_cohen_inside`
  - `test_geo_convex_polygon_collinear`, `test_geo_convex_polygon_contains_null_result`
  - `test_geo_convex_polygon_not_contains`, `test_geo_convex_polygon_outside`
  - `test_geo_is_convex_polygon_concave`, `test_geo_point_on_segment_outside`
  - `test_geo_polygon_bbox_null_max_y`, `test_geo_polyline_length`
  - `test_geo_polyline_length_zero_segment_and_large_delta`, `test_geo_project_before_start`
  - `test_geo_project_zero_length`, `test_geo_rect_contains_on_edge`
  - `test_geo_rect_contains_outside_bottom`, `test_geo_rect_contains_outside_left`
  - `test_geo_rect_contains_outside_y`, `test_geo_rect_contains_short_circuit_paths`
  - `test_geo_segment_intersect_collinear`, `test_geo_segment_intersect_crossing_bv2`
  - `test_geo_segments_intersect`, `test_geo_winding_centroid`

- `GEO_019` -- `si32_geo_triangle_area2_f` SHALL compute twice the signed area of a triangle.
  - `test_geo_polyline_length_long`, `test_geo_rect_area_inverted`
  - `test_geo_rect_intersect_no_overlap`, `test_geo_rect_intersect_overlap`
  - `test_geo_triangle_area2_null`

- `GEO_020` -- `si32_geo_point_on_segment_f` SHALL return SI32_TRUE when point p is collinear with and between a and b.
  - `test_geo_clip_cohen_sutherland_inside`, `test_geo_clip_cohen_sutherland_left`
  - `test_geo_clip_cohen_sutherland_outside`, `test_geo_clip_segment_partial_left`
  - `test_geo_clip_segment_partial_right`, `test_geo_point_on_segment_collinear_below_vertical`
  - `test_geo_point_on_segment_collinear_left_outside`, `test_geo_point_on_segment_on`
  - `test_geo_point_on_segment_true`, `test_geo_point_on_segment_true_bv2`
  - `test_geo_point_on_segment_yes`, `test_geo_polyline_length_long`, `test_geo_rect_area_basic`
  - `test_geo_rect_area_null`, `test_geo_segment_intersect_d3_neg_d4_zero_strict_false`
  - `test_geo_segment_intersect_d3_pos_d4_zero_strict_false`, `test_geo_segments_actually_cross`
  - `test_geo_triangle_area2_overflow`

- `GEO_021` -- `si32_geo_ellipse_contains_q16_f` SHALL return SI32_TRUE when a point lies inside or on the boundary of an axis-aligned ellipse.
  - `test_geo_aabb_union_basic`, `test_geo_clip_cohen_sutherland_null_out1`
  - `test_geo_clip_cohen_sutherland_partial_clip`, `test_geo_rect_contains_basic`

- `GEO_022` -- `si32_geo_rect_area_f` SHALL compute the area of an axis-aligned rectangle, returning SI32_ERROR_OVERFLOW if the result exceeds INT32_MAX.
  - `test_geo_clip_cohen_sutherland_partial_clip`
  - `test_geo_distance_point_segment_sq_edge_degenerate_exact`, `test_geo_ellipse_contains_ry_zero`
  - `test_geo_project_point_segment_q16_edge_degenerate_exact`, `test_geo_rect_area_null`
  - `test_geo_triangle_area2_basic`, `test_geo_triangle_area2_null`

- `GEO_023` -- `si32_geo_circumradius_sq_f` SHALL compute 4 * R^2 of the circumscribed circle of a triangle.
  - `test_geo_rect_contains_basic`, `test_geo_winding_centroid`

### si32_graphics

**Test file:** `test_si32_graphics.c` -- **124 tests**

#### Requirement Coverage -- si32_graphics

- `GFX_001` -- Correct computation for valid inputs
  - `test_gfx_additive_blend_basic`
  - `test_gfx_additive_blend_bresenham_step_dither_quantize_fog_linear_q16_mixed`
  - `test_gfx_additive_blend_green`, `test_gfx_additive_blend_high`, `test_gfx_alpha_blend`
  - `test_gfx_alpha_blend_opaque`, `test_gfx_alpha_blend_transparent`, `test_gfx_argb_channel_alpha`
  - `test_gfx_argb_channel_out_of_range`, `test_gfx_argb_channel_red`, `test_gfx_argb_coverage`
  - `test_gfx_argb_pack_opaque_red`, `test_gfx_argb_pack_transparent`, `test_gfx_argb_pack_white`
  - `test_gfx_argb_to_luma_black`, `test_gfx_argb_to_luma_white`, `test_gfx_argb_to_rgb565_basic`
  - `test_gfx_barycentric_basic`, `test_gfx_barycentric_collinear`
  - `test_gfx_barycentric_degenerate`, `test_gfx_bayer4_threshold_origin`
  - `test_gfx_bayer4_threshold_range`, `test_gfx_bresenham_both_step`
  - `test_gfx_bresenham_no_y_step`, `test_gfx_bresenham_step_basic`
  - `test_gfx_bresenham_step_dither_quantize_et_al_mixed`, `test_gfx_bresenham_step_dy`
  - `test_gfx_bresenham_step_y_false`, `test_gfx_bresenham_step_y_true`
  - `test_gfx_cohen_sutherland_code_basic`, `test_gfx_color_dist_sq_different`
  - `test_gfx_color_dist_sq_same`, `test_gfx_color_grayscale_basic`, `test_gfx_color_invert_basic`
  - `test_gfx_color_lerp_full`, `test_gfx_color_lerp_mid`, `test_gfx_color_lerp_t0`
  - `test_gfx_color_lerp_t256`, `test_gfx_color_multiply`, `test_gfx_color_multiply_basic`
  - `test_gfx_dither_coverage`, `test_gfx_dither_quantize`, `test_gfx_dither_quantize_basic`
  - `test_gfx_edgeunction_basic`, `test_gfx_ellipse_region_not_1`, `test_gfx_fog_close`
  - `test_gfx_fog_far`, `test_gfx_fog_linear_q16_basic`, `test_gfx_gamma_decode_basic`
  - `test_gfx_gamma_encode`, `test_gfx_gamma_encode_basic`, `test_gfx_midpoint_circle_d_pos`
  - `test_gfx_midpoint_circle_step_basic`, `test_gfx_midpoint_ellipse_region1`
  - `test_gfx_midpoint_ellipse_region2`, `test_gfx_midpoint_ellipse_step_basic`
  - `test_gfx_misc_coverage`, `test_gfx_persp_divide_q16_basic`, `test_gfx_point_in_triangle_basic`
  - `test_gfx_point_in_triangle_e2_false`, `test_gfx_point_in_triangle_outside`
  - `test_gfx_point_outside_triangle`, `test_gfx_premultiply_alpha_opaque`
  - `test_gfx_premultiply_alpha_transparent`, `test_gfx_rgb565_pack_black`
  - `test_gfx_rgb565_to_argb_basic`, `test_gfx_rgb565_unpack_white`, `test_gfx_rotate2d_q16_basic`
  - `test_gfx_scanline_interp_step_basic`, `test_gfx_viewport_transform_center`
  - `test_gfx_viewport_transform_negative_rounding`, `test_gfx_zbuffer_test_update_basic`

- `GFX_002` -- NULL pointer rejection
  - `test_gfx_argb_channel_null`, `test_gfx_barycentric_null`, `test_gfx_barycentric_null_bv2`
  - `test_gfx_barycentric_null_v`, `test_gfx_barycentric_null_w`, `test_gfx_bresenham_null`
  - `test_gfx_bresenham_step_null_step_y`, `test_gfx_dither_quantize_null`
  - `test_gfx_fog_linear_q16_null`, `test_gfx_midpoint_circle_null`
  - `test_gfx_midpoint_circle_null_d`, `test_gfx_midpoint_circle_null_yo`
  - `test_gfx_midpoint_circle_step_null`, `test_gfx_midpoint_ellipse_null`
  - `test_gfx_midpoint_ellipse_null_re`, `test_gfx_midpoint_ellipse_null_ry`
  - `test_gfx_midpoint_ellipse_step_null`, `test_gfx_null_errors`, `test_gfx_persp_divide_q16_null`
  - `test_gfx_rgb565_null_b`, `test_gfx_rgb565_null_g`, `test_gfx_rgb565_null_r`
  - `test_gfx_rgb565_unpack_null`, `test_gfx_rgb565_unpack_null_bv2`
  - `test_gfx_rgb565_unpack_null_g`, `test_gfx_rgb565_unpack_null_r`, `test_gfx_rotate2d_null_yo`
  - `test_gfx_rotate2d_q16_null`, `test_gfx_scanline_interp_step_null`
  - `test_gfx_viewport_transform_null`

- `GFX_003` -- Overflow/error detection
  - `test_gfx_additive_blend_bresenham_step_dither_quantize_fog_linear_q16_overflow`
  - `test_gfx_additive_blend_overflow`, `test_gfx_argb_channel_invalid`, `test_gfx_argb_channel_neg`
  - `test_gfx_color_lerp_zero`, `test_gfx_fog_linear_div_zero`, `test_gfx_gamma_encode_zero`
  - `test_gfx_midpoint_circle_d_neg`

- `GFX_004` -- Boundary value correctness
  - `test_gfx_additive_blend_saturate`, `test_gfx_argb_to_rgb565_edge_white_exact`
  - `test_gfx_barycentric_edge_exact_weights`, `test_gfx_bresenham_step_edge_new_err_exact`
  - `test_gfx_color_grayscale_edge_weighted_exact`, `test_gfx_dither_quantize_edge_clamp_high_exact`
  - `test_gfx_fog_linear_q16_edge_exact_values`, `test_gfx_gamma_encode_max`
  - `test_gfx_rgb565_pack_max`, `test_gfx_rgb565_to_argb_edge_f81f_exact`
  - `test_gfx_viewport_transform_edge_bounds_exact`
  - `test_gfx_zbuffer_test_update_edge_exact_sequence`, `test_graphics_fog_clamp`
  - `test_graphics_quantize_clamp`

#### Function-Level Requirement Coverage -- si32_graphics

- `GFX_005` -- `si32_gfx_barycentric_f` SHALL compute barycentric weights (u, v, w) of a point relative to triangle ABC.
  - `test_gfx_barycentric_null`, `test_gfx_barycentric_null_v`, `test_gfx_bresenham_no_y_step`
  - `test_gfx_bresenham_step_edge_new_err_exact`, `test_gfx_dither_quantize_edge_clamp_high_exact`
  - `test_gfx_edgeunction_basic`, `test_gfx_ellipse_region_not_1`, `test_gfx_midpoint_circle_d_neg`
  - `test_gfx_midpoint_ellipse_null`, `test_gfx_midpoint_ellipse_null_re`
  - `test_gfx_midpoint_ellipse_null_ry`, `test_gfx_midpoint_ellipse_region1`
  - `test_gfx_midpoint_ellipse_region2`, `test_gfx_midpoint_ellipse_step_basic`

- `GFX_006` -- `si32_gfx_point_in_triangle_f` SHALL return SI32_TRUE when point P is inside or on the edge of triangle ABC.
  - `test_gfx_barycentric_basic`, `test_gfx_barycentric_null`, `test_gfx_barycentric_null_v`
  - `test_gfx_barycentric_null_w`, `test_gfx_point_in_triangle_outside`
  - `test_gfx_point_outside_triangle`, `test_gfx_rotate2d_null_yo`

- `GFX_007` -- `si32_gfx_rotate2d_q16_f` SHALL rotate a 2D point by an angle given as (sin, cos) in Q16.
  - `test_gfx_barycentric_null_w`, `test_gfx_persp_divide_q16_basic`
  - `test_gfx_persp_divide_q16_null`, `test_gfx_point_in_triangle_outside`
  - `test_gfx_rotate2d_q16_null`

- `GFX_008` -- `si32_gfx_persp_divide_q16_f` SHALL compute (x << 16) / w, returning SI32_ERROR_DIVIDE_BY_ZERO when w == 0.
  - `test_gfx_barycentric_basic`, `test_gfx_persp_divide_q16_null`
  - `test_gfx_point_in_triangle_basic`

- `GFX_009` -- `si32_gfx_fog_linear_q16_f` SHALL compute a linear fog factor clamped to [0, 65536] in Q16.
  - `test_gfx_barycentric_null_bv2`, `test_gfx_color_grayscale_edge_weighted_exact`
  - `test_gfx_color_multiply`, `test_gfx_fog_close`, `test_gfx_fog_linear_q16_null`
  - `test_gfx_midpoint_ellipse_null`, `test_gfx_rgb565_unpack_null_g`
  - `test_gfx_viewport_transform_center`, `test_gfx_viewport_transform_edge_bounds_exact`
  - `test_gfx_viewport_transform_negative_rounding`

- `GFX_010` -- `si32_gfx_viewport_transform_f` SHALL map NDC Q16 coordinates to pixel coordinates.
  - `test_gfx_bayer4_threshold_origin`, `test_gfx_bayer4_threshold_range`
  - `test_gfx_color_grayscale_edge_weighted_exact`, `test_gfx_rgb565_to_argb_edge_f81f_exact`
  - `test_gfx_viewport_transform_center`, `test_gfx_viewport_transform_null`

- `GFX_011` -- `si32_gfx_dither_quantize_f` SHALL quantize a value to the nearest level and return the rounding error.
  - `test_gfx_alpha_blend`, `test_gfx_bresenham_step_basic`, `test_gfx_color_lerp_mid`
  - `test_gfx_dither_quantize_null`, `test_gfx_fog_linear_q16_edge_exact_values`
  - `test_gfx_rotate2d_q16_basic`, `test_gfx_rotate2d_q16_null`
  - `test_gfx_viewport_transform_edge_bounds_exact`, `test_graphics_fog_clamp`

- `GFX_012` -- `si32_gfx_scanline_interp_step_f` SHALL compute the per-pixel Q16 step for linear attribute interpolation across a scanline.
  - `test_gfx_dither_quantize_basic`, `test_gfx_dither_quantize_null`
  - `test_gfx_scanline_interp_step_null`

- `GFX_013` -- `si32_gfx_midpoint_ellipse_step_f` SHALL advance one step of the midpoint ellipse algorithm.
  - `test_gfx_additive_blend_overflow`, `test_gfx_bresenham_no_y_step`, `test_gfx_bresenham_step_dy`
  - `test_gfx_midpoint_circle_d_neg`, `test_gfx_midpoint_circle_d_pos`
  - `test_gfx_midpoint_circle_null`, `test_gfx_midpoint_circle_null_d`
  - `test_gfx_midpoint_circle_null_yo`, `test_gfx_midpoint_circle_step_basic`
  - `test_gfx_midpoint_circle_step_null`, `test_gfx_midpoint_ellipse_null_ry`
  - `test_gfx_midpoint_ellipse_region2`, `test_gfx_midpoint_ellipse_step_null`

- `GFX_014` -- `si32_gfx_argb_pack_f` SHALL pack four 0-255 components into a 32-bit ARGB8888 value.
  - `test_gfx_argb_pack_opaque_red`, `test_gfx_argb_pack_transparent`

- `GFX_016` -- `si32_gfx_rgb565_pack_f` SHALL pack R (0-31), G (0-63), B (0-31) into a 16-bit RGB565 value.
  - `test_gfx_argb_channel_alpha`, `test_gfx_argb_channel_red`, `test_gfx_rgb565_pack_black`

- `GFX_018` -- `si32_gfx_alpha_blend_f` SHALL alpha-blend two ARGB8888 colors using source alpha.
  - `test_gfx_alpha_blend_opaque`, `test_gfx_color_lerp_mid`, `test_gfx_color_lerp_t256`
  - `test_gfx_rgb565_unpack_null`, `test_gfx_rgb565_unpack_white`

- `GFX_019` -- `si32_gfx_argb_to_luma_f` SHALL compute BT.601 luma from an ARGB8888 color.
  - `test_gfx_argb_to_luma_white`, `test_gfx_color_lerp_full`, `test_gfx_color_lerp_zero`

- `GFX_020` -- `si32_gfx_color_dist_sq_f` SHALL compute squared Euclidean RGB color distance.
  - `test_gfx_argb_to_luma_black`, `test_gfx_argb_to_luma_white`, `test_gfx_color_dist_sq_same`

- `GFX_024` -- `si32_gfx_bayer4_threshold_f` SHALL look up the Bayer 4x4 ordered-dithering threshold at (x, y).
  - `test_gfx_bayer4_threshold_origin`, `test_gfx_color_dist_sq_different`
  - `test_gfx_color_dist_sq_same`

- `GFX_026` -- `si32_gfx_zbuffer_test_update_f` SHALL perform a depth test-and-update on the Z-buffer entry.
  - `test_gfx_barycentric_edge_exact_weights`, `test_gfx_bresenham_step_edge_new_err_exact`
  - `test_gfx_scanline_interp_step_basic`, `test_gfx_scanline_interp_step_null`

- `GFX_027` -- `si32_gfx_color_multiply_f` SHALL multiply two ARGB8888 colors per-channel as (a_ch * b_ch) / 255.
  - `test_gfx_alpha_blend`, `test_gfx_color_grayscale_basic`, `test_gfx_color_invert_basic`
  - `test_gfx_dither_quantize`

- `GFX_028` -- `si32_gfx_color_invert_f` SHALL invert RGB channels while preserving alpha.
  - `test_gfx_color_grayscale_basic`, `test_gfx_rgb565_to_argb_basic`

- `GFX_029` -- `si32_gfx_color_grayscale_f` SHALL convert an ARGB8888 color to grayscale ARGB using BT.601 luma.
  - `test_gfx_argb_to_rgb565_basic`, `test_gfx_argb_to_rgb565_edge_white_exact`
  - `test_gfx_rgb565_to_argb_basic`, `test_gfx_rgb565_to_argb_edge_f81f_exact`

- `GFX_030` -- `si32_gfx_premultiply_alpha_f` SHALL pre-multiply RGB channels of an ARGB8888 value by its alpha.
  - `test_gfx_alpha_blend_opaque`, `test_gfx_alpha_blend_transparent`
  - `test_gfx_premultiply_alpha_opaque`

- `GFX_031` -- `si32_gfx_color_lerp_f` SHALL linearly interpolate between two ARGB8888 colors.
  - `test_gfx_barycentric_collinear`, `test_gfx_color_lerp_t0`, `test_gfx_color_lerp_t256`
  - `test_gfx_color_lerp_zero`, `test_gfx_midpoint_ellipse_region1`
  - `test_gfx_premultiply_alpha_opaque`, `test_gfx_premultiply_alpha_transparent`

- `GFX_032` -- `si32_gfx_gamma_encode_f` SHALL approximate sRGB gamma encoding (linear to sRGB).
  - `test_gfx_additive_blend_basic`, `test_gfx_additive_blend_green`, `test_gfx_additive_blend_high`
  - `test_gfx_additive_blend_saturate`, `test_gfx_color_multiply_basic`
  - `test_gfx_gamma_encode_zero`, `test_gfx_rgb565_unpack_null_bv2`

- `GFX_033` -- `si32_gfx_gamma_decode_f` SHALL approximate sRGB gamma decoding (sRGB to linear).
  - `test_gfx_additive_blend_basic`, `test_gfx_gamma_encode_basic`

- `GFX_034` -- `si32_gfx_edge_function_f` SHALL compute the 2D cross product (b-a) x (p-a) for triangle rasterization.
  - `test_gfx_midpoint_ellipse_step_basic`, `test_gfx_midpoint_ellipse_step_null`

- `GFX_035` -- `si32_gfx_rgb565_to_argb_f` SHALL expand RGB565 to full ARGB8888 with alpha set to 255.
  - `test_gfx_argb_to_rgb565_basic`, `test_gfx_argb_to_rgb565_edge_white_exact`
  - `test_gfx_fog_linear_q16_basic`, `test_gfx_point_in_triangle_e2_false`

- `GFX_036` -- `si32_gfx_argb_to_rgb565_f` SHALL compress ARGB8888 to RGB565, dropping the alpha channel.
  - `test_gfx_fog_linear_q16_basic`, `test_gfx_fog_linear_q16_null`
  - `test_gfx_point_in_triangle_e2_false`, `test_gfx_point_outside_triangle`

- `GFX_037` -- `si32_gfx_cohen_sutherland_code_f` SHALL compute the 4-bit Cohen-Sutherland outcode for a point against a clip rectangle.
  - `test_gfx_scanline_interp_step_basic`, `test_gfx_zbuffer_test_update_basic`

- `GFX_038` -- `si32_gfx_additive_blend_f` SHALL additively blend two ARGB8888 colors with per-channel saturation at 255.
  - `test_gfx_additive_blend_saturate`, `test_gfx_argb_channel_out_of_range`
  - `test_gfx_barycentric_degenerate`, `test_gfx_color_invert_basic`
  - `test_gfx_color_multiply_basic`, `test_gfx_rgb565_null_b`, `test_gfx_rgb565_null_g`
  - `test_gfx_rgb565_unpack_null_bv2`, `test_graphics_quantize_clamp`

### si32_health

**Test file:** `test_si32_health.c` -- **89 tests**

#### Requirement Coverage -- si32_health

- `HLT_001` -- Correct computation for valid inputs
  - `test_hlt_all_above_fail`, `test_hlt_all_above_fail_bv2`, `test_hlt_all_above_false`
  - `test_hlt_all_above_true`, `test_hlt_all_below_fail`, `test_hlt_all_below_fail_bv2`
  - `test_hlt_all_below_false`, `test_hlt_all_below_true`, `test_hlt_audit_fail_increment`
  - `test_hlt_audit_fail_multi`, `test_hlt_audit_fail_step_basic`, `test_hlt_audit_fail_step_event`
  - `test_hlt_audit_fail_trip`, `test_hlt_channel_online_edges`
  - `test_hlt_channel_online_step_basic`, `test_hlt_component_isolate_count_bounds`
  - `test_hlt_component_isolate_mask`, `test_hlt_component_isolate_mask_basic`
  - `test_hlt_credit_basic`, `test_hlt_credit_edges`, `test_hlt_decay_step_basic`
  - `test_hlt_decay_step_edges`, `test_hlt_degraded_count_basic`, `test_hlt_degraded_count_empty`
  - `test_hlt_penalize_basic`, `test_hlt_penalize_floor`, `test_hlt_recovery_gate_basic`
  - `test_hlt_recovery_gate_met`, `test_hlt_recovery_gate_score_low`
  - `test_hlt_recovery_gate_ticks_low`, `test_hlt_score_floor_cases`
  - `test_hlt_score_floor_large_penalty`, `test_hlt_scoreloor_basic`, `test_hlt_sil_level_basic`
  - `test_hlt_sil_level_empty`, `test_hlt_sil_level_step_up`, `test_hlt_trend_decreasing`
  - `test_hlt_trend_increasing`, `test_hlt_trend_within_deadband`, `test_hlt_weighted_score_basic`
  - `test_hlt_weighted_score_edges`
  - `test_hlth_all_above_all_below_component_isolate_mask_weighted_score_mixed`

- `HLT_002` -- NULL pointer rejection
  - `test_health_bitmap_null`, `test_health_consensus_null`, `test_health_null_scores`
  - `test_hlt_all_above_null`, `test_hlt_all_below_null`, `test_hlt_audit_fail_null`
  - `test_hlt_channel_online_step_null`, `test_hlt_component_isolate_null`, `test_hlt_credit_null`
  - `test_hlt_decay_step_null`, `test_hlt_degraded_count_null`, `test_hlt_degraded_count_null_bv2`
  - `test_hlt_isolate_mask_null_scores`, `test_hlt_min_score_null_result`
  - `test_hlt_min_score_null_scores`, `test_hlt_min_score_null_scores_bv2`, `test_hlt_penalize_null`
  - `test_hlt_recovery_gate_null`, `test_hlt_scoreloor_null`, `test_hlt_sil_level_null`
  - `test_hlt_sil_level_null_result`, `test_hlt_sil_level_null_thresholds`, `test_hlt_trend_null`
  - `test_hlt_weighted_null_result`, `test_hlt_weighted_null_scores`
  - `test_hlt_weighted_null_weights`, `test_hlt_weighted_score_null`
  - `test_hlt_weighted_score_null_bv2`

- `HLT_003` -- Overflow/error detection
  - `test_hlt_all_above_zero_count_nonnull`, `test_hlt_all_below_zero_count_nonnull`
  - `test_hlt_audit_fail_step_domain`, `test_hlt_penalize_neg`, `test_hlt_recovery_gate_domain`
  - `test_hlt_trend_neg_deadband`

- `HLT_004` -- Boundary value correctness
  - `test_hlt_audit_fail_step_edge_reset_exact`, `test_hlt_audit_fail_step_saturate`
  - `test_hlt_channel_online_step_edge_hysteresis_exact`
  - `test_hlt_component_isolate_mask_edge_bit31`, `test_hlt_decay_step_edge_half_alpha_exact`
  - `test_hlt_degraded_count_edge_exact_threshold`, `test_hlt_min_score_basic`
  - `test_hlt_min_score_empty`, `test_hlt_min_score_single`
  - `test_hlt_recovery_gate_edge_equal_boundaries`, `test_hlt_score_floor_edge_ceiling_clamp`
  - `test_hlt_sil_level_edge_boundaries_exact`, `test_hlt_weighted_score_edge_exact_average`

### si32_integrity

**Test file:** `test_si32_integrity.c` -- **44 tests**

#### Requirement Coverage -- si32_integrity

- `INT_001` -- Correct computation for valid inputs
  - `test_int_assert_false`, `test_int_assert_levels`, `test_int_assert_true`
  - `test_int_checkpoint_step_basic`, `test_int_checkpoint_step_deterministic`
  - `test_int_checkpoint_step_sequence`, `test_int_golden_compute_basic`
  - `test_int_golden_compute_deterministic`, `test_int_golden_matches_checkpoint`
  - `test_int_sequence_step_correct`, `test_int_sequence_step_wrong`, `test_int_signature_ok_match`
  - `test_int_signature_ok_mismatch`, `test_int_signature_reset_basic`, `test_int_unreachable`
  - `test_int_unreachable2`, `test_int_wcet_consume_ok`, `test_int_wcet_consume_overrun`
  - `test_int_wcet_negative_cost`, `test_int_wcet_replenish_basic`, `test_int_wcet_replenish_null2`

- `INT_002` -- NULL pointer rejection
  - `test_int_checkpoint_null`, `test_int_checkpoint_step_null`
  - `test_int_golden_compute_null_golden`, `test_int_golden_compute_null_ids`
  - `test_int_sequence_step_null`, `test_int_signature_ok_null`, `test_int_signature_reset_null`
  - `test_int_wcet_consume_null_budget`, `test_int_wcet_consume_null_overrun`
  - `test_int_wcet_replenish_null`

- `INT_003` -- Overflow/error detection
  - `test_int_checkpoint_step_edge_repeated_id_toggles_zero`, `test_int_sequence_domain`
  - `test_int_sequence_overflow`, `test_int_sequence_step_edge_overflow_keeps_expected_max`
  - `test_int_wcet_replenish_domain`, `test_integrity_golden_neg_count`
  - `test_integrity_golden_zero_id`, `test_integrity_zero_checkpoint`

- `INT_004` -- Boundary value correctness
  - `test_int_assert_edge_severity_mapping_exact`
  - `test_int_golden_compute_edge_negative_id_xor_exact`
  - `test_int_sequence_step_edge_mismatch_keeps_expected`
  - `test_int_wcet_consume_edge_equal_budget_trips_exact`
  - `test_int_wcet_replenish_edge_replaces_existing_budget`

### si32_interval

**Test file:** `test_si32_interval.c` -- **57 tests**

#### Requirement Coverage -- si32_interval

- `IVL_001` -- Correct computation for valid inputs
  - `test_ivl_add`, `test_ivl_contains`, `test_ivl_contains_false`, `test_ivl_div`
  - `test_ivl_div_mul_scale_q16_sub_mixed`, `test_ivl_equal`, `test_ivl_equal_false`
  - `test_ivl_expand`, `test_ivl_hull`, `test_ivl_intersect`, `test_ivl_intersect_disjoint`
  - `test_ivl_make`, `test_ivl_midpoint`, `test_ivl_mul`, `test_ivl_mul_mixed`, `test_ivl_normalize`
  - `test_ivl_overlaps`, `test_ivl_overlaps_false`, `test_ivl_overlaps_no_left`
  - `test_ivl_overlaps_no_right`, `test_ivl_scale_negative`, `test_ivl_scale_q16`
  - `test_ivl_scale_q16_negative`, `test_ivl_shift`, `test_ivl_sub`, `test_ivl_width`
  - `test_ivl_width_large`

- `IVL_002` -- NULL pointer rejection
  - `test_ivl_arithmetic_null`, `test_ivl_null_checks`

- `IVL_003` -- Overflow/error detection
  - `test_ivl_add_overflow`, `test_ivl_dist_to_edge_edge_boundaries_zero_exact`
  - `test_ivl_div_negative_no_zero`, `test_ivl_div_overflow_min_over_neg_one`
  - `test_ivl_div_span_zero`, `test_ivl_div_zero_in_range`, `test_ivl_div_zero_span`
  - `test_ivl_expand_max_only_overflow`, `test_ivl_expand_overflow`
  - `test_ivl_midpoint_edge_int_min_int_max_exact_zero`, `test_ivl_mul_overflow`
  - `test_ivl_overflow_domain`, `test_ivl_scale_q16_overflow`
  - `test_ivl_scale_q16_overflow_max_only`, `test_ivl_shift_neg_overflow`, `test_ivl_shift_overflow`
  - `test_ivl_sub_overflow`, `test_ivl_sub_overflow_max_only`, `test_ivl_width_overflow`

- `IVL_004` -- Boundary value correctness
  - `test_ivl_clamp`, `test_ivl_dist_to_edge`, `test_ivl_dist_to_edge_inside`
  - `test_ivl_div_edge_negative_divisor_bounds_exact`, `test_ivl_equal_max_diff`
  - `test_ivl_equal_min_diff`, `test_ivl_expand_edge_negative_amount_shrink_exact`
  - `test_ivl_intersect_edge_touching_singleton_exact`
  - `test_ivl_scale_q16_edge_half_truncation_exact`

### si32_kalman

**Test file:** `test_si32_kalman.c` -- **52 tests**

#### Requirement Coverage -- si32_kalman

- `KF_001` -- Correct computation for valid inputs
  - `test_kal_adapt_complement`, `test_kal_smoother_nis_nll`, `test_kf_adapt_cov_q16_basic`
  - `test_kf_adapt_cov_q16_gate_test_q16_innov_cov_q16_predict_cov_q16_mixed`
  - `test_kf_complementary_step_q16_basic`, `test_kf_gain_equal_phr`, `test_kf_gate_test_fail`
  - `test_kf_gate_test_negative_threshold_rounding`, `test_kf_gate_test_pass`
  - `test_kf_innov_cov_q16_basic`, `test_kf_innovation_basic`, `test_kf_nis_accumulate_basic`
  - `test_kf_nll_q16_basic`, `test_kf_outlier_reject_inside`, `test_kf_outlier_reject_outside`
  - `test_kf_predict_cov_basic`, `test_kf_predict_cov_negative_a_basic`
  - `test_kf_predict_state_identity`, `test_kf_smoother_step_q16_basic`
  - `test_kf_steady_state_ok_converged`, `test_kf_steady_state_ok_not`, `test_kf_update_cov_basic`
  - `test_kf_update_state_basic`

- `KF_002` -- NULL pointer rejection
  - `test_kal_null_checks`, `test_kf_adapt_cov_q16_null`, `test_kf_complementary_step_q16_null`
  - `test_kf_gain_null`, `test_kf_innov_cov_q16_null`, `test_kf_innovation_null`
  - `test_kf_nis_accumulate_null`, `test_kf_nll_q16_null`, `test_kf_predict_cov_null`
  - `test_kf_predict_state_null`, `test_kf_smoother_step_q16_null`, `test_kf_update_cov_null`
  - `test_kf_update_state_null`

- `KF_003` -- Overflow/error detection
  - `test_kalman_innov_cov_overflow`, `test_kalman_predict_neg_gain`
  - `test_kf_gain_edge_divide_by_zero_exact`, `test_kf_gain_q16_s_zero_divide`
  - `test_kf_predict_cov_negative_overflow`, `test_kf_predict_cov_overflow`

- `KF_004` -- Boundary value correctness
  - `test_kf_adapt_cov_q16_edge_clamp_max_exact`, `test_kf_adapt_cov_q16_edge_clamp_min_exact`
  - `test_kf_complementary_step_q16_edge_alpha_bounds_exact`
  - `test_kf_gate_test_edge_equal_threshold_false`, `test_kf_innov_cov_q16_edge_exact_two_q16`
  - `test_kf_nis_accumulate_edge_exact_increment`, `test_kf_nll_q16_edge_exact_ratio`
  - `test_kf_outlier_reject_edge_equal_threshold_false`
  - `test_kf_predict_state_edge_negative_fraction_floor`
  - `test_kf_smoother_step_q16_edge_exact_half_correction`

### si32_lin

**Test file:** `test_si32_lin.c` -- **41 tests**

#### Requirement Coverage -- si32_lin

- `LIN_001` -- Correct computation for valid inputs
  - `test_lin_break_valid_no`, `test_lin_break_valid_yes`, `test_lin_checksum_classic_basic`
  - `test_lin_checksum_classic_carry`, `test_lin_checksum_finalize_basic`
  - `test_lin_checksum_verify`, `test_lin_checksum_verify_match`
  - `test_lin_checksum_verify_mismatch`, `test_lin_frame_length_basic`
  - `test_lin_frame_length_branches`, `test_lin_pid_check_valid`, `test_lin_pid_check_valid2`
  - `test_lin_pid_pack_basic`, `test_lin_pid_pack_oor`, `test_lin_pid_pack_roundtrip`
  - `test_lin_sync_valid_no`, `test_lin_sync_valid_yes`, `test_lin_wakeup_valid_short`
  - `test_lin_wakeup_valid_too_long`, `test_lin_wakeup_valid_too_short`
  - `test_lin_wakeup_valid_too_short_bv2`, `test_lin_wakeup_valid_yes`
  - `test_lin_wakeup_valid_yes_bv2`

- `LIN_002` -- NULL pointer rejection
  - `test_lin_checksum_classic_null`, `test_lin_checksum_classic_null_bv2`
  - `test_lin_checksum_classic_step_null`, `test_lin_checksum_enhanced_null`
  - `test_lin_checksum_enhanced_step_null`, `test_lin_checksum_finalize_null`
  - `test_lin_frame_length_null`, `test_lin_pid_pack_null`

- `LIN_003` -- Overflow/error detection
  - `test_lin_pid_check_invalid`

- `LIN_004` -- Boundary value correctness
  - `test_lin_break_valid_edge_equal_threshold_true`
  - `test_lin_checksum_enhanced_step_edge_matches_classic_exact`
  - `test_lin_checksum_finalize_edge_bounds_exact`, `test_lin_edge_paths`
  - `test_lin_frame_length_edge_pid_masking_exact`, `test_lin_pid_pack_edge_max_pid_exact`
  - `test_lin_pid_pack_edge_min_pid_exact`, `test_lin_pid_to_id_edge_masks_parity_bits`
  - `test_lin_wakeup_valid_edge_inclusive_bounds`

### si32_linalg

**Test file:** `test_si32_linalg.c` -- **226 tests**

#### Requirement Coverage -- si32_linalg

- `LA_001` -- Correct computation for valid inputs
  - `test_la_affine2d_apply`, `test_la_affine2d_apply_q16_basic`
  - `test_la_affine2d_apply_ry_underflow`, `test_la_affine2d_compose`
  - `test_la_affine2d_compose_q16_basic`, `test_la_affine2d_compose_q16_branch_closure`
  - `test_la_affine2d_compose_underflow`
  - `test_la_mat2_det_mat2_mul_vec_mat3_det_mat3_mul_vec_mixed`
  - `test_la_mat2_det_mat3_mul_vec_solve2x2_vec2_dot_mixed`, `test_la_mat2_inv_coverage`
  - `test_la_mat2_inv_large_elements`, `test_la_mat2_inv_q16`, `test_la_mat2_inv_q16_basic`
  - `test_la_mat2_inv_q16_branch_closure`
  - `test_la_mat2_inv_q16_mat3_trace_solve3x3_q16_vec2_perp_mixed`, `test_la_mat2_inv_r01_underflow`
  - `test_la_mat2_inv_singular`, `test_la_mat2_mul_r01_underflow`, `test_la_mat2_mul_r10_underflow`
  - `test_la_mat2_mul_r11_underflow`, `test_la_mat2_mul_underflow_r01`
  - `test_la_mat2_mul_underflow_r10`, `test_la_mat2_mul_underflow_r11`, `test_la_mat2_mul_vec`
  - `test_la_mat2_mul_vec_basic`, `test_la_mat2_mul_vec_ry_underflow`, `test_la_mat3_det_basic`
  - `test_la_mat3_det_mat3_mul_mat3_mul_vec_mat3_transpose_coverage`, `test_la_mat3_mul`
  - `test_la_mat3_mul_basic`, `test_la_mat3_mul_underflow`, `test_la_mat3_mul_vec`
  - `test_la_mat3_mul_vec_basic`, `test_la_mat3_mul_vec_ry_underflow`, `test_la_mat3_trace_basic`
  - `test_la_mat3_trace_underflow`, `test_la_mat3_transpose_basic`, `test_la_solve2x2`
  - `test_la_solve2x2_basic`, `test_la_solve2x2_rx_underflow`, `test_la_solve2x2_ry_underflow`
  - `test_la_solve3x3_q16_basic`, `test_la_solve_coverage`, `test_la_specific_paths`
  - `test_la_vec2_lerp_q16`, `test_la_vec2_lerp_q16_basic`, `test_la_vec2_perp_basic`
  - `test_la_vec2_scale_q16`, `test_la_vec2_scale_q16_basic`, `test_la_vec2_sub_underflow`
  - `test_la_vec2_sub_x_underflow`, `test_la_vec2_sub_y_underflow`
  - `test_la_vec3_cross_rz_underflow`, `test_la_vec3_norm_coverage`, `test_la_vec3_normalize_q16`
  - `test_la_vec3_normalize_q16_basic`, `test_la_vec3_scale_q16`, `test_la_vec3_scale_q16_basic`
  - `test_la_vec3_scale_ry_underflow`, `test_la_vec3_scale_rz_underflow`, `test_mat2_det_basic`
  - `test_mat2_det_identity`, `test_mat2_mul_identity`, `test_mat2_transpose_basic`
  - `test_vec2_add_basic`, `test_vec2_dot_basic`, `test_vec2_norm_sq_basic`, `test_vec2_sub_basic`
  - `test_vec3_add_basic`, `test_vec3_cross_basic`, `test_vec3_dot_basic`, `test_vec3_norm_sq_basic`

- `LA_002` -- NULL pointer rejection
  - `test_la_affine2d_compose_null_linear`, `test_la_affine2d_compose_null_translation`
  - `test_la_vec3_dot_null`, `test_mat2_det_null`, `test_mat2_mul_null`, `test_mat2_transpose_null`
  - `test_vec2_add_null`, `test_vec2_dot_null`, `test_vec2_norm_sq_null`, `test_vec2_sub_null`
  - `test_vec3_add_null`, `test_vec3_cross_null`

- `LA_003` -- Overflow/error detection
  - `test_la_affine2d_apply_neg_overflow`, `test_la_affine2d_apply_overflow`
  - `test_la_affine2d_apply_q16_affine2d_compose_q16_et_al_overflow`
  - `test_la_affine2d_apply_rx_neg`, `test_la_affine2d_apply_ry_neg`
  - `test_la_affine2d_apply_ry_overflow`, `test_la_affine2d_compose_neg`
  - `test_la_affine2d_compose_neg_overflow`, `test_la_affine2d_compose_overflow`
  - `test_la_affine2d_compose_overflow_r01`, `test_la_affine2d_compose_q16_overflow`
  - `test_la_affine2d_compose_tx_overflow`, `test_la_affine2d_compose_ty_overflow`
  - `test_la_error_paths`, `test_la_mat2_det_neg_overflow`, `test_la_mat2_det_negative_overflow`
  - `test_la_mat2_det_overflow`, `test_la_mat2_inv_overflow`, `test_la_mat2_inv_overflow_component`
  - `test_la_mat2_inv_overflow_r00`, `test_la_mat2_inv_q16_neg_overflow`
  - `test_la_mat2_inv_q16_overflow`, `test_la_mat2_mul_neg_overflow`
  - `test_la_mat2_mul_neg_overflow_r00`, `test_la_mat2_mul_negative_overflow`
  - `test_la_mat2_mul_overflow`, `test_la_mat2_mul_overflow_r00_pos`
  - `test_la_mat2_mul_overflow_r01`, `test_la_mat2_mul_overflow_r10`
  - `test_la_mat2_mul_overflow_r11`, `test_la_mat2_mul_r00_neg`, `test_la_mat2_mul_r01_neg`
  - `test_la_mat2_mul_r01_overflow`, `test_la_mat2_mul_r01_positive_overflow`
  - `test_la_mat2_mul_r10_neg`, `test_la_mat2_mul_r10_overflow`, `test_la_mat2_mul_r11_neg`
  - `test_la_mat2_mul_r11_overflow`, `test_la_mat2_mul_vec_neg_overflow`
  - `test_la_mat2_mul_vec_negative_overflow_y`, `test_la_mat2_mul_vec_overflow`
  - `test_la_mat2_mul_vec_rx_neg`, `test_la_mat2_mul_vec_ry_neg`, `test_la_mat2_mul_vec_y_overflow`
  - `test_la_mat3_det_neg_overflow`, `test_la_mat3_det_negative_overflow`
  - `test_la_mat3_det_overflow`, `test_la_mat3_mul_neg_overflow`
  - `test_la_mat3_mul_negative_overflow`, `test_la_mat3_mul_overflow`
  - `test_la_mat3_mul_pos_elem_overflow`, `test_la_mat3_mul_vec_neg_overflow`
  - `test_la_mat3_mul_vec_negative_overflow`, `test_la_mat3_mul_vec_overflow`
  - `test_la_mat3_mul_vec_overflow_ry`, `test_la_mat3_mul_vec_overflow_rz`
  - `test_la_mat3_mul_vec_rx_neg`, `test_la_mat3_mul_vec_ry_neg`, `test_la_mat3_mul_vec_rz_neg`
  - `test_la_mat3_mul_vec_y_overflow`, `test_la_mat3_mul_vec_z_overflow`, `test_la_overflow_paths`
  - `test_la_solve2x2_det_neg_overflow`, `test_la_solve2x2_neg_overflow`
  - `test_la_solve2x2_overflow`, `test_la_solve2x2_ry_overflow`, `test_la_solve3x3_det_neg_overflow`
  - `test_la_solve3x3_neg_overflow`, `test_la_solve3x3_overflow`
  - `test_la_solve3x3_q16_negative_component_overflow`, `test_la_solve3x3_ry_overflow`
  - `test_la_solve3x3_rz_overflow`, `test_la_vec2_add_negative_overflow`, `test_la_vec2_add_rx_neg`
  - `test_la_vec2_add_ry_neg`, `test_la_vec2_dot_neg_overflow`, `test_la_vec2_dot_negative_overflow`
  - `test_la_vec2_dot_negative_overflow_both`, `test_la_vec2_dot_overflow`
  - `test_la_vec2_dot_overflow_bv2`, `test_la_vec2_lerp_negative_overflow_y`
  - `test_la_vec2_lerp_q16_overflow`, `test_la_vec2_lerp_q16_rx_neg`, `test_la_vec2_lerp_q16_ry_neg`
  - `test_la_vec2_norm_sq_overflow`, `test_la_vec2_norm_sq_y_overflow`
  - `test_la_vec2_overflow_paths`, `test_la_vec2_scale_negative_overflow_x`
  - `test_la_vec2_scale_negative_overflow_y`, `test_la_vec2_scale_q16_neg_overflow`
  - `test_la_vec2_scale_q16_overflow`, `test_la_vec2_scale_q16_overflow_x`
  - `test_la_vec2_scale_q16_overflow_y`, `test_la_vec2_scale_q16_rx_neg_overflow`
  - `test_la_vec2_scale_q16_ry_neg_overflow`, `test_la_vec2_sub_negative_overflow`
  - `test_la_vec2_sub_positive_overflow`, `test_la_vec2_sub_rx_neg`, `test_la_vec2_sub_ry_neg`
  - `test_la_vec3_add_negative_overflow_y`, `test_la_vec3_add_rx_neg`
  - `test_la_vec3_add_ry_and_rz_neg`, `test_la_vec3_add_ry_neg`, `test_la_vec3_add_rz_neg`
  - `test_la_vec3_add_y_overflow`, `test_la_vec3_add_z_overflow`, `test_la_vec3_add_z_overflow_neg`
  - `test_la_vec3_cross_neg_overflow`, `test_la_vec3_cross_negative_overflow`
  - `test_la_vec3_cross_overflow`, `test_la_vec3_cross_overflow_bv2`, `test_la_vec3_cross_rx_neg`
  - `test_la_vec3_cross_rx_overflow`, `test_la_vec3_cross_ry_neg`, `test_la_vec3_cross_ry_overflow`
  - `test_la_vec3_cross_rz_neg`, `test_la_vec3_dot_neg_overflow`
  - `test_la_vec3_dot_negative_overflow`, `test_la_vec3_norm_sq_overflow`
  - `test_la_vec3_normalize_zero`, `test_la_vec3_normalize_zero_vector`
  - `test_la_vec3_scale_negative_overflow_y`, `test_la_vec3_scale_negative_overflow_z`
  - `test_la_vec3_scale_overflow`, `test_la_vec3_scale_q16_neg_overflow`
  - `test_la_vec3_scale_q16_overflow`, `test_la_vec3_scale_q16_rx_neg`
  - `test_la_vec3_scale_q16_ry_neg`, `test_la_vec3_scale_q16_rz_neg`
  - `test_la_vec3_scale_ry_overflow`, `test_la_vec3_scale_rz_overflow`

- `LA_004` -- Boundary value correctness
  - `test_la_affine2d_apply_q16_edge_translation_exact`
  - `test_la_affine2d_compose_q16_edge_translation_exact`
  - `test_la_mat2_inv_q16_edge_identity_exact`, `test_la_mat2_mul_vec_edge_identity_exact`
  - `test_la_mat3_det_edge_identity_exact`, `test_la_mat3_trace_edge_diagonal_exact`
  - `test_la_solve2x2_edge_diagonal_exact`, `test_la_solve3x3_q16_edge_identity_exact`
  - `test_la_vec2_lerp_q16_edge_midpoint_exact`, `test_la_vec2_scale_q16_edge_half_exact`
  - `test_la_vec3_normalize_q16_edge_axis_exact`

### si32_math

**Test file:** `test_si32_math.c` -- **215 tests**

#### Requirement Coverage -- si32_math

- `MTH_001` -- Correct computation for valid inputs
  - `test_math_chebyshev2d_chebyshev3d_digital_root_harmonic_mean_mixed`
  - `test_mth_abs_diff_nominal`, `test_mth_arithmetic_mean3_basic`, `test_mth_avg_nominal`
  - `test_mth_branch_coverage`, `test_mth_catalan_basic`
  - `test_mth_cbrt_chebyshev2d_chebyshev3d_cross2d_mixed`, `test_mth_cbrt_coverage`
  - `test_mth_cbrt_digital_root_ilog10_ceil_is_perfect_cube_coverage`, `test_mth_cbrt_large`
  - `test_mth_cbrt_negative`, `test_mth_cbrt_negative_27`, `test_mth_cbrt_nominal`
  - `test_mth_cbrt_positive`, `test_mth_chebyshev2d_nominal`, `test_mth_chebyshev3d_basic`
  - `test_mth_chebyshev3d_z_largest`, `test_mth_copysign`, `test_mth_cross2d_basic`
  - `test_mth_cross3d_x_basic`, `test_mth_cross3d_y_basic`, `test_mth_cross3d_z_basic`
  - `test_mth_digital_root_negative`, `test_mth_digital_root_nominal`, `test_mth_digits10_nominal`
  - `test_mth_digsum_nominal`, `test_mth_dot2d_basic`, `test_mth_dot3d_basic`
  - `test_mth_fixed_mul_q16`, `test_mth_fixed_mul_q31`, `test_mth_geometric_mean_sq_basic`
  - `test_mth_harmonic_mean_basic`, `test_mth_hypot3`, `test_mth_hypot3_basic`
  - `test_mth_hypot_nominal`, `test_mth_ilog10_ceil`, `test_mth_ilog10_ceil_basic`
  - `test_mth_ilog10_ceil_coverage`, `test_mth_ilog10_ceil_power_boundaries`
  - `test_mth_ilog2_ceil_nominal`, `test_mth_is_perfect_cube`, `test_mth_is_perfect_cube_basic`
  - `test_mth_is_perfect_power`, `test_mth_is_perfect_power_basic`, `test_mth_is_perfect_square`
  - `test_mth_isqrt_rem_large`, `test_mth_isqrt_rem_nominal`, `test_mth_lerp_basic`
  - `test_mth_lerp_full_range`, `test_mth_lerp_half`, `test_mth_lerp_nominal`
  - `test_mth_log10_nominal`, `test_mth_log2_nominal`, `test_mth_log_nominal`
  - `test_mth_manhattan2d_nominal`, `test_mth_manhattan3d_basic`, `test_mth_max3`
  - `test_mth_median3`, `test_mth_median3_coverage`, `test_mth_midpoint_nominal`, `test_mth_min3`
  - `test_mth_next_fibonacci`, `test_mth_nextibonacci_basic`, `test_mth_nth_root_coverage`
  - `test_mth_nth_root_cube`, `test_mth_nth_root_large`, `test_mth_nth_root_negative`
  - `test_mth_nth_root_negative_even`, `test_mth_nth_root_negative_loop_break_and_exit`
  - `test_mth_nth_root_nominal`, `test_mth_nth_root_one`, `test_mth_nth_root_small_a_large_n`
  - `test_mth_orientation2d_basic`, `test_mth_percent_nominal`, `test_mth_perfect_power_coverage`
  - `test_mth_permille_nominal`, `test_mth_permutation_basic`, `test_mth_proportion`
  - `test_mth_same_sign`, `test_mth_same_sign_mixed`, `test_mth_sign_of_product`
  - `test_mth_sqrt_large`, `test_mth_sqrt_nominal`, `test_mth_sum_of_squares_nominal`
  - `test_mth_sum_range_nominal`, `test_mth_triangular_nominal`, `test_mth_weighted_avg_basic`

- `MTH_002` -- NULL pointer rejection
  - `test_mth_abs_diff_null`, `test_mth_arithmetic_mean3_null`, `test_mth_avg_null`
  - `test_mth_catalan_null`, `test_mth_cbrt_null`, `test_mth_chebyshev2d_null`
  - `test_mth_chebyshev3d_null`, `test_mth_clamp_symmetric_null`, `test_mth_cross2d_null`
  - `test_mth_cross3d_x_null`, `test_mth_cross3d_y_null`, `test_mth_cross3d_z_null`
  - `test_mth_digital_root_null`, `test_mth_digits10_null`, `test_mth_digsum_null`
  - `test_mth_dot2d_null`, `test_mth_dot3d_null`, `test_mth_geometric_mean_sq_null`
  - `test_mth_harmonic_mean_null`, `test_mth_hypot3_null`, `test_mth_hypot_null`
  - `test_mth_ilog10_ceil_null`, `test_mth_ilog2_ceil_null`, `test_mth_is_perfect_power_null`
  - `test_mth_isqrt_rem_null`, `test_mth_lerp_null`, `test_mth_log10_null`, `test_mth_log2_null`
  - `test_mth_log_null`, `test_mth_manhattan2d_null`, `test_mth_manhattan3d_null`
  - `test_mth_midpoint_null`, `test_mth_nextibonacci_null`, `test_mth_nth_root_null`
  - `test_mth_orientation2d_null`, `test_mth_percent_null`, `test_mth_permille_null`
  - `test_mth_permutation_null`, `test_mth_sqrt_null`, `test_mth_sum_of_squares_null`
  - `test_mth_sum_range_null`, `test_mth_triangular_null`, `test_mth_weighted_avg_null`

- `MTH_003` -- Overflow/error detection
  - `test_mth_abs_diff_overflow`, `test_mth_abs_diff_overflow_bv2`
  - `test_mth_arithmetic_mean3_overflow`, `test_mth_catalan_cbrt_digital_root_ilog10_ceil_overflow`
  - `test_mth_catalan_overflow`, `test_mth_clamp_symmetric_domain`, `test_mth_clamp_symmetric_neg`
  - `test_mth_cross2d_overflow_neg`, `test_mth_cross3d_x_overflow_neg`
  - `test_mth_cross3d_y_overflow_neg`, `test_mth_cross3d_z_overflow_neg`
  - `test_mth_dot2d_overflow_neg`, `test_mth_dot3d_overflow_neg`, `test_mth_error_paths`
  - `test_mth_geometric_mean_sq_neg`, `test_mth_geometric_mean_sq_overflow_neg`
  - `test_mth_harmonic_mean_domain`, `test_mth_harmonic_mean_domain_b`, `test_mth_harmonic_mean_neg`
  - `test_mth_harmonic_mean_neg_overflow`, `test_mth_harmonic_mean_zero`, `test_mth_hypot_overflow`
  - `test_mth_ilog2_ceil_domain`, `test_mth_isqrt_rem_domain`, `test_mth_isqrt_rem_zero`
  - `test_mth_lerp_div_by_zero`, `test_mth_lerp_overflow`, `test_mth_lerp_overflow_both_sides`
  - `test_mth_lerp_overflow_bv2`, `test_mth_log10_domain`, `test_mth_log2_domain`
  - `test_mth_log_domain`, `test_mth_manhattan2d_overflow`, `test_mth_manhattan2d_overflow_bv2`
  - `test_mth_midpoint_no_overflow`, `test_mth_next_fibonacci_overflow`, `test_mth_nth_root_domain`
  - `test_mth_nth_root_zero`, `test_mth_nthroot_neg_odd`, `test_mth_percent_overflow`
  - `test_mth_percent_overflow_neg`, `test_mth_permille_overflow`, `test_mth_permille_overflow_neg`
  - `test_mth_permutation_overflow`, `test_mth_same_sign_a_zero`, `test_mth_same_sign_b_zero`
  - `test_mth_same_sign_both_neg`, `test_mth_same_sign_both_zero`, `test_mth_same_sign_neg_pos`
  - `test_mth_same_sign_pos_neg`, `test_mth_same_sign_zero_a`, `test_mth_same_sign_zero_zero`
  - `test_mth_sign_of_product_both_neg`, `test_mth_sign_of_product_neg_pos`
  - `test_mth_sign_of_product_pos_neg`, `test_mth_sqrt_domain`
  - `test_mth_sum_of_squares_min_overflow`, `test_mth_sum_of_squares_overflow`
  - `test_mth_sum_of_squares_overflow_bv2`, `test_mth_sum_range_invalid`
  - `test_mth_sum_range_overflow`, `test_mth_sum_range_overflow_bv2`
  - `test_mth_sum_range_overflow_neg`, `test_mth_triangular_domain`, `test_mth_triangular_overflow`
  - `test_mth_weighted_avg_overflow`, `test_mth_weighted_avg_wb_neg`
  - `test_mth_weighted_avg_zero_total_weight`

- `MTH_004` -- Boundary value correctness
  - `test_mth_cbrt_edge_cases`, `test_mth_chebyshev2d_dx_min`, `test_mth_chebyshev2d_dy_min`
  - `test_mth_chebyshev3d_dx_min`, `test_mth_chebyshev3d_dy_min`, `test_mth_chebyshev3d_dz_min`
  - `test_mth_clamp_symmetric_nominal`, `test_mth_copysign_int_min_saturates`
  - `test_mth_digits10_int_min_abs_saturation`, `test_mth_hypot3_axis_max_boundary`
  - `test_mth_manhattan2d_dx_min`, `test_mth_manhattan2d_dy_min`, `test_mth_manhattan3d_dx_min`
  - `test_mth_manhattan3d_dy_min`, `test_mth_manhattan3d_dz_min`, `test_mth_midpoint_extreme`
  - `test_mth_nth_root_edge`

### si32_misra

**Test file:** `test_si32_misra.c` -- **43 tests**

#### Requirement Coverage -- si32_misra

- `MSR_001` -- Correct computation for valid inputs
  - `test_misra_same_width_loop_edges_a`, `test_misra_same_width_loop_edges_b`
  - `test_msr_default_branch`, `test_msr_index_ok_negative`, `test_msr_index_ok_valid`
  - `test_msr_mul_add_basic`, `test_msr_narrow_u16_negative`, `test_msr_narrow_u16_ok`
  - `test_msr_narrow_u8_negative`, `test_msr_narrow_u8_negative_bv2`, `test_msr_narrow_u8_ok`
  - `test_msr_ptr_ok_valid`, `test_msr_same_width_diff`, `test_msr_same_width_no`
  - `test_msr_same_width_yes`, `test_msr_to_bool_nonzero`

- `MSR_002` -- NULL pointer rejection
  - `test_msr_mul_add_null`, `test_msr_narrow_u16_null`, `test_msr_narrow_u8_null`
  - `test_msr_ptr_ok_null`

- `MSR_003` -- Overflow/error detection
  - `test_misra_same_width_neg_neg`, `test_misra_same_width_neg_pos`
  - `test_msr_default_branch_edge_exact_invalid_argument`
  - `test_msr_index_ok_edge_zero_length_false`, `test_msr_index_ok_invalid`
  - `test_msr_mul_add_neg_overflow`, `test_msr_mul_add_overflow`, `test_msr_mul_add_pos_overflow`
  - `test_msr_narrow_u16_overflow`, `test_msr_narrow_u8_overflow`, `test_msr_same_width_both_zero`
  - `test_msr_same_width_edge_neg_diff_false`, `test_msr_same_width_one_zero`
  - `test_msr_same_width_zero`, `test_msr_to_bool_zero`

- `MSR_004` -- Boundary value correctness
  - `test_msr_mul_add_edge_negative_exact`, `test_msr_narrow_u16_edge_bounds_exact`
  - `test_msr_narrow_u16_edge_out_of_range_exact`, `test_msr_narrow_u8_edge_bounds_exact`
  - `test_msr_narrow_u8_edge_out_of_range_exact`, `test_msr_same_width_edge_abs_equal_true`
  - `test_msr_same_width_edge_int_min_pair_true`, `test_msr_to_bool_edge_int_min_true`

### si32_ml

**Test file:** `test_si32_ml.c` -- **201 tests**

#### Requirement Coverage -- si32_ml

- `ML_001` -- Correct computation for valid inputs
  - `test_ml_argmax2_attention_dot_step_batchnorm_q16_clipped_relu_mixed`, `test_ml_argmax2_basic`
  - `test_ml_argmax3_b_biggest`, `test_ml_argmax3_b_wins`, `test_ml_argmax3_basic`
  - `test_ml_argmax3_c_wins`, `test_ml_argmax4_basic`, `test_ml_attention_dot`
  - `test_ml_attention_dot_step_basic`
  - `test_ml_attention_dot_step_batchnorm_q16_clipped_relu_step_q16_coverage`
  - `test_ml_attention_dot_step_batchnorm_q16_conv1d_mac_step_step_q16_mixed`
  - `test_ml_attention_mask_apply_basic`, `test_ml_attention_mask_false`
  - `test_ml_attention_mask_true`, `test_ml_batchnorm_q16_basic`
  - `test_ml_binary_xnor_popcount_basic`, `test_ml_clipped_relu_above`, `test_ml_clipped_relu_below`
  - `test_ml_clipped_relu_within`, `test_ml_conv1d_mac_step_basic`
  - `test_ml_cosine_dot_step_q16_basic`, `test_ml_depthwise_dot_step_basic`
  - `test_ml_dequantize_basic`, `test_ml_elu_approx_q16_basic`, `test_ml_elu_coverage`
  - `test_ml_elu_positive`, `test_ml_gelu_approx_q16_basic`, `test_ml_gradient_clip`
  - `test_ml_gradient_clip_basic`, `test_ml_hamming_embed_step_basic`, `test_ml_hamming_xnor`
  - `test_ml_hard_sigmoid_center`, `test_ml_hard_sigmoid_positive`, `test_ml_hard_tanh_center`
  - `test_ml_hard_tanh_positive`, `test_ml_huber_loss_large_delta`, `test_ml_huber_loss_large_diff`
  - `test_ml_huber_loss_small_delta`, `test_ml_huber_loss_step_basic`, `test_ml_int8_dot4_basic`
  - `test_ml_int8_mac_basic`, `test_ml_l1_step_basic`, `test_ml_l2_sq_step_basic`
  - `test_ml_layernorm`, `test_ml_layernorm_mean_step_basic`, `test_ml_layernorm_var_step_basic`
  - `test_ml_leaky_relu_negative`, `test_ml_leaky_relu_positive`, `test_ml_logsumexp`
  - `test_ml_logsumexp_step_basic`, `test_ml_loss_functions`, `test_ml_mae_loss_step_basic`
  - `test_ml_manhattan_step`, `test_ml_manhattan_step_basic`, `test_ml_minmax_normalize_normal`
  - `test_ml_minmax_normalize_q16_basic`, `test_ml_mish_approx_q16_basic`
  - `test_ml_mish_approx_q16_pos_encoding_q16_et_al_mixed`
  - `test_ml_mish_approx_q16_pos_encoding_q16_et_al_mixed_2`, `test_ml_mse_loss_step_basic`
  - `test_ml_pool_avg_step_basic`, `test_ml_pool_operations`, `test_ml_pos_encoding`
  - `test_ml_pos_encoding_coverage`, `test_ml_pos_encoding_even`, `test_ml_pos_encoding_odd`
  - `test_ml_pos_encoding_q16_basic`, `test_ml_pos_encoding_scale_fallback`, `test_ml_prelu`
  - `test_ml_prelu_q16_basic`, `test_ml_quant_bounds`, `test_ml_quant_bounds_bit_gt_30`
  - `test_ml_quant_boundsrom_minmax_basic`, `test_ml_quantize_basic`, `test_ml_relu_negative`
  - `test_ml_relu_positive`, `test_ml_requantize`, `test_ml_requantize_basic`
  - `test_ml_requantize_mul_shift`, `test_ml_requantize_mul_shift_basic`
  - `test_ml_selu_approx_q16_basic`, `test_ml_selu_branches`, `test_ml_selu_coverage`
  - `test_ml_sigmoid_approx_q16_basic`, `test_ml_sigmoid_branches`, `test_ml_softmax_den`
  - `test_ml_softmax_den_coverage`, `test_ml_softmax_den_step_basic`
  - `test_ml_softmax_den_step_large_diff`, `test_ml_softmax_prob_large_diff`
  - `test_ml_softmax_prob_q16_basic`, `test_ml_softplus_approx_q16_basic`
  - `test_ml_softplus_very_negative`, `test_ml_swish_approx_q16_basic`, `test_ml_swish_gelu`
  - `test_ml_tanh_approx_q16_basic`, `test_ml_tanh_branches`, `test_ml_topk_coverage`
  - `test_ml_topk_insert`, `test_ml_topk_insert_basic`, `test_ml_topk_insert_partial`
  - `test_ml_topk_threshold_basic`

- `ML_002` -- NULL pointer rejection
  - `test_ml_attention_dot_step_null`, `test_ml_attention_null`, `test_ml_batchnorm_q16_null`
  - `test_ml_conv1d_mac_step_null`, `test_ml_cosine_dot_step_q16_null`, `test_ml_depthwise_dot_null`
  - `test_ml_depthwise_dot_step_null`, `test_ml_dequantize_null`, `test_ml_gradient_clip_null`
  - `test_ml_huber_loss_step_null`, `test_ml_int8_mac_null`, `test_ml_l1_step_null`
  - `test_ml_l2_sq_step_null`, `test_ml_layernorm_mean_step_null`, `test_ml_layernorm_var_step_null`
  - `test_ml_mae_loss_step_null`, `test_ml_manhattan_step_null`, `test_ml_minmax_normalize_q16_null`
  - `test_ml_mse_loss_step_null`, `test_ml_pool_avg_step_null`, `test_ml_pos_encoding_q16_null`
  - `test_ml_quant_bounds_null`, `test_ml_quant_bounds_null_zp`
  - `test_ml_quant_boundsrom_minmax_null`, `test_ml_quantize_null`
  - `test_ml_requantize_mul_shift_null`, `test_ml_requantize_null`, `test_ml_softmax_den_step_null`
  - `test_ml_softmax_prob_q16_null`, `test_ml_topk_insert_null`

- `ML_003` -- Overflow/error detection
  - `test_ml_argmax3_argmax4_batchnorm_q16_conv1d_mac_step_overflow`
  - `test_ml_attention_dot_overflow`, `test_ml_batchnorm_neg_only_overflow`
  - `test_ml_batchnorm_overflow`, `test_ml_conv1d_mac_overflow`
  - `test_ml_conv1d_mac_step_neg_overflow`, `test_ml_conv1d_mac_step_overflow`
  - `test_ml_cosine_dot_neg_overflow`, `test_ml_cosine_dot_overflow`
  - `test_ml_cosine_dot_step_neg_overflow`, `test_ml_cosine_dot_step_overflow`
  - `test_ml_dequantize_overflow`, `test_ml_error_paths`, `test_ml_int8_mac_neg_overflow`
  - `test_ml_int8_mac_overflow`, `test_ml_l1_neg_overflow`, `test_ml_l1_overflow`
  - `test_ml_l1_step_neg_overflow`, `test_ml_l1_step_overflow`, `test_ml_l1_step_pos_overflow`
  - `test_ml_l2_sq_overflow`, `test_ml_l2_sq_step_neg_overflow`, `test_ml_l2_sq_step_overflow`
  - `test_ml_l2_sq_step_pos_overflow`, `test_ml_layernorm_var_overflow`
  - `test_ml_layernorm_var_step_neg_overflow`, `test_ml_layernorm_var_step_overflow`
  - `test_ml_layernorm_var_step_pos_overflow`, `test_ml_manhattan_neg_overflow`
  - `test_ml_manhattan_overflow`, `test_ml_manhattan_step_neg_overflow`
  - `test_ml_manhattan_step_overflow`, `test_ml_mse_loss_overflow`
  - `test_ml_mse_loss_step_neg_overflow`, `test_ml_mse_loss_step_overflow`
  - `test_ml_mse_loss_step_pos_overflow`, `test_ml_mse_overflow`
  - `test_ml_negative_overflow_and_domain_paths`, `test_ml_pool_avg_count_zero`
  - `test_ml_pos_encoding_q16_edge_zero_even_exact`, `test_ml_pos_encoding_q16_edge_zero_odd_exact`
  - `test_ml_positive_overflow_paths`, `test_ml_quantize_overflow`, `test_ml_relu_zero`
  - `test_ml_requantize_mul_shift_neg`, `test_ml_requantize_overflow`
  - `test_ml_sigmoid_approx_q16_edge_neg_one_floor_exact`
  - `test_ml_softmax_prob_q16_edge_clamp_to_zero_exact`
  - `test_ml_tanh_approx_q16_edge_neg_one_floor_exact`

- `ML_004` -- Boundary value correctness
  - `test_ml_argmax3_a_is_max`, `test_ml_argmax3_a_max_all`, `test_ml_argmax3_a_max_b_second`
  - `test_ml_argmax3_b_max`, `test_ml_argmax4_edge_all_equal_returns_first`, `test_ml_clamp_paths`
  - `test_ml_hard_sigmoid_saturate_high`, `test_ml_hard_sigmoid_saturate_low`
  - `test_ml_hard_tanh_saturate_high`, `test_ml_hard_tanh_saturate_low`
  - `test_ml_int8_dot4_edge_sign_extend_exact`, `test_ml_minmax_normalize_min_eq_max`
  - `test_ml_pool_avg_step_edge_weighted_average_exact`, `test_ml_pool_max_step_basic`
  - `test_ml_prelu_q16_edge_half_slope_exact`, `test_ml_quant_bounds_from_minmax_edge_u8_exact`
  - `test_ml_quant_bounds_max_le_min`, `test_ml_requantize_mul_shift_edge_half_then_shift_exact`
  - `test_ml_selu_approx_q16_edge_saturation_exact`
  - `test_ml_softmax_den_step_edge_large_negative_diff_passthrough`

### si32_multiprecision

**Test file:** `test_si32_multiprecision.c` -- **183 tests**

#### Requirement Coverage -- si32_multiprecision

- `MP_001` -- Correct computation for valid inputs
  - `test_mp_add_basic`, `test_mp_add_copy_ct_eq_divrem_word_mixed`
  - `test_mp_add_copy_divrem_word_effective_len_coverage`, `test_mp_add_mod`
  - `test_mp_add_mod_basic`, `test_mp_add_mod_carry`, `test_mp_add_mod_equal_modulus`
  - `test_mp_add_mod_reduction`, `test_mp_barrett_coverage`, `test_mp_barrett_reduce`
  - `test_mp_barrett_reduce_basic`, `test_mp_barrett_reduce_bit_len_cmp_copy_mixed`
  - `test_mp_barrett_reduce_equal_case`, `test_mp_bit_len_basic`, `test_mp_cmp_equal`
  - `test_mp_cmp_left_greater`, `test_mp_cmp_left_longer`, `test_mp_cmp_left_shorter`
  - `test_mp_cmp_less`, `test_mp_copy_basic`, `test_mp_ct_eq_no`, `test_mp_ct_eq_yes`
  - `test_mp_ct_ops`, `test_mp_ct_select_basic`, `test_mp_ct_swap_basic`, `test_mp_ct_swap_false`
  - `test_mp_divrem_coverage`, `test_mp_divrem_errors`, `test_mp_divrem_word`
  - `test_mp_divrem_word_quotient`, `test_mp_divrem_word_short_quotient_buffer`
  - `test_mp_effective_len_basic`, `test_mp_from_be_bytes`, `test_mp_from_be_bytes_excess`
  - `test_mp_from_le_bytes`, `test_mp_from_le_bytes_excess`, `test_mp_from_le_bytes_valid`
  - `test_mp_gcd_basic`, `test_mp_gcd_coverage`, `test_mp_len_coverage`, `test_mp_mod_ops`
  - `test_mp_mod_word`, `test_mp_mod_word_basic`, `test_mp_mod_word_simple`
  - `test_mp_montgomery_reduce`, `test_mp_montgomery_reduce_basic`
  - `test_mp_montgomery_reduce_equal_case`, `test_mp_mul_schoolbook_basic`
  - `test_mp_mul_schoolbook_carry`, `test_mp_normalize_basic`, `test_mp_powmod_word_basic`
  - `test_mp_shift_errors`, `test_mp_shift_left_bits_basic`
  - `test_mp_shift_left_bits_shift_negative`, `test_mp_shift_left_bits_shift_too_large`
  - `test_mp_shift_right_bits_basic`, `test_mp_shift_right_bits_shift_32`
  - `test_mp_shift_right_negative_count`, `test_mp_shift_right_shift_32`, `test_mp_shr_bad_shift`
  - `test_mp_square`, `test_mp_square_basic`, `test_mp_square_schoolbook_basic`, `test_mp_sub_basic`
  - `test_mp_sub_borrow`, `test_mp_sub_mod_basic`, `test_mp_sub_mod_borrow`
  - `test_mp_sub_mod_no_borrow`, `test_mp_sub_underflow`, `test_mp_test_bit_basic`
  - `test_mp_test_bit_out_of_range`, `test_mp_to_be_bytes`, `test_mp_to_be_bytes_basic`
  - `test_mp_to_be_bytes_excess`, `test_mp_to_be_bytes_padding`, `test_mp_to_le_bytes`
  - `test_mp_to_le_bytes_basic`, `test_mp_to_le_bytes_padding_branch`, `test_mprom_be_bytes_basic`
  - `test_mprom_le_bytes_basic`

- `MP_002` -- NULL pointer rejection
  - `test_mp_add_mod_null`, `test_mp_add_mod_null_modulus`, `test_mp_add_mod_null_result`
  - `test_mp_add_mod_null_right`, `test_mp_add_null`, `test_mp_add_null_carry`
  - `test_mp_add_null_left`, `test_mp_add_null_result`, `test_mp_barrett_null_modulus`
  - `test_mp_barrett_null_result`, `test_mp_barrett_null_temp`, `test_mp_barrett_reduce_null`
  - `test_mp_bit_len_null`, `test_mp_copy_null`, `test_mp_ct_is_zero_null`, `test_mp_ct_select_null`
  - `test_mp_ct_swap_null`, `test_mp_effective_len_null`, `test_mp_gcd_null`, `test_mp_gcd_null_a`
  - `test_mp_gcd_null_b`, `test_mp_gcd_null_result`, `test_mp_mod_word_null`
  - `test_mp_mod_word_null_bv2`, `test_mp_montgomery_reduce_null`, `test_mp_mul_null`
  - `test_mp_mul_schoolbook_null`, `test_mp_normalize_null`, `test_mp_null_checks`
  - `test_mp_powmod_word_null`, `test_mp_shift_left_bits_null`, `test_mp_shift_left_null_carry`
  - `test_mp_shift_right_bits_null`, `test_mp_square_schoolbook_null`, `test_mp_sub_mod_null`
  - `test_mp_sub_mod_null_modulus`, `test_mp_sub_mod_null_result`, `test_mp_sub_mod_null_right`
  - `test_mp_sub_null`, `test_mp_sub_null_borrow`, `test_mp_sub_null_result`
  - `test_mp_test_bit_null`, `test_mp_to_be_bytes_null`, `test_mp_to_le_bytes_null`
  - `test_mp_zero_null`, `test_mprom_be_bytes_null`, `test_mprom_le_bytes_null`

- `MP_003` -- Overflow/error detection
  - `test_mp_add_count_zero`, `test_mp_add_left_count_zero`
  - `test_mp_add_mod_barrett_reduce_bit_len_cmp_overflow`, `test_mp_add_result_count_zero`
  - `test_mp_add_right_count_zero`, `test_mp_barrett_reduce_bit_len_cmp_ct_is_zero_mixed`
  - `test_mp_cmp_left_count_neg`, `test_mp_cmp_neg_count`, `test_mp_cmp_right_count_neg`
  - `test_mp_ct_is_zero_basic`, `test_mp_ct_is_zero_count_zero`, `test_mp_divrem_word_zero_divisor`
  - `test_mp_error_paths`, `test_mp_from_be_byte_count_zero`, `test_mp_from_be_bytes_count_zero`
  - `test_mp_from_le_byte_count_zero`, `test_mp_from_le_bytes_count_zero`
  - `test_mp_from_le_bytes_invalid`, `test_mp_from_le_bytes_limb_zero`, `test_mp_is_zero_no`
  - `test_mp_is_zero_yes`, `test_mp_mod_word_zero_divisor`
  - `test_mp_mul_schoolbook_result_count_zero`, `test_mp_mul_schoolbook_right_count_zero`
  - `test_mp_shift_left_invalid`, `test_mp_shift_left_invalid_shift`, `test_mp_shift_left_zero`
  - `test_mp_shift_right_bits_neg_shift`, `test_mp_shift_right_shift_invalid`
  - `test_mp_shift_right_zero`, `test_mp_shr_neg_shift`, `test_mp_sub_count_zero`
  - `test_mp_sub_left_count_zero`, `test_mp_sub_result_count_zero`, `test_mp_sub_right_count_zero`
  - `test_mp_to_be_bytes_count_zero`, `test_mp_to_be_bytes_zero_byte_count`
  - `test_mp_to_be_limb_count_zero`, `test_mp_to_le_bytes_count_zero`
  - `test_mp_to_le_limb_count_zero`, `test_mp_zero_basic`

- `MP_004` -- Boundary value correctness
  - `test_mp_add_edge_single_limb_carry_out_exact`, `test_mp_add_mod_wrap`
  - `test_mp_barrett_reduce_edge_no_reduction_exact`, `test_mp_bit_len_edge_msb_32_exact`
  - `test_mp_ct_select_edge_take_right_exact`, `test_mp_divrem_word_edge_two_limb_exact`
  - `test_mp_from_be_bytes_edge_unaligned_exact`
  - `test_mp_gcd_edge_multilimb_stub_copies_left_exact`, `test_mp_gcd_edge_single_limb_exact`
  - `test_mp_montgomery_reduce_edge_no_reduction_exact`
  - `test_mp_mul_schoolbook_edge_carry_propagation_exact`, `test_mp_powmod_word_edge_exact`
  - `test_mp_shift_left_bits_edge_cross_limb_exact`
  - `test_mp_shift_right_bits_edge_cross_limb_exact`
  - `test_mp_sub_edge_single_limb_borrow_out_exact`

### si32_nav

**Test file:** `test_si32_nav.c` -- **82 tests**

#### Requirement Coverage -- si32_nav

- `NAV_001` -- Correct computation for valid inputs
  - `test_nav_bearing_approx_course_deviation_et_al_mixed`, `test_nav_bearing_approx_q3`
  - `test_nav_bearing_ne`, `test_nav_bearing_negative`, `test_nav_bearing_north`
  - `test_nav_bearing_nw`, `test_nav_bearing_paths`, `test_nav_bearing_se`
  - `test_nav_bearing_se_quadrant`, `test_nav_bearing_sw`, `test_nav_cos_90`
  - `test_nav_cross_track_paths`, `test_nav_dead_reckon_negative_exact_q16`
  - `test_nav_dead_reckon_negative_fractional`, `test_nav_dead_reckon_step_basic`
  - `test_nav_doppler_speed_basic`, `test_nav_geofence_circle_inside`
  - `test_nav_geofence_circle_outside`, `test_nav_geofence_inside`, `test_nav_geofence_outside`
  - `test_nav_geofence_paths`, `test_nav_geofence_rect_inside`, `test_nav_geofence_rect_outside`
  - `test_nav_geofence_rect_outside_below`, `test_nav_geofence_rect_outside_bv2`
  - `test_nav_geofence_rect_outside_left`, `test_nav_geofence_rect_swapped`
  - `test_nav_heading_rate_basic`, `test_nav_ned_to_body_2d_basic`
  - `test_nav_ned_to_body_negative_fractional`, `test_nav_sin_90`, `test_nav_sin_cos_paths`
  - `test_nav_trip_distance_step_basic`, `test_nav_wp_reached_no`, `test_nav_wp_reached_yes`
  - `test_navlat_earth_dist_basic`

- `NAV_002` -- NULL pointer rejection
  - `test_nav_bearing_null`, `test_nav_cos_null`, `test_nav_course_deviation_null`
  - `test_nav_cross_track_error_null`, `test_nav_dead_reckon_step_null`
  - `test_nav_doppler_speed_null`, `test_nav_heading_rate_null`, `test_nav_ned_to_body_2d_null`
  - `test_nav_ned_to_body_null_x`, `test_nav_ned_to_body_null_y`, `test_nav_null_errors`
  - `test_nav_position_error_null`, `test_nav_sin_null`, `test_nav_trip_distance_step_null`
  - `test_navlat_earth_dist_null`

- `NAV_003` -- Overflow/error detection
  - `test_nav_bearing_approx_cos_q16_course_deviation_cross_track_error_overflow`
  - `test_nav_bearing_approx_cross_track_error_position_error_sin_q16_mixed`
  - `test_nav_bearing_approx_cross_track_error_sin_q16_trip_distance_step_mixed`
  - `test_nav_bearing_approx_cross_track_error_sin_q16_wp_reached_mixed`, `test_nav_cos_zero`
  - `test_nav_course_deviation_edge_wrap_neg_one_exact`, `test_nav_course_deviation_zero`
  - `test_nav_cross_track_error_basic`, `test_nav_cross_track_error_edge_horizontal_positive_exact`
  - `test_nav_cross_track_error_valid`, `test_nav_cross_track_zero_len`
  - `test_nav_dead_reckon_step_edge_heading_zero_exact`, `test_nav_position_error_edge_3_4_5_exact`
  - `test_nav_position_error_edge_7_24_25_exact`, `test_nav_position_error_zero`
  - `test_nav_sin_q16_edge_neg_90_exact`, `test_nav_sin_zero`, `test_nav_trip_distance_neg_dt`
  - `test_nav_trip_distance_neg_speed`

- `NAV_004` -- Boundary value correctness
  - `test_nav_bearing_edge_east_axis_exact`, `test_nav_bearing_edge_ne_diagonal_exact`
  - `test_nav_bearing_edge_west_axis_exact`, `test_nav_cos_q16_edge_180_exact`
  - `test_nav_course_deviation_wrap`, `test_nav_doppler_speed_edge_3_4_5_exact`
  - `test_nav_edge_paths`, `test_nav_flat_earth_dist_edge_dlat_only_exact`
  - `test_nav_heading_rate_edge_wrap_exact`, `test_nav_ned_to_body_2d_edge_yaw_90_exact`
  - `test_nav_sin_clamp`, `test_nav_trip_distance_step_edge_saturates_exact`

### si32_network

**Test file:** `test_si32_network.c` -- **128 tests**

#### Requirement Coverage -- si32_network

- `NET_001` -- Correct computation for valid inputs
  - `test_net_bloom_index_basic`, `test_net_crc32c_step`, `test_net_dscp_class_basic`
  - `test_net_ecnield_basic`, `test_net_host_count_prefix1`, `test_net_host_count_prefix31`
  - `test_net_host_count_prefix32`, `test_net_in_subnet_no`, `test_net_in_subnet_paths`
  - `test_net_in_subnet_yes`, `test_net_inet_checksuminal_basic`, `test_net_ipv4_broadcast`
  - `test_net_ipv4_check_paths`, `test_net_ipv4_class_basic`, `test_net_ipv4_host_count_32`
  - `test_net_ipv4_host_count_basic`, `test_net_ipv4_is_link_local_basic`
  - `test_net_ipv4_is_loopback_basic`, `test_net_ipv4_is_multicast_basic`
  - `test_net_ipv4_is_reserved_all_ranges`, `test_net_ipv4_is_reserved_basic`
  - `test_net_ipv4_is_unicast_basic`, `test_net_ipv4_is_unicast_to_prefix_et_al_mixed`
  - `test_net_ipv4_mask_non_contiguous`, `test_net_ipv4_mask_noncontiguous`
  - `test_net_ipv4_moreragments_basic`, `test_net_ipv4_network`, `test_net_ipv4_octet_basic`
  - `test_net_ipv4_octet_oor`, `test_net_ipv4_pack_basic`, `test_net_ipv4ragment_offset_basic`
  - `test_net_is_multicast`, `test_net_is_private`, `test_net_is_private_10`
  - `test_net_is_private_public`, `test_net_joaat_step_basic`, `test_net_leaky_bucket_consume_basic`
  - `test_net_mask_noncontiguous`, `test_net_mask_paths`, `test_net_mask_to_prefix_24`
  - `test_net_mask_to_prefix_24_bv2`, `test_net_mask_to_prefix_all_ones`
  - `test_net_mask_to_prefix_valid`, `test_net_ones_complement_add`
  - `test_net_ones_complementold_basic`, `test_net_port_class_basic`, `test_net_port_class_negative`
  - `test_net_port_paths`, `test_net_port_valid_basic`, `test_net_prefix_to_mask_24`
  - `test_net_rfc1982_serial_cmp_basic`, `test_net_rto_step_basic`
  - `test_net_rtt_ewma_alpha_shift_negative`, `test_net_rtt_ewma_positive_alpha`
  - `test_net_rtt_ewma_step_basic`, `test_net_serial_cmp_less`, `test_net_tcp_ack_in_window_basic`
  - `test_net_tcp_ack_in_window_below_una`, `test_net_tcp_ack_in_window_false`
  - `test_net_tcp_ack_in_window_true`, `test_net_tcp_in_window_basic`, `test_net_tcp_paths`
  - `test_net_tcp_seq_cmp_basic`, `test_net_tcp_window_scale_basic`
  - `test_net_tcp_window_scale_over14`, `test_net_toeplitz_step_basic`
  - `test_net_token_bucket_no_cap`, `test_net_token_bucket_refill_basic`
  - `test_net_ttl_decrement_basic`, `test_net_ttl_decrement_expired`, `test_net_udp_length_ok_basic`
  - `test_net_udp_length_ok_false`, `test_net_udp_length_ok_mismatch`, `test_net_udp_length_ok_true`
  - `test_net_vlan_pcp_basic`, `test_net_vlan_pcp_negative`, `test_net_vlan_pcp_out_of_range`
  - `test_net_vlan_tag_pack`, `test_net_vlan_tag_pack_basic`, `test_net_vlan_tag_pack_pcp_oor`
  - `test_net_vlan_tag_pack_valid`, `test_net_vlan_tag_pack_vid_oor`
  - `test_net_vlan_tag_pack_vid_too_large`, `test_net_vlan_vid_basic`
  - `test_netlow_hash_5tuple_step_basic`

- `NET_002` -- NULL pointer rejection
  - `test_net_bloom_index_null`, `test_net_ipv4_host_count_null`, `test_net_ipv4_octet_null`
  - `test_net_ipv4ragment_offset_null`, `test_net_leaky_bucket_consume_null`
  - `test_net_mask_to_prefix_null`, `test_net_null_errors`, `test_net_prefix_to_mask_null`
  - `test_net_rfc1982_serial_cmp_null`, `test_net_rto_step_null`, `test_net_ttl_decrement_null`
  - `test_net_vlan_tag_pack_null`, `test_net_vlan_vid_null`

- `NET_003` -- Overflow/error detection
  - `test_net_bloom_index_ipv4_class_ipv4_is_unicast_to_prefix_overflow`
  - `test_net_host_count_invalid_33`, `test_net_host_count_invalid_neg`
  - `test_net_inet_checksum_final_edge_zero_exact`, `test_net_ipv4_octet_neg_index`
  - `test_net_leaky_bucket_neg_cost`, `test_net_mask_to_prefix_edge_zero_exact`
  - `test_net_mask_to_prefix_invalid`, `test_net_prefix_to_mask_edge_zero_exact`
  - `test_net_rtt_ewma_zero_alpha`, `test_net_serial_cmp_bits_zero`
  - `test_net_tcp_window_scale_invalid`, `test_net_toeplitz_zero_bit`
  - `test_net_vlan_tag_pack_invalid_pcp`, `test_net_vlan_tag_pack_invalid_vid`

- `NET_004` -- Boundary value correctness
  - `test_net_dscp_ecn_edge_extract_exact`, `test_net_ipv4_fragment_offset_edge_exact`
  - `test_net_ipv4_host_count_edge_24_exact`, `test_net_ipv4_octet_edge_last_octet_exact`
  - `test_net_leaky_bucket_consume_edge_refill_clamp_exact`
  - `test_net_ones_complement_add_edge_wrap_exact`, `test_net_prefix_to_mask_edge_32_exact`
  - `test_net_rfc1982_serial_cmp_edge_less_exact`, `test_net_rtt_ewma_alpha_shift_clamp`
  - `test_net_rtt_ewma_shift_clamp`, `test_net_rtt_ewma_step_edge_default_shift_exact`
  - `test_net_tcp_in_window_edge_wrap_exact`, `test_net_ttl_decrement_edge_one_exact`
  - `test_net_vlan_tag_pack_edge_exact`, `test_net_vlan_vid_edge_extract_exact`

### si32_number_theory

**Test file:** `test_si32_number_theory.c` -- **239 tests**

#### Requirement Coverage -- si32_number_theory

- `NTH_001` -- Correct computation for valid inputs
  - `test_nt_specific_paths`, `test_nth_addmod_basic`
  - `test_nth_addmod_bell_number_chinese_remainder_discrete_log_mixed`
  - `test_nth_addmod_binomial_count_factors_euler_totient_mixed`, `test_nth_addmod_negative`
  - `test_nth_bell_number_basic`, `test_nth_binomial_basic`
  - `test_nth_binomial_integer_partition_count_is_squarefree_modinv_mixed`
  - `test_nth_binomial_k_gt_n`, `test_nth_branch_coverage`, `test_nth_chinese_remainder_basic`
  - `test_nth_chinese_remainder_discrete_log_et_al_mixed`, `test_nth_chinese_remainder_domain2`
  - `test_nth_chinese_remainder_noncoprime`, `test_nth_chinese_remainder_nonpos`
  - `test_nth_chinese_remainder_not_coprime`, `test_nth_chinese_remainder_paths`
  - `test_nth_count_factors_one`, `test_nth_count_factors_paths`, `test_nth_countactors_basic`
  - `test_nth_crt3_basic`, `test_nth_crt3_paths`, `test_nth_crt_negative_remainder_adjust`
  - `test_nth_crt_non_coprime`, `test_nth_derangement_basic`, `test_nth_derangement_coverage`
  - `test_nth_derangement_large`, `test_nth_discrete_log_basic`, `test_nth_discrete_log_paths`
  - `test_nth_euler_totient_basic`, `test_nth_euler_totient_composite`
  - `test_nth_euler_totient_even_composite`, `test_nth_euler_totient_prime`
  - `test_nth_euler_totient_repeated`, `test_nth_factorial_basic`, `test_nth_factorial_large`
  - `test_nth_fibonacci_basic`, `test_nth_fibonacci_mod_coverage`, `test_nth_gcd3_basic`
  - `test_nth_gcd_basic`, `test_nth_gcd_coprime`, `test_nth_gcd_ext_basic`
  - `test_nth_gcd_ext_coprime`, `test_nth_gcd_ext_negative`, `test_nth_gcd_ext_negative_bv2`
  - `test_nth_gf256_mul_basic`, `test_nth_gf256_mul_paths`, `test_nth_integer_partition_count_basic`
  - `test_nth_is_abundant_basic`, `test_nth_is_coprime_no`, `test_nth_is_coprime_yes`
  - `test_nth_is_deficient_basic`, `test_nth_is_perfect_number_basic`, `test_nth_is_prime_edges`
  - `test_nth_is_prime_even`, `test_nth_is_prime_no`, `test_nth_is_prime_small_primes`
  - `test_nth_is_prime_two`, `test_nth_is_prime_yes`, `test_nth_is_squarefree_4`
  - `test_nth_is_squarefree_basic`, `test_nth_isqrt_exact_basic`, `test_nth_isqrt_exact_not_perfect`
  - `test_nth_isqrt_exact_paths`, `test_nth_jacobi_a_negative`, `test_nth_jacobi_n_even`
  - `test_nth_jacobi_n_one`, `test_nth_jacobi_paths`, `test_nth_jacobi_symbol_basic`
  - `test_nth_lcm3_basic`, `test_nth_lcm_basic`, `test_nth_legendre_paths`
  - `test_nth_legendre_symbol_basic`, `test_nth_lucas_basic`, `test_nth_lucas_coverage`
  - `test_nth_mobius_basic`, `test_nth_mobius_loop_false_then_true`, `test_nth_mobius_paths`
  - `test_nth_mobius_repeated`, `test_nth_mobius_square_factor_odd_prime`
  - `test_nth_mobius_squarefree`, `test_nth_modinv_basic`, `test_nth_modinv_domain2`
  - `test_nth_modinv_no_inverse`, `test_nth_modinv_not_invertible`
  - `test_nth_modinv_not_invertible_bv2`, `test_nth_modpow_ct_basic`, `test_nth_modpow_ct_paths`
  - `test_nth_mulmod_basic`, `test_nth_negmod_basic`, `test_nth_next_prev_prime_paths`
  - `test_nth_next_prime_basic`, `test_nth_next_prime_below2`, `test_nth_next_prime_below_two`
  - `test_nth_omega_basic`, `test_nth_omega_composite`, `test_nth_omega_even_composite`
  - `test_nth_omega_loop_false_then_true`, `test_nth_omega_paths`, `test_nth_omega_prime`
  - `test_nth_omega_repeated`, `test_nth_order_mod_basic`, `test_nth_order_mod_paths`
  - `test_nth_pentagonal_basic`, `test_nth_powmod_basic`, `test_nth_powmod_exp_negative`
  - `test_nth_powmod_paths`, `test_nth_prev_prime_basic`, `test_nth_prev_prime_not_found`
  - `test_nth_prev_prime_two`, `test_nth_prime_count_approx_basic`
  - `test_nth_prime_count_approx_small`, `test_nth_risingactorial_basic`
  - `test_nth_smallest_factor_even`, `test_nth_smallest_factor_odd`
  - `test_nth_smallest_factor_odd_composite`, `test_nth_smallest_factor_odd_prime`
  - `test_nth_smallest_factor_one`, `test_nth_smallest_factor_paths`
  - `test_nth_smallest_factor_prime`, `test_nth_smallestactor_basic`, `test_nth_stirling2_basic`
  - `test_nth_submod_basic`, `test_nth_submod_negative`, `test_nth_sum_of_divisors_basic`
  - `test_nth_sum_of_divisors_paths`, `test_nth_tetrahedral_basic`, `test_nth_tonelli_coverage`
  - `test_nth_tonelli_shanks_basic`, `test_nth_tonelli_shanks_multi_iter`
  - `test_nth_tonelli_shanks_paths`, `test_nth_tonelli_shanks_q_loop`
  - `test_nth_tonelli_shanks_s_gt_1`, `test_nth_tonelli_shanks_t_eq_1`
  - `test_nth_tonelli_shanks_valid`, `test_nth_tonelli_small`
  - `test_nth_totient_loop_false_then_true`, `test_nth_totient_one`, `test_nth_totient_paths`
  - `test_nth_totient_prime`, `test_nth_tribonacci_basic`, `test_nth_tribonacci_coverage`
  - `test_nthallingactorial_basic`, `test_nthibonacci_mod_basic`

- `NTH_002` -- NULL pointer rejection
  - `test_nth_addmod_null`, `test_nth_bell_number_null`, `test_nth_binomial_null`
  - `test_nth_chinese_remainder_null`, `test_nth_chinese_remainder_null_bv2`
  - `test_nth_countactors_null`, `test_nth_crt3_null`, `test_nth_crt3_null_bv2`
  - `test_nth_crt3_null_mod`, `test_nth_crt_null_mod`, `test_nth_derangement_null`
  - `test_nth_discrete_log_null`, `test_nth_euler_totient_null`, `test_nth_factorial_null`
  - `test_nth_fibonacci_null`, `test_nth_gcd_ext_null`, `test_nth_gcd_ext_null_bv2`
  - `test_nth_gcd_ext_null_x`, `test_nth_gcd_ext_null_y`, `test_nth_gcd_null`
  - `test_nth_gf256_mul_null`, `test_nth_integer_partition_count_null`, `test_nth_is_prime_null`
  - `test_nth_isqrt_exact_null`, `test_nth_jacobi_symbol_null`, `test_nth_lcm3_null`
  - `test_nth_lcm_null`, `test_nth_legendre_symbol_null`, `test_nth_lucas_null`
  - `test_nth_mobius_null`, `test_nth_modinv_null`, `test_nth_modpow_ct_null`
  - `test_nth_mulmod_null`, `test_nth_negmod_null`, `test_nth_next_prime_null`
  - `test_nth_omega_null`, `test_nth_order_mod_null`, `test_nth_pentagonal_null`
  - `test_nth_powmod_null`, `test_nth_prev_prime_null`, `test_nth_prime_count_approx_null`
  - `test_nth_risingactorial_null`, `test_nth_smallestactor_null`, `test_nth_stirling2_null`
  - `test_nth_submod_null`, `test_nth_sum_of_divisors_null`, `test_nth_tetrahedral_null`
  - `test_nth_tonelli_shanks_null`, `test_nth_tribonacci_null`, `test_nthallingactorial_null`
  - `test_nthibonacci_mod_null`

- `NTH_003` -- Overflow/error detection
  - `test_nt_overflow_paths`, `test_nth_addmod_domain`, `test_nth_bell_number_sum_overflow_path`
  - `test_nth_binomial_count_factors_euler_totient_factorial_overflow`, `test_nth_binomial_invalid`
  - `test_nth_binomial_overflow`, `test_nth_chinese_remainder_overflow`
  - `test_nth_count_factors_domain`, `test_nth_crt3_error_propagation`, `test_nth_crt_overflow`
  - `test_nth_derangement_overflow`, `test_nth_error_paths`, `test_nth_euler_totient_domain`
  - `test_nth_factorial_overflow`, `test_nth_factorial_zero`
  - `test_nth_falling_factorial_neg_underflow`, `test_nth_falling_factorial_overflow`
  - `test_nth_fibonacci_mod_zero`, `test_nth_fibonacci_overflow`, `test_nth_gcd_a_zero`
  - `test_nth_gcd_b_zero`, `test_nth_gf256_mul_zero`, `test_nth_lcm_overflow`
  - `test_nth_lcm_overflow_bv2`, `test_nth_lcm_zero_input`, `test_nth_lucas_overflow`
  - `test_nth_modpow_ct_domain`, `test_nth_mulmod_domain`, `test_nth_negmod_domain`
  - `test_nth_negmod_zero`, `test_nth_next_prime_overflow`, `test_nth_omega_domain`
  - `test_nth_powmod_domain`, `test_nth_rising_factorial_neg_k`
  - `test_nth_rising_factorial_neg_overflow`, `test_nth_rising_factorial_overflow`
  - `test_nth_smallest_factor_domain`, `test_nth_stirling2_overflow`, `test_nth_stirling2_zero_zero`
  - `test_nth_submod_domain`, `test_nth_totient_invalid`

- `NTH_004` -- Boundary value correctness
  - `test_nth_lcm_min_value`, `test_nth_powmod_edge_modulus_one_exact`
  - `test_number_theory_incremental_edge_wave`

### si32_numerics

**Test file:** `test_si32_numerics.c` -- **57 tests**

#### Requirement Coverage -- si32_numerics

- `NUM_001` -- Correct computation for valid inputs
  - `test_num_bisect_step_basic`, `test_num_chebyshev_eval_q16_basic`
  - `test_num_chebyshev_eval_q16_lookup_interp_q16_et_al_mixed`, `test_num_coverage`
  - `test_num_lookup_interp_q16_basic`, `test_num_newton_clamped_below`
  - `test_num_newton_clamped_lo`, `test_num_newton_clamped_step_q16_basic`
  - `test_num_newton_step_basic`, `test_num_piecewise_linear_basic`
  - `test_num_piecewise_linear_mixed`, `test_num_piecewise_linear_mixed_2`
  - `test_num_piecewise_paths`, `test_num_poly_derivative_eval_basic`, `test_num_poly_eval_basic`
  - `test_num_poly_eval_q16_basic`, `test_num_root_sign_change_basic`
  - `test_num_secant_step_q16_basic`, `test_num_simpson_step_q16_basic`
  - `test_num_trapezoid_step_basic`, `test_numinite_difforward_q16_basic`

- `NUM_002` -- NULL pointer rejection
  - `test_num_abs_error_null`, `test_num_bisect_step_null`, `test_num_chebyshev_eval_q16_null`
  - `test_num_chebyshev_eval_q16_null_coeffs`, `test_num_lookup_interp_q16_null`
  - `test_num_newton_clamped_step_q16_null`, `test_num_newton_step_null`, `test_num_null_errors`
  - `test_num_piecewise_linear_null`, `test_num_piecewise_null_ys`
  - `test_num_poly_derivative_eval_null`, `test_num_poly_derivative_null_coeffs`
  - `test_num_poly_eval_null_coeffs`, `test_num_poly_eval_null_coeffs_bv2`
  - `test_num_poly_eval_null_result`, `test_num_poly_eval_null_result_bv2`
  - `test_num_poly_eval_q16_null`, `test_num_rel_error_null_result`, `test_num_rel_error_q16_null`
  - `test_num_secant_step_q16_null`, `test_num_simpson_step_q16_null`
  - `test_num_trapezoid_step_null`, `test_numinite_difforward_q16_null`

- `NUM_003` -- Overflow/error detection
  - `test_num_abs_error_basic`, `test_num_abs_error_bisect_step_forward_q16_step_q16_overflow`
  - `test_num_abs_error_negative`, `test_num_abs_error_negative_bv2`
  - `test_num_poly_eval_negative_overflow_paths`, `test_num_poly_eval_positive_overflow_paths`
  - `test_num_rel_error_neg_diff`, `test_num_rel_error_negative_expected`
  - `test_num_rel_error_q16_basic`, `test_num_rel_error_small`, `test_num_rel_error_zero`

- `NUM_004` -- Boundary value correctness
  - `test_num_chebyshev_eval_q16_edge_t2_half_exact`, `test_numerics_incremental_edge_wave`

### si32_physics

**Test file:** `test_si32_physics.c` -- **156 tests**

#### Requirement Coverage -- si32_physics

- `PHY_001` -- Correct computation for valid inputs
  - `test_phy_aabb_full_overlap`, `test_phy_aabb_no_overlap_b_above`
  - `test_phy_aabb_no_overlap_b_left`, `test_phy_aabb_no_overlap_x`, `test_phy_aabb_no_overlap_y`
  - `test_phy_aabb_no_y_overlap`, `test_phy_aabb_overlap_basic`, `test_phy_aabb_x_separated`
  - `test_phy_air_mass_flow_angle_approx_q16_et_al_mixed`, `test_phy_air_masslow_basic`
  - `test_phy_angle_approx_q16_basic`, `test_phy_angle_approx_q16_displacement_q16_et_al_coverage`
  - `test_phy_brake_margin_ok_basic`, `test_phy_braking_distance_basic`
  - `test_phy_center_of_mass_1d_basic`, `test_phy_centripetal_accel_basic`
  - `test_phy_centripetal_accel_damped_spring_force_et_al_mixed`, `test_phy_circle_overlap_basic`
  - `test_phy_collision_errors`, `test_phy_coverage`, `test_phy_damped_springorce_basic`
  - `test_phy_displacement_basic`, `test_phy_distance_point_line_sq_basic`
  - `test_phy_dragorce_scaled_basic`, `test_phy_elastic_collision_1d_basic`
  - `test_phy_electric_power_basic`, `test_phy_euler_step`, `test_phy_euler_step_q16_basic`
  - `test_phy_gravitational_pe_basic`, `test_phy_gravitational_pe_large`
  - `test_phy_gravity_scaled_basic`, `test_phy_gyro_drift_integrate_basic`
  - `test_phy_headway_time_q16_basic`, `test_phy_impulse_q16_basic`, `test_phy_kinetic_energy_large`
  - `test_phy_kinetic_energy_negative_v`, `test_phy_kinetic_energy_normal`
  - `test_phy_kinetic_energy_q16_basic`, `test_phy_kinetic_energy_q16_mixed`
  - `test_phy_line_segment_side_basic`, `test_phy_load_transfer_q16_basic`, `test_phy_misc_errors`
  - `test_phy_momentum_basic`, `test_phy_newton_cooling`, `test_phy_ohms_law_basic`
  - `test_phy_point_in_aabb_basic`, `test_phy_point_in_circle_basic`, `test_phy_point_not_in_aabb_y`
  - `test_phy_powerrom_torque_speed_basic`, `test_phy_pressureorce_basic`
  - `test_phy_projectile_height_basic`, `test_phy_projectile_peak_time_basic`
  - `test_phy_rc_charge_time_basic`, `test_phy_slip_angle_approx_basic`
  - `test_phy_spring_force_basic`, `test_phy_state_decode_basic`, `test_phy_state_encode_basic`
  - `test_phy_symplectic_euler_step_q16_basic`, `test_phy_thermal_rc_step_q16_basic`
  - `test_phy_time_to_stop_basic`, `test_phy_torqueromorce_basic`, `test_phy_velocity_basic`
  - `test_phy_verlet_step`, `test_phy_verlet_step_q16_basic`, `test_phy_wheel_slip_ratio_q16_basic`
  - `test_phyrictionorce_basic`, `test_physics_aabb_overlap_angle_approx_q16_et_al_mixed`

- `PHY_002` -- NULL pointer rejection
  - `test_phy_air_masslow_null`, `test_phy_angle_approx_q16_null`, `test_phy_braking_distance_null`
  - `test_phy_center_of_mass_1d_null`, `test_phy_centripetal_accel_null`
  - `test_phy_damped_springorce_null`, `test_phy_displacement_null`
  - `test_phy_distance_point_line_sq_null`, `test_phy_dragorce_scaled_null`
  - `test_phy_elastic_collision_1d_null`, `test_phy_elastic_collision_null`
  - `test_phy_elastic_collision_null_v2out`, `test_phy_electric_power_null`
  - `test_phy_euler_step_q16_null`, `test_phy_gravitational_pe_null`, `test_phy_gravity_scaled_null`
  - `test_phy_gyro_drift_integrate_null`, `test_phy_headway_time_q16_null`
  - `test_phy_impulse_q16_null`, `test_phy_kinetic_energy_q16_null`
  - `test_phy_load_transfer_q16_null`, `test_phy_momentum_null`, `test_phy_null_checks`
  - `test_phy_ohms_law_null`, `test_phy_powerrom_torque_speed_null`, `test_phy_pressureorce_null`
  - `test_phy_projectile_height_null`, `test_phy_projectile_peak_time_null`
  - `test_phy_rc_charge_time_null`, `test_phy_slip_angle_approx_null`, `test_phy_spring_force_null`
  - `test_phy_state_decode_null`, `test_phy_state_decode_null_state_id`
  - `test_phy_symplectic_euler_null`, `test_phy_symplectic_euler_null_vout`
  - `test_phy_symplectic_euler_step_q16_null`, `test_phy_thermal_rc_step_q16_null`
  - `test_phy_time_to_stop_null`, `test_phy_torqueromorce_null`, `test_phy_velocity_null`
  - `test_phy_verlet_step_q16_null`, `test_phy_wheel_slip_ratio_q16_null`
  - `test_phyrictionorce_null`

- `PHY_003` -- Overflow/error detection
  - `test_phy_aabb_overlap_air_mass_flow_et_al_overflow`, `test_phy_angle_approx_zero`
  - `test_phy_angle_neg_dx`, `test_phy_center_mass_neg_mass`, `test_phy_center_of_mass_m1_zero`
  - `test_phy_center_of_mass_m2_neg`, `test_phy_center_of_mass_m_zero`
  - `test_phy_center_of_mass_mass_zero`, `test_phy_centripetal_r_zero`
  - `test_phy_damped_spring_overflow`, `test_phy_displacement_overflow_neg`
  - `test_phy_drag_neg_speed`, `test_phy_elastic_collision_m1_zero`
  - `test_phy_elastic_collision_mass_zero`, `test_phy_elastic_collision_neg_mass`
  - `test_phy_elastic_m1_zero`, `test_phy_elastic_m2_zero`, `test_phy_error_paths`
  - `test_phy_euler_and_drag_overflow_paths`, `test_phy_grav_pe_h_zero_success`
  - `test_phy_grav_pe_i32_negative_overflow`, `test_phy_grav_pe_i64_overflow`
  - `test_phy_grav_pe_i64_overflow_h_negative`, `test_phy_grav_pe_i64_overflow_neg_mg`
  - `test_phy_grav_pe_i64_overflow_neg_mg_h_negative`
  - `test_phy_grav_pe_neg_mg_h_negative_no_i64_overflow`, `test_phy_grav_pe_overflow`
  - `test_phy_gravitational_pe_i32_overflow`, `test_phy_gravitational_pe_overflow`
  - `test_phy_gravitational_pe_result_overflow`, `test_phy_gravity_dist_zero`
  - `test_phy_kinetic_energy_overflow`, `test_phy_momentum_overflow_neg`
  - `test_phy_overflow_divzero`, `test_phy_projectile_height_overflow_neg`
  - `test_phy_projectile_peak_time_g_zero`, `test_phy_spring_force_overflow_neg`
  - `test_phy_spring_overflow`, `test_phy_state_decode_overflow`, `test_phy_state_encode_invalid`
  - `test_phy_velocity_overflow`, `test_physics_angle_zero`, `test_physics_spring_overflow`

- `PHY_004` -- Boundary value correctness
  - `test_phy_edge_paths`, `test_phy_elastic_collision_edge_equal_mass_velocity_swap_exact`
  - `test_physics_incremental_edge_wave`

### si32_power

**Test file:** `test_si32_power.c` -- **77 tests**

#### Requirement Coverage -- si32_power

- `PWR_001` -- Correct computation for valid inputs
  - `test_pwr_budget_consume_basic`, `test_pwr_budget_consume_underflow`
  - `test_pwr_budget_replenish_basic`, `test_pwr_budget_replenish_cap`
  - `test_pwr_budget_replenish_cell_balance_ok_energy_step_inrush_ok_mixed`
  - `test_pwr_budget_replenish_cell_balance_ok_et_al_mixed`, `test_pwr_budget_replenish_edges`
  - `test_pwr_budget_replenish_near_cap`, `test_pwr_cell_balance_ok_basic`
  - `test_pwr_cell_voltage_ok_high`, `test_pwr_cell_voltage_ok_low`
  - `test_pwr_cell_voltage_ok_too_high`, `test_pwr_cell_voltage_ok_too_low`
  - `test_pwr_cell_voltage_ok_yes`, `test_pwr_cell_voltage_ok_yes_bv2`
  - `test_pwr_coulomb_step_basic`, `test_pwr_cutoff_holdoff_basic`, `test_pwr_cutoff_holdoff_multi`
  - `test_pwr_energy_step_basic`, `test_pwr_energy_step_edges`, `test_pwr_inrush_both_exceeded`
  - `test_pwr_inrush_ok_basic`, `test_pwr_low_soc_warning_basic`, `test_pwr_low_soc_warning_cases`
  - `test_pwr_pack_temp_ok_high`, `test_pwr_pack_temp_ok_low`, `test_pwr_pack_temp_ok_yes`
  - `test_pwr_pack_temperature_ok_basic`, `test_pwr_soc_permille_basic`
  - `test_pwr_soc_permille_edges`, `test_pwr_soc_permille_full`, `test_pwr_soc_permille_over_1000`
  - `test_pwr_soh_estimate_basic`, `test_pwr_soh_estimate_edges`, `test_pwr_temp_below`
  - `test_pwr_thermal_derate_basic`, `test_pwr_thermal_derate_edges`, `test_pwr_vi_to_mw_basic`
  - `test_pwr_vi_to_mw_null2`

- `PWR_002` -- NULL pointer rejection
  - `test_pwr_budget_consume_null`, `test_pwr_budget_replenish_null`, `test_pwr_cell_balance_null`
  - `test_pwr_coulomb_step_null`, `test_pwr_cutoff_holdoff_null`, `test_pwr_energy_step_null`
  - `test_pwr_energy_step_null_bv2`, `test_pwr_low_soc_warning_null`, `test_pwr_soc_null`
  - `test_pwr_soc_permille_null`, `test_pwr_soh_estimate_null`, `test_pwr_thermal_derate_null`
  - `test_pwr_thermal_derate_null_bv2`, `test_pwr_vi_to_mw_null`, `test_pwr_vi_to_mw_null_bv2`

- `PWR_003` -- Overflow/error detection
  - `test_pwr_cell_balance_count_zero_nonnull`, `test_pwr_coulomb_add_overflow`
  - `test_pwr_coulomb_mul_overflow`, `test_pwr_coulomb_overflow`, `test_pwr_coulomb_overflow_bv2`
  - `test_pwr_coulomb_step_delta_neg_overflow`, `test_pwr_coulomb_step_delta_overflow`
  - `test_pwr_coulomb_step_overflow`, `test_pwr_coulomb_step_sum_neg_overflow`
  - `test_pwr_coulomb_step_sum_overflow`, `test_pwr_energy_add_overflow`
  - `test_pwr_energy_mul_overflow`, `test_pwr_energy_step_neg_overflow`
  - `test_pwr_energy_step_overflow`, `test_pwr_energy_step_sum_neg_overflow`
  - `test_pwr_soc_permille_zero_cap`, `test_pwr_soh_estimate_zero`, `test_pwr_thermal_derate_zero`
  - `test_pwr_vi_to_mw_overflow`

- `PWR_004` -- Boundary value correctness
  - `test_power_incremental_edge_wave`, `test_pwr_cutoff_saturated`, `test_pwr_thermal_derate_clamp`
  - `test_pwr_thermal_derate_edge_no_excess_temp_exact`

#### Function-Level Requirement Coverage -- si32_power

- `PWR_005` -- `si32_pwr_budget_replenish_f` SHALL add a replenishment amount to the current budget without exceeding the capacity ceiling, and SHALL return `SI32_ERROR_DOMAIN` for negative replenishment or non-positive capacity.
  - `test_pwr_budget_replenish_null`, `test_pwr_coulomb_overflow`, `test_pwr_coulomb_step_overflow`
  - `test_pwr_coulomb_step_sum_overflow`, `test_pwr_energy_step_overflow`
  - `test_pwr_low_soc_warning_cases`, `test_pwr_soc_permille_edges`
  - `test_pwr_soc_permille_over_1000`, `test_pwr_soh_estimate_basic`, `test_pwr_soh_estimate_edges`
  - `test_pwr_soh_estimate_null`

- `PWR_006` -- `si32_pwr_energy_step_f` SHALL correctly integrate power over time (mW × ms → μJ) and SHALL detect accumulation overflow.
  - `test_pwr_budget_replenish_basic`, `test_pwr_budget_replenish_edges`
  - `test_pwr_budget_replenish_null`, `test_pwr_coulomb_add_overflow`
  - `test_pwr_coulomb_mul_overflow`, `test_pwr_coulomb_step_delta_neg_overflow`
  - `test_pwr_coulomb_step_overflow`, `test_pwr_coulomb_step_sum_neg_overflow`
  - `test_pwr_cutoff_saturated`, `test_pwr_energy_mul_overflow`, `test_pwr_energy_step_null`
  - `test_pwr_low_soc_warning_cases`, `test_pwr_soc_null`, `test_pwr_soc_permille_edges`
  - `test_pwr_soh_estimate_edges`, `test_pwr_soh_estimate_zero`, `test_pwr_temp_below`
  - `test_pwr_vi_to_mw_null_bv2`

- `PWR_007` -- `si32_pwr_thermal_derate_f` SHALL compute the temperature-derated remaining capacity from nominal capacity, thermal coefficient, and temperature delta.
  - `test_pwr_budget_replenish_cap`, `test_pwr_budget_replenish_edges`
  - `test_pwr_budget_replenish_near_cap`, `test_pwr_cell_balance_count_zero_nonnull`
  - `test_pwr_coulomb_overflow_bv2`, `test_pwr_energy_step_basic`, `test_pwr_energy_step_edges`
  - `test_pwr_energy_step_neg_overflow`, `test_pwr_energy_step_null`
  - `test_pwr_energy_step_overflow`, `test_pwr_energy_step_sum_neg_overflow`
  - `test_pwr_low_soc_warning_cases`, `test_pwr_soc_permille_over_1000`
  - `test_pwr_thermal_derate_null`

- `PWR_008` -- `si32_pwr_inrush_ok_f` SHALL return `SI32_TRUE` when current is within limit or within the inrush time window, and `SI32_FALSE` when the inrush limit is exceeded.
  - `test_pwr_energy_add_overflow`, `test_pwr_energy_mul_overflow`, `test_pwr_low_soc_warning_cases`
  - `test_pwr_thermal_derate_basic`, `test_pwr_thermal_derate_null`

- `PWR_009` -- `si32_pwr_vi_to_mw_f` SHALL correctly compute milliwatts from millivolts and milliamps without signed overflow.
  - `test_pwr_budget_consume_basic`, `test_pwr_budget_consume_null`
  - `test_pwr_budget_consume_underflow`, `test_pwr_energy_step_edges`
  - `test_pwr_low_soc_warning_cases`, `test_pwr_pack_temp_ok_yes`, `test_pwr_soc_null`
  - `test_pwr_soc_permille_zero_cap`, `test_pwr_thermal_derate_edges`, `test_pwr_vi_to_mw_null`

- `PWR_010` -- `si32_pwr_cell_balance_ok_f` SHALL scan all cell voltages and return `SI32_FALSE` if any cell deviates from the mean by more than the maximum permitted deviation.
  - `test_pwr_coulomb_step_sum_neg_overflow`, `test_pwr_energy_add_overflow`
  - `test_pwr_energy_step_sum_neg_overflow`, `test_pwr_inrush_both_exceeded`
  - `test_pwr_inrush_ok_basic`, `test_pwr_low_soc_warning_cases`, `test_pwr_soh_estimate_edges`
  - `test_pwr_thermal_derate_basic`

- `PWR_011` -- `si32_pwr_pack_temperature_ok_f` SHALL return `SI32_TRUE` when temperature is within [low_limit_mc, high_limit_mc] and `SI32_FALSE` otherwise.
  - `test_pwr_cell_balance_null`, `test_pwr_cell_balance_ok_basic`, `test_pwr_cell_voltage_ok_high`
  - `test_pwr_cell_voltage_ok_yes_bv2`, `test_pwr_inrush_both_exceeded`, `test_pwr_inrush_ok_basic`
  - `test_pwr_pack_temp_ok_high`, `test_pwr_pack_temp_ok_low`

- `PWR_012` -- `si32_pwr_soh_estimate_f` SHALL compute the permille ratio of measured capacity to rated capacity and SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero rated capacity.
  - `test_pwr_budget_consume_underflow`, `test_pwr_soh_estimate_null`
  - `test_pwr_thermal_derate_edges`, `test_pwr_vi_to_mw_basic`, `test_pwr_vi_to_mw_null`
  - `test_pwr_vi_to_mw_null2`, `test_pwr_vi_to_mw_overflow`

- `PWR_013` -- `si32_pwr_low_soc_warning_f` SHALL classify the SoC into normal (0), warning (1), and critical (2) zones using configurable threshold permille values.
  - `test_pwr_cell_balance_ok_basic`, `test_pwr_low_soc_warning_cases`
  - `test_pwr_low_soc_warning_null`, `test_pwr_pack_temperature_ok_basic`
  - `test_pwr_soh_estimate_edges`, `test_pwr_vi_to_mw_null2`

- `PWR_014` -- `si32_pwr_cutoff_holdoff_f` SHALL assert the cutoff flag only when the cutoff condition has been continuously present for at least the configured hold-off period.
  - `test_pwr_cell_balance_null`, `test_pwr_cutoff_holdoff_basic`, `test_pwr_cutoff_holdoff_null`
  - `test_pwr_low_soc_warning_basic`, `test_pwr_low_soc_warning_null`, `test_pwr_temp_below`

### si32_primitives

**Test file:** `test_si32_primitives.c` -- **139 tests**

#### Requirement Coverage -- si32_primitives

- `LOW_001` -- Correct computation for valid inputs
  - `test_low_add_array_basic`
  - `test_low_add_array_bit_interleave3_borrow_sub_borrow_sub_chain_mixed`
  - `test_low_add_array_borrow_sub_carry_add_carrying_mul_branch`, `test_low_add_array_carry`
  - `test_low_bit_interleave3_basic`, `test_low_bit_interleave3_x_out_of_range`
  - `test_low_bit_interleave3_y_out_of_range`, `test_low_bit_interleave3_z_out_of_range`
  - `test_low_bit_permute_bad_entry`, `test_low_bit_permute_bad_n`, `test_low_bit_permute_basic`
  - `test_low_bit_permute_dst_negative`, `test_low_bit_permute_dst_oor`, `test_low_borrow_sub_basic`
  - `test_low_borrow_sub_borrow`, `test_low_borrow_sub_chain_basic`, `test_low_carry_add_basic`
  - `test_low_carry_add_with_carry_in`, `test_low_carrying_add_chain_basic`
  - `test_low_carrying_mul_basic`, `test_low_compare_array_basic`, `test_low_div_word_rem_basic`
  - `test_low_dot_product_basic`, `test_low_fnv1a_step`, `test_low_fnv1a_step_deterministic`
  - `test_low_galois_lfsr_step`, `test_low_galois_lfsr_step_basic`, `test_low_hash_combine`
  - `test_low_hash_combine_deterministic`, `test_low_hashinalize_basic`
  - `test_low_interleave3_range`, `test_low_interleave3_y_negative`
  - `test_low_interleave3_z_negative`, `test_low_interleave3_z_too_large`, `test_low_lcg_step`
  - `test_low_lcg_step_basic`, `test_low_load_u24_le_basic`, `test_low_memxor_bytes_basic`
  - `test_low_memxor_window_basic`, `test_low_mix_hash_nonzero`, `test_low_mul_word_add_word_basic`
  - `test_low_murmur3_fmix`, `test_low_pcg_step`, `test_low_pcg_step_basic`
  - `test_low_reverse_array_basic`, `test_low_sbox_lookup_ct`, `test_low_sbox_lookup_ct_basic`
  - `test_low_shift_left_array`, `test_low_shift_left_array_basic`, `test_low_shift_left_array_bits`
  - `test_low_shift_left_array_with_bits`, `test_low_shift_left_large`, `test_low_shift_left_len0`
  - `test_low_shift_right_array`, `test_low_shift_right_array_basic`
  - `test_low_shift_right_array_bits`, `test_low_shift_right_array_with_bit_shift`
  - `test_low_shift_right_array_word_only`, `test_low_shift_right_large`, `test_low_splat_byte`
  - `test_low_store_u24_le_basic`, `test_low_sub_array_basic`, `test_low_sub_array_borrow`
  - `test_low_swap_array_words_basic`, `test_low_ternary_logic_basic`
  - `test_low_unmix_hash_roundtrip`, `test_low_wang_hash`, `test_low_xorshift32_deterministic`
  - `test_low_xorshift32_nonzero`, `test_low_xorshift_state0`, `test_loweistel_round_basic`
  - `test_lowill_array_basic`, `test_lowunnel_shl_basic`, `test_lowunnel_shr_basic`
  - `test_prim_bit_interleave3_bit_permute_compare_array_dot_product_mixed`

- `LOW_002` -- NULL pointer rejection
  - `test_low_add_array_null`, `test_low_bit_interleave3_null`, `test_low_bit_permute_null`
  - `test_low_bit_permute_perm_table_null`, `test_low_bit_permute_result_null`
  - `test_low_borrow_sub_chain_a_null`, `test_low_borrow_sub_chain_b_null`
  - `test_low_borrow_sub_chain_borrow_null`, `test_low_borrow_sub_chain_null`
  - `test_low_borrow_sub_chain_null_borrow`, `test_low_borrow_sub_chain_null_result`
  - `test_low_borrow_sub_chain_result_null`, `test_low_borrow_sub_null_result`
  - `test_low_carry_add_null_carry`, `test_low_carry_add_null_result`
  - `test_low_carrying_add_chain_a_null`, `test_low_carrying_add_chain_b_null`
  - `test_low_carrying_add_chain_carry_null`, `test_low_carrying_add_chain_null`
  - `test_low_carrying_add_chain_null_carry`, `test_low_carrying_add_chain_null_result`
  - `test_low_carrying_add_chain_result_null`, `test_low_carrying_add_null`
  - `test_low_carrying_mul_null`, `test_low_compare_array_null`, `test_low_div_word_rem_null`
  - `test_low_dot_product_null`, `test_low_load_u24_le_bytes_null`, `test_low_load_u24_le_null`
  - `test_low_load_u24_le_result_null`, `test_low_memxor_bytes_dst_null`
  - `test_low_memxor_bytes_null`, `test_low_memxor_bytes_src_null`
  - `test_low_memxor_window_dst_null`, `test_low_memxor_window_null`
  - `test_low_memxor_window_src_null`, `test_low_mul_word_add_word_hi_null`
  - `test_low_mul_word_add_word_lo_null`, `test_low_mul_word_add_word_null`
  - `test_low_reverse_array_null`, `test_low_shift_left_array_null`
  - `test_low_shift_left_array_null_bv2`, `test_low_shift_right_array_null`
  - `test_low_shift_right_array_null_bv2`, `test_low_sub_array_null`
  - `test_low_swap_array_words_null`, `test_loweistel_round_null`, `test_lowill_array_null`

- `LOW_003` -- Overflow/error detection
  - `test_low_add_array_overflow`, `test_low_add_array_overflow_neg`, `test_low_bit_interleave3_neg`
  - `test_low_div_word_rem_zero`, `test_low_dot_product_overflow`
  - `test_low_dot_product_overflow_neg`, `test_low_error_paths`
  - `test_low_memxor_window_invalid_ranges`, `test_low_shift_right_array_neg_len`
  - `test_low_shift_right_array_neg_shift`, `test_low_sub_array_overflow`
  - `test_low_sub_array_overflow_neg`, `test_low_sub_array_overflow_pos`
  - `test_primitives_shift_neg_len`

- `LOW_004` -- Boundary value correctness
  - `test_low_carry_add_edge_max_values_with_carry_exact`, `test_primitives_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_primitives

- `LOW_005` -- `si32_low_feistel_round_f` SHALL apply a single Feistel cipher round using XOR, addition, and shift operations without memory allocation.
  - `test_low_bit_permute_basic`, `test_low_sbox_lookup_ct_basic`, `test_low_swap_array_words_basic`
  - `test_loweistel_round_null`

- `LOW_006` -- `si32_low_carrying_mul_f` SHALL produce the correct double-word product (low word and high carry word) for any pair of 32-bit inputs.
  - `test_low_carrying_mul_null`, `test_low_galois_lfsr_step_basic`
  - `test_low_swap_array_words_basic`, `test_loweistel_round_basic`

- `LOW_007` -- `si32_low_shift_left_array_f` SHALL shift a little-endian word array left by a given number of bits and SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative length or shift.
  - `test_low_bit_interleave3_neg`, `test_low_bit_interleave3_z_out_of_range`
  - `test_low_bit_permute_bad_entry`, `test_low_bit_permute_bad_n`, `test_low_carrying_mul_basic`
  - `test_low_carrying_mul_null`, `test_low_galois_lfsr_step`, `test_low_memxor_window_dst_null`
  - `test_low_memxor_window_src_null`, `test_low_shift_left_array_null`
  - `test_low_shift_left_array_null_bv2`, `test_low_shift_left_len0`
  - `test_low_sub_array_overflow_pos`, `test_low_swap_array_words_basic`

- `LOW_008` -- `si32_low_shift_right_array_f` SHALL shift a little-endian word array right by a given number of bits and SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative length or shift.
  - `test_low_bit_permute_dst_negative`, `test_low_bit_permute_dst_oor`
  - `test_low_borrow_sub_chain_null_borrow`, `test_low_borrow_sub_chain_null_result`
  - `test_low_galois_lfsr_step`, `test_low_memxor_window_dst_null`, `test_low_shift_left_array`
  - `test_low_shift_left_array_basic`, `test_low_shift_left_array_bits`
  - `test_low_shift_left_array_null`, `test_low_shift_left_large`, `test_low_shift_left_len0`
  - `test_low_shift_right_array_bits`, `test_low_shift_right_array_neg_len`
  - `test_low_shift_right_array_null`, `test_low_shift_right_array_null_bv2`
  - `test_low_swap_array_words_basic`

- `LOW_009` -- `si32_low_add_array_f` SHALL produce the element-wise sum of two word arrays with carry propagation.
  - `test_low_add_array_null`, `test_low_lcg_step_basic`, `test_low_pcg_step`
  - `test_low_pcg_step_basic`, `test_low_shift_left_array`, `test_low_shift_right_array`
  - `test_low_shift_right_large`, `test_low_swap_array_words_basic`
  - `test_low_swap_array_words_null`, `test_primitives_shift_neg_len`

- `LOW_010` -- `si32_low_sub_array_f` SHALL produce the element-wise difference of two word arrays with borrow propagation.
  - `test_low_add_array_basic`, `test_low_add_array_carry`, `test_low_add_array_null`
  - `test_low_add_array_overflow_neg`, `test_low_bit_permute_dst_negative`
  - `test_low_shift_right_array`, `test_low_shift_right_array_with_bit_shift`
  - `test_low_sub_array_borrow`, `test_low_sub_array_null`, `test_low_swap_array_words_basic`
  - `test_primitives_shift_neg_len`

- `LOW_011` -- `si32_low_dot_product_f` SHALL compute the inner product of two integer arrays with overflow detection.
  - `test_low_add_array_overflow`, `test_low_add_array_overflow_neg`, `test_low_dot_product_null`
  - `test_low_pcg_step`, `test_low_sub_array_basic`, `test_low_sub_array_null`
  - `test_low_sub_array_overflow_neg`, `test_low_swap_array_words_basic`

- `LOW_012` -- `si32_low_carrying_add_chain_f` SHALL propagate an input carry across a full word array and write the updated array.
  - `test_low_add_array_overflow`, `test_low_carrying_add_chain_a_null`
  - `test_low_carrying_add_chain_carry_null`, `test_low_carrying_add_chain_null`
  - `test_low_carrying_add_chain_null_result`, `test_low_carrying_add_chain_result_null`
  - `test_low_dot_product_basic`, `test_low_dot_product_overflow`
  - `test_low_dot_product_overflow_neg`, `test_low_hashinalize_basic`
  - `test_low_shift_right_array_with_bit_shift`, `test_low_sub_array_overflow`
  - `test_low_sub_array_overflow_neg`

- `LOW_013` -- `si32_low_borrow_sub_chain_f` SHALL propagate an input borrow across a full word array and write the updated array.
  - `test_low_borrow_sub_chain_a_null`, `test_low_borrow_sub_chain_borrow_null`
  - `test_low_borrow_sub_chain_null`, `test_low_borrow_sub_chain_null_result`
  - `test_low_borrow_sub_chain_result_null`, `test_low_carrying_add_chain_a_null`
  - `test_low_carrying_add_chain_b_null`, `test_low_carrying_add_chain_basic`
  - `test_low_carrying_add_chain_null`, `test_low_carrying_add_chain_null_carry`
  - `test_low_carrying_add_chain_null_result`

- `LOW_014` -- `si32_low_div_word_rem_f` SHALL compute the quotient and remainder of a two-word dividend divided by a single-word divisor, and SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for a zero divisor.
  - `test_low_borrow_sub_borrow`, `test_low_borrow_sub_chain_basic`
  - `test_low_borrow_sub_chain_null`, `test_low_carrying_add_null`, `test_low_div_word_rem_null`

- `LOW_015` -- `si32_low_mul_word_add_word_f` SHALL compute a×b + c with a double-word result without unsigned overflow.
  - `test_low_borrow_sub_chain_a_null`, `test_low_borrow_sub_chain_b_null`
  - `test_low_div_word_rem_basic`, `test_low_div_word_rem_null`
  - `test_low_mul_word_add_word_hi_null`, `test_low_mul_word_add_word_null`

- `LOW_016` -- `si32_low_load_u24_le_f` SHALL read three bytes and assemble a 24-bit unsigned value in little-endian order.
  - `test_low_load_u24_le_null`, `test_low_load_u24_le_result_null`
  - `test_low_mul_word_add_word_basic`, `test_low_mul_word_add_word_hi_null`
  - `test_low_mul_word_add_word_lo_null`, `test_low_mul_word_add_word_null`

- `LOW_017` -- `si32_low_store_u24_le_f` SHALL write the low 24 bits of a value into a three-byte buffer in little-endian order.
  - `test_low_load_u24_le_basic`, `test_low_load_u24_le_null`

- `LOW_018` -- `si32_low_memxor_bytes_f` SHALL apply XOR between two input buffers of equal length into a destination buffer.
  - `test_low_load_u24_le_basic`, `test_low_load_u24_le_bytes_null`
  - `test_low_load_u24_le_result_null`, `test_low_memxor_bytes_null`
  - `test_low_memxor_bytes_src_null`, `test_low_store_u24_le_basic`

- `LOW_019` -- `si32_low_fill_array_f` SHALL set all elements of a word array to the given fill value.
  - `test_low_memxor_bytes_basic`, `test_low_memxor_bytes_null`, `test_lowill_array_null`

- `LOW_020` -- `si32_low_memxor_window_f` SHALL XOR a source window into a destination window with configurable starting offsets and element count.
  - `test_low_memxor_bytes_dst_null`, `test_low_memxor_bytes_src_null`
  - `test_low_memxor_window_basic`, `test_low_memxor_window_null`, `test_low_memxor_window_src_null`
  - `test_lowill_array_basic`, `test_lowill_array_null`

- `LOW_021` -- `si32_low_compare_array_f` SHALL compare two word arrays lexicographically and return `SI32_LESS`, `SI32_EQUAL`, or `SI32_GREATER`.
  - `test_low_compare_array_null`, `test_low_memxor_window_basic`
  - `test_low_memxor_window_invalid_ranges`

- `LOW_022` -- `si32_low_reverse_array_f` SHALL reverse a word array in place by swapping elements symmetrically around the midpoint.
  - `test_low_compare_array_basic`, `test_low_compare_array_null`, `test_low_reverse_array_null`

- `LOW_023` -- `si32_low_swap_array_words_f` SHALL exchange the values at two given indices in a word array.
  - `test_low_reverse_array_basic`, `test_low_reverse_array_null`, `test_low_swap_array_words_null`

- `LOW_025` -- `si32_low_mix_hash_f` SHALL compute a bijective bit-mixing transformation on a 32-bit word.
  - `test_low_borrow_sub_basic`, `test_low_borrow_sub_null_result`, `test_low_mix_hash_nonzero`

- `LOW_026` -- `si32_low_splat_byte_f` SHALL replicate the low 8 bits of the input into all four bytes of a 32-bit word.
  - `test_low_hash_combine`, `test_low_hash_combine_deterministic`

- `LOW_027` -- `si32_low_ternary_logic_f` SHALL implement the bitwise expression `(a & s) \
  - `test_low_xorshift32_deterministic`, `test_low_xorshift32_nonzero`

- `LOW_028` -- `si32_low_funnel_shl_f` SHALL compute a funnel left-shift of a 64-bit value formed from two 32-bit words and return the upper 32 bits.
  - `test_low_bit_interleave3_basic`, `test_low_bit_interleave3_null`

- `LOW_029` -- `si32_low_funnel_shr_f` SHALL compute a funnel right-shift of a 64-bit value formed from two 32-bit words and return the lower 32 bits.
  - `test_low_bit_interleave3_basic`, `test_lowunnel_shl_basic`

- `LOW_030` -- `si32_low_wang_hash_f` SHALL produce a deterministic, reversible Wang integer hash of a 32-bit input.
  - `test_low_fnv1a_step_deterministic`, `test_low_murmur3_fmix`

- `LOW_031` -- `si32_low_xorshift32_f` SHALL advance the Xorshift32 PRNG state by one step using XOR and shift operations.
  - `test_low_interleave3_range`, `test_low_murmur3_fmix`, `test_low_shift_left_array_with_bits`
  - `test_low_wang_hash`, `test_low_xorshift32_nonzero`

- `LOW_034` -- `si32_low_galois_lfsr_step_f` SHALL advance a Galois LFSR state by one step using the provided tap polynomial.
  - `test_low_sub_array_borrow`, `test_low_sub_array_overflow_pos`, `test_loweistel_round_basic`
  - `test_loweistel_round_null`

- `LOW_036` -- `si32_low_lcg_step_f` SHALL advance a linear congruential generator state and return the next PRNG value.
  - `test_low_shift_right_array_basic`, `test_low_shift_right_array_bits`
  - `test_low_shift_right_array_null`, `test_low_shift_right_array_word_only`

- `LOW_038` -- `si32_low_hash_finalize_f` SHALL apply an avalanche-mixing pass to produce a well-distributed final hash value.
  - `test_low_dot_product_basic`, `test_low_dot_product_null`

- `LOW_046` -- `si32_low_unmix_hash_f` SHALL compute the exact inverse of `si32_low_mix_hash_f` such that `unmix(mix(x)) == x` for all x.
  - `test_low_borrow_sub_basic`, `test_low_mix_hash_nonzero`

- `LOW_047` -- `si32_low_hash_combine_f` SHALL merge two hash values into a single combined hash using an injective mixing step.
  - `test_low_hash_combine`, `test_low_mix_hash_nonzero`, `test_low_unmix_hash_roundtrip`

- `LOW_048` -- `si32_low_fnv1a_step_f` SHALL advance a running FNV-1a hash by one byte using the standard 32-bit FNV prime.
  - `test_low_fnv1a_step`, `test_low_hash_combine_deterministic`, `test_low_splat_byte`

- `LOW_049` -- `si32_low_murmur3_fmix_f` SHALL apply the MurmurHash3 fmix32 avalanche finalisation pass to a 32-bit value.
  - `test_low_fnv1a_step`, `test_low_fnv1a_step_deterministic`

- `LOW_050` -- `si32_low_sbox_lookup_ct_f` SHALL return the S-box entry at the given index without data-dependent branching and in constant time.
  - `test_low_bit_permute_basic`, `test_low_bit_permute_null`, `test_low_lcg_step`
  - `test_low_shift_right_array_word_only`

- `LOW_051` -- `si32_low_pcg_step_f` SHALL advance a PCG (permuted congruential generator) state and return the next output value.
  - `test_low_lcg_step_basic`, `test_low_shift_left_large`, `test_low_shift_right_array_basic`
  - `test_low_shift_right_large`

### si32_protected

**Test file:** `test_si32_protected.c` -- **24 tests**

#### Requirement Coverage -- si32_protected

- `PROT_001` -- Correct computation for valid inputs
  - `test_prot_checksum_deterministic`, `test_prot_checksum_ok_valid`, `test_prot_encode_decode`
  - `test_prot_encode_decode_roundtrip`, `test_prot_pair_ok_corrupted`, `test_prot_pair_ok_valid`
  - `test_prot_pair_read_mismatch`, `test_prot_pair_roundtrip`, `test_prot_triple_consistent_no`
  - `test_prot_triple_consistent_yes`, `test_prot_triple_disagree`, `test_prot_triple_read_majority`
  - `test_prot_triple_read_single_corruption`, `test_prot_triple_roundtrip`

- `PROT_002` -- NULL pointer rejection
  - `test_prot_encode_null`, `test_prot_pair_ok_null`, `test_prot_pair_read_null`
  - `test_prot_pair_write_null_comp`, `test_prot_pair_write_null_val`, `test_prot_triple_read_null`
  - `test_prot_triple_write_null`

- `PROT_003` -- Overflow/error detection
  - `test_prot_checksum_ok_invalid`

- `PROT_004` -- Boundary value correctness
  - `test_prot_checksum_edge_all_ones_exact`, `test_protected_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_protected

- `PROT_005` -- `si32_prot_triple_read_f` SHALL recover a consistent value by 2oo3 majority vote and SHALL return `SI32_ERROR_DOMAIN` when no majority can be established.
  - `test_prot_pair_ok_corrupted`, `test_prot_pair_ok_null`, `test_prot_pair_ok_valid`
  - `test_prot_triple_read_null`, `test_prot_triple_roundtrip`, `test_prot_triple_write_null`

- `PROT_006` -- `si32_prot_checksum_f` SHALL compute a 4-bit XOR-fold checksum of a 32-bit value by folding through 16-, 8-, and 4-bit stages.
  - `test_prot_checksum_deterministic`, `test_prot_checksum_ok_valid`, `test_prot_encode_decode`
  - `test_prot_triple_consistent_no`, `test_prot_triple_consistent_yes`, `test_prot_triple_disagree`

- `PROT_007` -- `si32_prot_checksum_ok_f` SHALL return `SI32_TRUE` when the stored checksum matches the computed checksum and `SI32_FALSE` otherwise.
  - `test_prot_checksum_deterministic`, `test_prot_checksum_ok_valid`
  - `test_prot_triple_consistent_no`

- `PROT_008` -- `si32_prot_encode_f` SHALL insert the data-ID nibble into the high nibble of the protected word encoding.
  - `test_prot_checksum_ok_invalid`, `test_prot_checksum_ok_valid`, `test_prot_encode_null`
  - `test_prot_triple_read_majority`, `test_prot_triple_read_null`

- `PROT_009` -- `si32_prot_decode_f` SHALL extract and return the value field from an encoded protected word.
  - `test_prot_checksum_ok_invalid`, `test_prot_encode_null`, `test_prot_triple_read_majority`
  - `test_prot_triple_read_null`

- `PROT_010` -- `si32_prot_triple_consistent_f` SHALL return `SI32_TRUE` when all three copies hold identical values and `SI32_FALSE` when any copy differs.
  - `test_prot_encode_decode`, `test_prot_triple_consistent_yes`, `test_prot_triple_read_majority`
  - `test_prot_triple_read_single_corruption`, `test_prot_triple_roundtrip`

### si32_protocol

**Test file:** `test_si32_protocol.c` -- **89 tests**

#### Requirement Coverage -- si32_protocol

- `PRT_001` -- Correct computation for valid inputs
  - `test_proto_arinc429_word_pack_can_id11_pack_et_al_mixed`
  - `test_prt_arinc429_label_reverse_basic`, `test_prt_arinc429_parity_ok_basic`
  - `test_prt_arinc429_word_pack_basic`, `test_prt_branch_coverage`
  - `test_prt_can_dlc_to_len_classic`, `test_prt_can_id11_pack_basic`
  - `test_prt_can_id29_pack_basic`, `test_prt_can_len_to_dlc_8`, `test_prt_can_len_to_dlc_bad`
  - `test_prt_can_len_to_dlc_negative`, `test_prt_can_len_to_dlc_too_large`
  - `test_prt_clock_divider_basic`, `test_prt_cobs_code_step_basic`, `test_prt_cobs_code_step_flush`
  - `test_prt_cobs_code_step_negative_run_length`, `test_prt_cobs_encoded_size_positive`
  - `test_prt_cobs_paths`, `test_prt_crc_guard_ok_basic`, `test_prt_hdlc_bitstuff`
  - `test_prt_hdlc_bitstuff_5ones`, `test_prt_hdlc_bitstuff_step_basic`
  - `test_prt_i2c_addr_reserved_high`, `test_prt_i2c_addr_reserved_low`, `test_prt_i2c_addr_valid`
  - `test_prt_i2c_addr_valid_basic`, `test_prt_j1939_pgnrom_id_basic`
  - `test_prt_j1939_sourcerom_id_basic`, `test_prt_manchester_decode_basic`
  - `test_prt_manchester_encode_basic`, `test_prt_mil1553_word_parity_ok_basic`
  - `test_prt_modbus_crc16inalize_basic`, `test_prt_nmea_checksum_ok_basic`
  - `test_prt_nmea_checksum_step_basic`, `test_prt_slip_decode_escape_unknown`
  - `test_prt_slip_decode_escaped`, `test_prt_slip_decode_paths`, `test_prt_slip_decode_step_basic`
  - `test_prt_slip_encode_byte_normal`, `test_prt_slip_encode_paths`
  - `test_prt_slip_escape_count_basic`, `test_prt_slip_escape_size_end`
  - `test_prt_slip_escape_size_esc`, `test_prt_slip_escape_size_normal`
  - `test_prt_uart_even_parity_one_bit`, `test_prt_uart_even_parity_two_bits`
  - `test_prt_uart_odd_parity_one_bit`

- `PRT_002` -- NULL pointer rejection
  - `test_prt_arinc429_word_pack_null`, `test_prt_can_dlc_to_len_null`
  - `test_prt_can_id11_pack_null`, `test_prt_can_id29_pack_null`, `test_prt_can_len_to_dlc_null`
  - `test_prt_clock_divider_null`, `test_prt_cobs_code_null`, `test_prt_cobs_encoded_size_null`
  - `test_prt_cobs_null_code`, `test_prt_cobs_null_flush`, `test_prt_hdlc_bitstuff_null`
  - `test_prt_hdlc_bitstuff_step_null`, `test_prt_hdlc_null_next_run`, `test_prt_hdlc_null_out_bits`
  - `test_prt_hdlc_null_out_count`, `test_prt_j1939_pgnrom_id_null`
  - `test_prt_j1939_sourcerom_id_null`, `test_prt_manchester_decode_null`
  - `test_prt_manchester_encode_null`, `test_prt_null_errors`, `test_prt_slip_decode_null`
  - `test_prt_slip_decode_null_emitted`, `test_prt_slip_decode_null_escape`
  - `test_prt_slip_encode_byte_null`, `test_prt_slip_encode_null`, `test_prt_slip_encode_null_out0`
  - `test_prt_slip_encode_null_out1`, `test_prt_slip_escape_count_null`
  - `test_prt_slip_escape_count_null_bv2`

- `PRT_003` -- Overflow/error detection
  - `test_prt_can_dlc_invalid`, `test_prt_can_dlc_neg`, `test_prt_can_dlc_to_len_zero`
  - `test_prt_can_len_invalid`, `test_prt_cobs_encoded_size_zero`, `test_prt_i2c_addr_invalid`
  - `test_prt_uart_even_parity_zero`, `test_prt_uart_odd_parity_zero`

- `PRT_004` -- Boundary value correctness
  - `test_protocol_incremental_edge_wave`, `test_prt_can_id11_pack_edge_upper_with_flags_exact`
  - `test_prt_cobs_max_run`, `test_prt_i2c_addr_valid_edge_upper_valid_exact`
  - `test_prt_slip_decode_step_edge_escape_end_exact`

#### Function-Level Requirement Coverage -- si32_protocol

- `PRT_005` -- `si32_prt_slip_decode_step_f` SHALL decode one input byte of a SLIP stream, outputting the decoded byte and an emitted flag, and return SI32_SUCCESS for valid inputs.
  - `test_prt_can_len_invalid`, `test_prt_can_len_to_dlc_negative`, `test_prt_cobs_code_step_basic`
  - `test_prt_cobs_code_step_negative_run_length`, `test_prt_cobs_paths`, `test_prt_hdlc_bitstuff`
  - `test_prt_i2c_addr_reserved_high`, `test_prt_i2c_addr_reserved_low`
  - `test_prt_i2c_addr_valid_edge_upper_valid_exact`, `test_prt_slip_decode_null_escape`
  - `test_prt_slip_decode_step_basic`, `test_prt_slip_encode_null`, `test_prt_slip_encode_null_out0`
  - `test_prt_slip_encode_null_out1`, `test_prt_slip_encode_paths`

- `PRT_006` -- `si32_prt_hdlc_bitstuff_step_f` SHALL apply HDLC bit-stuffing rules to one input bit, inserting a zero-stuffing bit after five consecutive ones, and return SI32_SUCCESS for valid inputs.
  - `test_prt_cobs_code_null`, `test_prt_cobs_code_step_flush`, `test_prt_cobs_max_run`
  - `test_prt_cobs_null_code`, `test_prt_cobs_null_flush`, `test_prt_hdlc_bitstuff_step_null`
  - `test_prt_hdlc_null_out_bits`, `test_prt_hdlc_null_out_count`
  - `test_prt_slip_decode_escape_unknown`, `test_prt_slip_decode_escaped`
  - `test_prt_slip_escape_count_basic`, `test_prt_slip_escape_count_null`
  - `test_prt_slip_escape_count_null_bv2`

- `PRT_007` -- `si32_prt_uart_even_parity_f` SHALL compute and return the even-parity bit for the given 8-bit data value.
  - `test_prt_slip_encode_byte_normal`, `test_prt_slip_encode_byte_null`
  - `test_prt_uart_even_parity_one_bit`, `test_prt_uart_even_parity_zero`

- `PRT_008` -- `si32_prt_uart_odd_parity_f` SHALL compute and return the odd-parity bit for the given 8-bit data value.
  - `test_prt_uart_even_parity_one_bit`, `test_prt_uart_even_parity_two_bits`
  - `test_prt_uart_odd_parity_zero`

- `PRT_009` -- `si32_prt_can_dlc_to_len_f` SHALL convert a CAN DLC value (0–8) to the corresponding data length in bytes and return SI32_ERROR_OUT_OF_RANGE for DLC > 8.
  - `test_prt_can_dlc_invalid`, `test_prt_can_dlc_to_len_classic`, `test_prt_can_dlc_to_len_null`
  - `test_prt_cobs_paths`, `test_prt_hdlc_null_next_run`, `test_prt_hdlc_null_out_count`
  - `test_prt_uart_odd_parity_one_bit`, `test_prt_uart_odd_parity_zero`

- `PRT_010` -- `si32_prt_can_len_to_dlc_f` SHALL convert a CAN data length in bytes (0–8) to the corresponding DLC value and return SI32_ERROR_OUT_OF_RANGE for length > 8.
  - `test_prt_can_dlc_to_len_classic`, `test_prt_can_dlc_to_len_zero`
  - `test_prt_can_len_to_dlc_null`, `test_prt_can_len_to_dlc_too_large`, `test_prt_cobs_code_null`
  - `test_prt_cobs_code_step_flush`, `test_prt_cobs_max_run`, `test_prt_cobs_paths`
  - `test_prt_hdlc_bitstuff`, `test_prt_hdlc_bitstuff_5ones`, `test_prt_hdlc_bitstuff_null`

- `PRT_011` -- `si32_prt_can_id11_pack_f` SHALL pack a standard 11-bit CAN identifier and return SI32_ERROR_OUT_OF_RANGE for base_id > 0x7FF.
  - `test_prt_can_id11_pack_null`, `test_prt_cobs_paths`, `test_prt_hdlc_bitstuff_step_basic`
  - `test_prt_hdlc_bitstuff_step_null`, `test_prt_i2c_addr_valid_edge_upper_valid_exact`
  - `test_prt_slip_decode_step_edge_escape_end_exact`

- `PRT_012` -- `si32_prt_can_id29_pack_f` SHALL pack an extended 29-bit CAN identifier from base, extension, and priority fields for valid inputs.
  - `test_prt_can_id11_pack_basic`, `test_prt_can_id11_pack_null`, `test_prt_can_id29_pack_null`
  - `test_prt_cobs_paths`

- `PRT_013` -- `si32_prt_j1939_pgn_from_id_f` SHALL extract the J1939 Parameter Group Number (PGN) from a 29-bit CAN identifier.
  - `test_prt_can_id29_pack_basic`, `test_prt_can_id29_pack_null`, `test_prt_j1939_pgnrom_id_null`

- `PRT_014` -- `si32_prt_j1939_source_from_id_f` SHALL extract the J1939 source address from a 29-bit CAN identifier.
  - `test_prt_j1939_pgnrom_id_basic`, `test_prt_j1939_pgnrom_id_null`
  - `test_prt_j1939_sourcerom_id_null`

- `PRT_015` -- `si32_prt_arinc429_word_pack_f` SHALL pack an ARINC-429 word from label, SDI, data, SSM, and parity fields.
  - `test_prt_arinc429_word_pack_null`, `test_prt_cobs_paths`, `test_prt_j1939_sourcerom_id_basic`
  - `test_prt_j1939_sourcerom_id_null`

- `PRT_016` -- `si32_prt_arinc429_parity_ok_f` SHALL verify the odd parity of an ARINC-429 word, returning SI32_TRUE for valid parity and SI32_FALSE otherwise.
  - `test_prt_arinc429_word_pack_basic`, `test_prt_arinc429_word_pack_null`, `test_prt_cobs_paths`

- `PRT_017` -- `si32_prt_arinc429_label_reverse_f` SHALL reverse the bit order of an 8-bit ARINC-429 label field.
  - `test_prt_arinc429_parity_ok_basic`, `test_prt_arinc429_word_pack_basic`

- `PRT_018` -- `si32_prt_mil1553_word_parity_ok_f` SHALL verify the odd parity of a MIL-STD-1553 word, returning SI32_TRUE for valid parity and SI32_FALSE otherwise.
  - `test_prt_arinc429_label_reverse_basic`, `test_prt_arinc429_parity_ok_basic`

- `PRT_019` -- `si32_prt_modbus_crc16_finalize_f` SHALL byte-swap the accumulated Modbus CRC-16 value into transmission order.
  - `test_prt_nmea_checksum_ok_basic`, `test_prt_nmea_checksum_step_basic`

- `PRT_020` -- `si32_prt_crc_guard_ok_f` SHALL compare a computed CRC value against an expected value and return SI32_TRUE for a match and SI32_FALSE for a mismatch.
  - `test_prt_modbus_crc16inalize_basic`, `test_prt_nmea_checksum_ok_basic`

- `PRT_021` -- `si32_prt_manchester_encode_f` SHALL encode one input bit into a two-bit Manchester symbol and store the result.
  - `test_prt_crc_guard_ok_basic`, `test_prt_manchester_encode_null`
  - `test_prt_modbus_crc16inalize_basic`

- `PRT_022` -- `si32_prt_manchester_decode_f` SHALL decode a two-bit Manchester symbol, returning SI32_SUCCESS for valid transitions and SI32_ERROR_DOMAIN for invalid (non-transition) symbols.
  - `test_prt_manchester_decode_null`, `test_prt_manchester_encode_basic`
  - `test_prt_manchester_encode_null`

- `PRT_023` -- `si32_prt_nmea_checksum_step_f` SHALL XOR one input byte into the running NMEA checksum accumulator.
  - `test_prt_arinc429_label_reverse_basic`, `test_prt_mil1553_word_parity_ok_basic`

- `PRT_024` -- `si32_prt_nmea_checksum_ok_f` SHALL compare an accumulated NMEA checksum against a reference byte and return SI32_TRUE for a match and SI32_FALSE otherwise.
  - `test_prt_mil1553_word_parity_ok_basic`, `test_prt_nmea_checksum_step_basic`

- `PRT_025` -- `si32_prt_clock_divider_f` SHALL compute the smallest integer clock divider such that the resulting frequency does not exceed target_hz and return SI32_ERROR_DIVIDE_BY_ZERO when target_hz is zero.
  - `test_prt_clock_divider_null`, `test_prt_manchester_decode_basic`
  - `test_prt_manchester_decode_null`

- `PRT_026` -- `si32_prt_i2c_addr_valid_f` SHALL validate a 7-bit I2C address against reserved ranges and return SI32_TRUE for valid addresses and SI32_FALSE otherwise.
  - `test_prt_can_dlc_invalid`, `test_prt_can_dlc_neg`, `test_prt_can_len_to_dlc_bad`
  - `test_prt_can_len_to_dlc_negative`, `test_prt_can_len_to_dlc_too_large`
  - `test_prt_clock_divider_basic`, `test_prt_clock_divider_null`, `test_prt_hdlc_bitstuff_null`
  - `test_prt_i2c_addr_reserved_low`, `test_prt_i2c_addr_valid`

- `PRT_027` -- `si32_prt_slip_escape_count_f` SHALL count the number of bytes in a SLIP payload that require escaping (END or ESC bytes) in O(n) time.
  - `test_prt_can_len_to_dlc_8`, `test_prt_can_len_to_dlc_null`, `test_prt_slip_decode_null`
  - `test_prt_slip_encode_null`, `test_prt_slip_escape_count_null`

### si32_pwm

**Test file:** `test_si32_pwm.c` -- **56 tests**

#### Requirement Coverage -- si32_pwm

- `PWM_001` -- Correct computation for valid inputs
  - `test_pwm_bldc_hall_coverage`, `test_pwm_bldc_hall_sector_basic`
  - `test_pwm_bldc_hall_sector_non_binary`, `test_pwm_bldc_sector_basic`
  - `test_pwm_bldc_sector_fraction_q16_duty_q16_frequency_hz_mixed`
  - `test_pwm_complementary_low_basic`, `test_pwm_complementary_low_positive`
  - `test_pwm_complementary_low_result`, `test_pwm_deadtime_guard_ok_valid`
  - `test_pwm_deadtime_guard_ok_violated`, `test_pwm_duty_from_fraction_half`
  - `test_pwm_duty_percent_x100_half`, `test_pwm_fraction_from_duty_half`
  - `test_pwm_phase_shift_basic`, `test_pwm_prescaler_basic`, `test_pwm_prescaler_found`
  - `test_pwm_prescaler_no_fit`, `test_pwm_prescaler_not_found`, `test_pwm_servo_pulse_us_basic`
  - `test_pwm_soft_start_coverage`, `test_pwm_soft_start_step_basic`, `test_pwmrequency_hz_basic`

- `PWM_002` -- NULL pointer rejection
  - `test_pwm_bldc_hall_sector_null`, `test_pwm_complementary_low_null`, `test_pwm_duty_clamp_null`
  - `test_pwm_duty_from_fraction_null`, `test_pwm_duty_percent_x100_null`
  - `test_pwm_fraction_from_duty_null`, `test_pwm_null_errors`, `test_pwm_phase_shift_null`
  - `test_pwm_prescaler_null`, `test_pwm_prescaler_null_arr`, `test_pwm_prescaler_null_bv2`
  - `test_pwm_servo_pulse_us_null`, `test_pwm_soft_start_step_null`, `test_pwmrequency_hz_null`

- `PWM_003` -- Overflow/error detection
  - `test_pwm_deadtime_neg_period`, `test_pwm_deadtime_period_zero`, `test_pwm_duty_div_zero`
  - `test_pwm_duty_from_fraction_zero`, `test_pwm_duty_percent_x100_zero_period`
  - `test_pwm_fraction_from_duty_zero_period`, `test_pwm_freq_hz_zero_arr`
  - `test_pwm_freq_hz_zero_psc`, `test_pwm_freq_zero_prescaler`, `test_pwm_frequency_hz_invalid`
  - `test_pwm_prescaler_zero_clock`, `test_pwm_prescaler_zero_hz`
  - `test_pwm_servo_pulse_us_full_scale_zero`

- `PWM_004` -- Boundary value correctness
  - `test_pwm_comp_low_clamp`, `test_pwm_duty_clamp_above`, `test_pwm_duty_clamp_below`
  - `test_pwm_duty_clamp_within`, `test_pwm_duty_from_fraction_edge_full_scale_exact`
  - `test_pwm_incremental_edge_wave`, `test_pwm_soft_start_down_clamp`

#### Function-Level Requirement Coverage -- si32_pwm

- `PWM_005` -- `si32_pwm_servo_pulse_us_f` SHALL compute the servo pulse width in microseconds from a Q16 position fraction and full-scale range and return SI32_ERROR_DIVIDE_BY_ZERO when full_scale_q16 is zero.
  - `test_pwm_complementary_low_basic`, `test_pwm_complementary_low_null`
  - `test_pwm_servo_pulse_us_basic`, `test_pwm_servo_pulse_us_null`

- `PWM_006` -- `si32_pwm_prescaler_f` SHALL determine a valid (prescaler, ARR) pair that achieves the desired PWM frequency and return SI32_ERROR_DOMAIN when the frequency constraints are unachievable.
  - `test_pwm_comp_low_clamp`, `test_pwm_complementary_low_positive`
  - `test_pwm_complementary_low_result`, `test_pwm_deadtime_period_zero`
  - `test_pwm_freq_zero_prescaler`, `test_pwm_prescaler_found`, `test_pwm_prescaler_no_fit`
  - `test_pwm_prescaler_null`, `test_pwm_prescaler_null_arr`, `test_pwm_prescaler_null_bv2`
  - `test_pwm_prescaler_zero_hz`, `test_pwm_servo_pulse_us_basic`
  - `test_pwm_servo_pulse_us_full_scale_zero`

- `PWM_007` -- `si32_pwm_duty_clamp_f` SHALL clamp a duty-cycle value to the valid [0, period] range and store the result.
  - `test_pwm_deadtime_guard_ok_valid`, `test_pwm_deadtime_guard_ok_violated`
  - `test_pwm_duty_clamp_below`, `test_pwm_duty_clamp_null`, `test_pwm_duty_clamp_within`

- `PWM_008` -- `si32_pwm_phase_shift_f` SHALL compute a phase-shifted duty cycle from a period and shift fraction (Q16) and return SI32_ERROR_DOMAIN when period is not positive.
  - `test_pwm_bldc_sector_basic`, `test_pwm_phase_shift_null`, `test_pwm_prescaler_basic`

- `PWM_009` -- `si32_pwm_frequency_hz_f` SHALL compute the PWM output frequency in Hz from prescaler and ARR values and return SI32_ERROR_DIVIDE_BY_ZERO when either is zero.
  - `test_pwm_freq_hz_zero_psc`, `test_pwm_phase_shift_basic`, `test_pwm_phase_shift_null`
  - `test_pwm_prescaler_found`, `test_pwm_prescaler_no_fit`, `test_pwm_prescaler_not_found`
  - `test_pwm_prescaler_null_arr`, `test_pwm_prescaler_zero_clock`, `test_pwm_prescaler_zero_hz`
  - `test_pwmrequency_hz_null`

- `PWM_010` -- `si32_pwm_duty_percent_x100_f` SHALL compute the duty cycle as a percent x100 (fixed-point) value from duty and period and return SI32_ERROR_DIVIDE_BY_ZERO when period is zero.
  - `test_pwm_duty_clamp_above`, `test_pwm_duty_clamp_below`, `test_pwm_duty_percent_x100_half`
  - `test_pwm_duty_percent_x100_null`

- `PWM_011` -- `si32_pwm_soft_start_step_f` SHALL advance the current duty cycle one step toward the target value by the specified step size and store the updated duty.
  - `test_pwm_bldc_hall_sector_basic`, `test_pwm_deadtime_neg_period`, `test_pwm_duty_div_zero`
  - `test_pwm_soft_start_step_null`, `test_pwmrequency_hz_basic`, `test_pwmrequency_hz_null`

- `PWM_012` -- `si32_pwm_bldc_hall_sector_f` SHALL decode a three-bit Hall-sensor pattern into a BLDC commutation sector (1-6). Each Hall sensor input SHALL be constrained to {0, 1}; any value outside this set SHALL return `SI32_ERROR_INVALID_ARGUMENT`. Combined patterns 000 and 111 SHALL also return `SI32_ERROR_INVALID_ARGUMENT`.
  - `test_pwm_bldc_hall_sector_basic`, `test_pwm_bldc_hall_sector_null`
  - `test_pwm_soft_start_step_basic`, `test_pwm_soft_start_step_null`

- `PWM_015` -- `si32_pwm_bldc_sector_f` SHALL compute the motor commutation sector (0-5) from an electrical angle with no runtime errors.
  - `test_pwm_prescaler_basic`, `test_pwm_prescaler_null`

### si32_queue

**Test file:** `test_si32_queue.c` -- **25 tests**

#### Requirement Coverage -- si32_queue

- `Q_001` -- Correct computation for valid inputs
  - `test_q_dequeue_commit`, `test_q_dequeue_slot`, `test_q_empty_full`, `test_q_enqueue_commit`
  - `test_q_enqueue_slot`, `test_q_free_slots`
  - `test_q_free_slots_heap_parent_heap_right_is_full_mixed`, `test_q_heap_bubble_up`
  - `test_q_heap_children`, `test_q_heap_errors`, `test_q_heap_left_negative_index`
  - `test_q_heap_parent`, `test_q_heap_sift_bubble`, `test_q_heap_sift_down`
  - `test_q_heap_sift_down_right_child`, `test_q_heap_sift_left_not_smaller`
  - `test_q_heap_sift_right_child`, `test_q_occupancy`, `test_q_peek_slot`
  - `test_que_dequeue_commit_dequeue_slot_enqueue_commit_enqueue_slot_mixed`

- `Q_002` -- NULL pointer rejection
  - `test_q_null_checks`

- `Q_003` -- Overflow/error detection
  - `test_queue_peek_neg_index`

- `Q_004` -- Boundary value correctness
  - `test_q_edge_paths`, `test_q_occupancy_edge_wrap_to_three_exact`
  - `test_queue_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_queue

- `Q_005` -- `si32_q_enqueue_slot_f` SHALL compute the next write-slot index for a non-full ring buffer and return SI32_ERROR_INVALID_ARGUMENT when capacity is invalid.
  - `test_q_empty_full`, `test_q_free_slots`, `test_q_heap_sift_bubble`

- `Q_006` -- `si32_q_enqueue_commit_f` SHALL advance the tail counter to commit a previously acquired write slot and return SI32_ERROR_INVALID_ARGUMENT when capacity is invalid.
  - `test_q_empty_full`, `test_q_enqueue_slot`, `test_q_heap_errors`, `test_q_heap_sift_bubble`

- `Q_007` -- `si32_q_dequeue_slot_f` SHALL compute the next read-slot index for a non-empty ring buffer and return SI32_ERROR_INVALID_ARGUMENT when capacity is invalid.
  - `test_q_enqueue_commit`, `test_q_enqueue_slot`, `test_q_heap_bubble_up`
  - `test_q_heap_sift_bubble`, `test_q_heap_sift_down`

- `Q_008` -- `si32_q_dequeue_commit_f` SHALL advance the head counter to commit a previously acquired read slot and return SI32_ERROR_INVALID_ARGUMENT when capacity is invalid.
  - `test_q_dequeue_slot`, `test_q_enqueue_commit`, `test_q_heap_bubble_up`
  - `test_q_heap_sift_bubble`, `test_q_heap_sift_down`

- `Q_009` -- `si32_q_peek_slot_f` SHALL compute the slot index for the n-th element without removing it and return SI32_ERROR_OUT_OF_RANGE for out-of-bounds n.
  - `test_q_dequeue_commit`, `test_q_dequeue_slot`, `test_q_heap_bubble_up`
  - `test_q_heap_sift_bubble`

- `Q_010` -- `si32_q_heap_parent_f` SHALL compute the zero-based parent node index in a binary heap and return SI32_ERROR_OUT_OF_RANGE when i <= 0 (root has no parent).
  - `test_q_dequeue_commit`, `test_q_heap_bubble_up`, `test_q_null_checks`, `test_q_peek_slot`
  - `test_queue_peek_neg_index`

- `Q_011` -- `si32_q_heap_left_f` SHALL compute the zero-based left-child index of node i in a binary heap and return SI32_ERROR_OVERFLOW if the index exceeds SI32_MAX.
  - `test_q_heap_bubble_up`, `test_q_heap_parent`, `test_q_heap_sift_down_right_child`
  - `test_q_heap_sift_right_child`, `test_q_peek_slot`

- `Q_012` -- `si32_q_heap_right_f` SHALL compute the zero-based right-child index of node i in a binary heap and return SI32_ERROR_OVERFLOW if the index exceeds SI32_MAX.
  - `test_q_heap_bubble_up`, `test_q_heap_parent`, `test_q_peek_slot`

- `Q_013` -- `si32_q_heap_sift_down_index_f` SHALL traverse a binary heap in O(log n) time to find the final position of a sifted-down element and return SI32_ERROR_OUT_OF_RANGE for invalid inputs.
  - `test_q_edge_paths`, `test_q_heap_children`, `test_q_heap_left_negative_index`
  - `test_q_heap_parent`, `test_q_heap_sift_down_right_child`, `test_q_heap_sift_right_child`
  - `test_queue_peek_neg_index`

- `Q_014` -- `si32_q_heap_bubble_up_needed_f` SHALL return SI32_TRUE when the element at index i violates the min-heap property with respect to its parent and SI32_FALSE otherwise.
  - `test_q_heap_children`, `test_q_heap_sift_down`

### si32_random

**Test file:** `test_si32_random.c` -- **67 tests**

#### Requirement Coverage -- si32_random

- `RND_001` -- Correct computation for valid inputs
  - `test_rnd_bernoulli_q16_basic`, `test_rnd_branch_coverage`, `test_rnd_choose_index_in_range`
  - `test_rnd_mask_bad_width`, `test_rnd_mask_width_32`, `test_rnd_pcg_jump_deterministic`
  - `test_rnd_pcg_jump_different_delta`, `test_rnd_rand_bool_valid`
  - `test_rnd_rand_bounded_in_range`, `test_rnd_rand_mask_basic`, `test_rnd_rand_mask_w32`
  - `test_rnd_rand_range_in_bounds`, `test_rnd_rand_range_mixed`
  - `test_rnd_rand_range_reservoir_step_sample_discrete_q16_shuffle_step_mixed`
  - `test_rnd_rand_range_shuffle_step_mixed`, `test_rnd_reservoir_no_replace`
  - `test_rnd_reservoir_replace`, `test_rnd_reservoir_step_basic`, `test_rnd_sample_discrete_last`
  - `test_rnd_sample_discrete_q16_basic`, `test_rnd_seed_mix_deterministic`
  - `test_rnd_seed_mix_different_inputs`, `test_rnd_shuffle_bad_index`
  - `test_rnd_shuffle_step_basic`, `test_rnd_shuffle_step_valid`
  - `test_rnd_splitmix32_deterministic`, `test_rnd_splitmix32_varies`
  - `test_rnd_whitening_step_basic`, `test_rnd_whitening_step_differing_bits`
  - `test_rnd_whitening_step_equal_bits`, `test_rnd_xorshift32_step_basic`

- `RND_002` -- NULL pointer rejection
  - `test_rnd_bool_null`, `test_rnd_choose_index_null`, `test_rnd_discrete_null`
  - `test_rnd_mask_null`, `test_rnd_mask_null_result_only`, `test_rnd_null_errors`
  - `test_rnd_rand_bool_null_result`, `test_rnd_rand_bool_null_state`
  - `test_rnd_rand_bool_null_state_bv2`, `test_rnd_rand_bounded_null_result`
  - `test_rnd_rand_bounded_null_state`, `test_rnd_rand_mask_null`, `test_rnd_rand_range_null`
  - `test_rnd_rand_range_null_result`, `test_rnd_rand_range_null_state`
  - `test_rnd_reservoir_step_null`, `test_rnd_sample_discrete_q16_null`, `test_rnd_shuffle_null`
  - `test_rnd_shuffle_null_next_state`, `test_rnd_shuffle_null_values`, `test_rnd_shuffle_step_null`
  - `test_rnd_whitening_step_null`, `test_rnd_xorshift32_step_null`

- `RND_003` -- Overflow/error detection
  - `test_rnd_choose_index_zero_count`, `test_rnd_rand_bounded_zero_bound`
  - `test_rnd_rand_mask_invalid_width`, `test_rnd_shuffle_count_zero`, `test_rnd_shuffle_index_neg`
  - `test_rnd_shuffle_step_invalid`, `test_rnd_whitening_step_invalid_bit`
  - `test_rnd_xorshift32_step_edge_zero_recovery_exact`, `test_rnd_xorshift32_zero`

- `RND_004` -- Boundary value correctness
  - `test_random_incremental_edge_wave`, `test_rnd_edge_paths`
  - `test_rnd_rand_range_edge_int_min_singleton_exact`
  - `test_rnd_sample_discrete_q16_edge_equal_boundary_selects_next_exact`

#### Function-Level Requirement Coverage -- si32_random

- `RND_005` -- `si32_rnd_shuffle_step_f` SHALL perform one Fisher-Yates shuffle step, generating a random swap target in [0, index] from the PRNG state and swapping values[index] with values[j].
  - `test_rnd_mask_null_result_only`, `test_rnd_mask_width_32`, `test_rnd_rand_mask_basic`
  - `test_rnd_rand_mask_invalid_width`, `test_rnd_rand_mask_null`, `test_rnd_rand_range_null_result`
  - `test_rnd_rand_range_null_state`, `test_rnd_reservoir_step_basic`
  - `test_rnd_sample_discrete_last`, `test_rnd_shuffle_bad_index`, `test_rnd_shuffle_null`
  - `test_rnd_shuffle_null_next_state`, `test_rnd_shuffle_null_values`
  - `test_rnd_shuffle_step_invalid`, `test_rnd_shuffle_step_null`

- `RND_006` -- `si32_rnd_sample_discrete_q16_f` SHALL sample from a discrete distribution by linear scan of a cumulative Q16 probability array and return the first index where cumulative_q16[i] > ticket_q16.
  - `test_rnd_rand_bool_null_result`, `test_rnd_rand_mask_w32`
  - `test_rnd_rand_range_edge_int_min_singleton_exact`, `test_rnd_sample_discrete_q16_null`
  - `test_rnd_shuffle_count_zero`, `test_rnd_shuffle_null_next_state`, `test_rnd_shuffle_step_basic`
  - `test_rnd_shuffle_step_null`, `test_rnd_xorshift32_zero`

- `RND_007` -- `si32_rnd_choose_index_from_hash_f` SHALL map a hash value into [0, count) via unsigned modulo reduction and return SI32_ERROR_DOMAIN when count <= 0.
  - `test_rnd_choose_index_in_range`, `test_rnd_choose_index_null`, `test_rnd_rand_range_mixed`
  - `test_rnd_rand_range_shuffle_step_mixed`, `test_rnd_reservoir_step_basic`
  - `test_rnd_xorshift32_step_basic`, `test_rnd_xorshift32_step_null`

- `RND_008` -- `si32_rnd_xorshift32_step_f` SHALL advance a 32-bit XORshift32 PRNG state in place using the (13, 17, 5) shift triple, substituting 1 for a zero state before the shift sequence.
  - `test_rnd_rand_bool_null_state`, `test_rnd_rand_bool_valid`
  - `test_rnd_rand_range_edge_int_min_singleton_exact`, `test_rnd_reservoir_step_basic`
  - `test_rnd_sample_discrete_q16_edge_equal_boundary_selects_next_exact`
  - `test_rnd_shuffle_step_invalid`, `test_rnd_shuffle_step_valid`, `test_rnd_xorshift32_step_null`

- `RND_009` -- `si32_rnd_whitening_step_f` SHALL de-bias two raw entropy bits at caller-specified positions using the von Neumann extractor, returning -1 in out_bit when the pair is discarded; SHALL return `SI32_ERROR_OUT_OF_RANGE` when `bit_a` or `bit_b` is outside [0, 31].
  - `test_rnd_sample_discrete_q16_basic`, `test_rnd_sample_discrete_q16_null`
  - `test_rnd_whitening_step_null`

- `RND_010` -- `si32_rnd_bernoulli_q16_f` SHALL return SI32_TRUE with probability prob_q16 / 65536 and SI32_FALSE otherwise using a threshold comparison on the uniform random ticket.
  - `test_rnd_reservoir_step_basic`, `test_rnd_whitening_step_basic`, `test_rnd_whitening_step_null`

- `RND_011` -- `si32_rnd_reservoir_step_f` SHALL perform one step of Knuth's reservoir sampling (Algorithm R, k=1), updating the reservoir to candidate with probability 1 / n.
  - `test_rnd_bernoulli_q16_basic`, `test_rnd_discrete_null`, `test_rnd_reservoir_replace`
  - `test_rnd_reservoir_step_null`, `test_rnd_shuffle_count_zero`, `test_rnd_whitening_step_basic`

- `RND_012` -- `si32_rnd_seed_mix_f` SHALL improve the bit distribution of a raw seed value using a deterministic mixing transform and return the mixed seed.
  - `test_rnd_reservoir_step_basic`, `test_rnd_reservoir_step_null`
  - `test_rnd_seed_mix_deterministic`

- `RND_013` -- `si32_rnd_splitmix32_step_f` SHALL advance a SplitMix32 PRNG by one step and return the next pseudo-random value (which is also the new state).
  - `test_rnd_reservoir_step_basic`, `test_rnd_seed_mix_deterministic`
  - `test_rnd_seed_mix_different_inputs`, `test_rnd_splitmix32_deterministic`

- `RND_017` -- `si32_rnd_pcg_jump_f` SHALL advance a PCG-style PRNG state forward by delta steps using a closed-form jump function and return the resulting state.
  - `test_rnd_pcg_jump_deterministic`, `test_rnd_reservoir_step_basic`
  - `test_rnd_splitmix32_deterministic`, `test_rnd_splitmix32_varies`

### si32_range

**Test file:** `test_si32_range.c` -- **57 tests**

#### Requirement Coverage -- si32_range

- `RNG_001` -- Correct computation for valid inputs
  - `test_rng_align_down_pow2`
  - `test_rng_align_down_pow2_align_up_pow2_distance_wrapped_inverse_lerp_mixed`
  - `test_rng_align_up_pow2`, `test_rng_align_up_pow2_bezier2_cubic_interp_inverse_lerp_mixed`
  - `test_rng_align_up_pow2_bezier2_inverse_lerp_next_multiple_mixed`, `test_rng_bezier2_basic`
  - `test_rng_branch_coverage`, `test_rng_cubic_interp_basic`, `test_rng_distance_wrapped`
  - `test_rng_distance_wrapped_bv2`, `test_rng_distance_wrapped_half`, `test_rng_inverse_lerp_basic`
  - `test_rng_is_aligned_pow2`, `test_rng_lerp3_basic`, `test_rng_map_range`
  - `test_rng_next_multiple`, `test_rng_next_multiple_aligned`, `test_rng_ramp`
  - `test_rng_round_down_to_multiple`, `test_rng_round_up_aligned`, `test_rng_round_up_to_multiple`
  - `test_rng_smoothstep_coverage`, `test_rng_smoothstep_i_basic`, `test_rng_step`
  - `test_rng_within_tolerance`

- `RNG_002` -- NULL pointer rejection
  - `test_rng_bezier2_null`, `test_rng_cubic_interp_null`, `test_rng_distance_wrapped_null`
  - `test_rng_inverse_lerp_null`, `test_rng_lerp3_null`, `test_rng_map_range_clamp_null`
  - `test_rng_null_errors`, `test_rng_smoothstep_i_null`, `test_rng_wrap_range_inc_null`
  - `test_rng_wrap_range_null`

- `RNG_003` -- Overflow/error detection
  - `test_rng_align_down_pow2_align_up_pow2_clamp_distance_wrapped_overflow`
  - `test_rng_bezier2_overflow`, `test_rng_bezier2_positive_overflow_branch`
  - `test_rng_cubic_interp_overflow`, `test_rng_cubic_interp_overflow_opposite_sign`
  - `test_rng_inverse_lerp_neg_overflow`, `test_rng_lerp3_overflow`
  - `test_rng_lerp3_positive_overflow_branch`, `test_rng_map_range_neg_overflow`
  - `test_rng_map_range_overflow`, `test_rng_overflow_paths`, `test_rng_round_up_overflow`
  - `test_rng_wrap_range_neg`

- `RNG_004` -- Boundary value correctness
  - `test_range_incremental_edge_wave`, `test_rng_clamp_edge_equal_bounds_exact`
  - `test_rng_clamp_errors`, `test_rng_clamp_nominal`, `test_rng_map_range_clamp_basic`
  - `test_rng_min_max`, `test_rng_wrap_range`, `test_rng_wrap_range_inc_basic`
  - `test_rng_wrap_range_negative`

#### Function-Level Requirement Coverage -- si32_range

- `RNG_005` -- `si32_rng_align_up_pow2_f` SHALL round a value up to the nearest power-of-two boundary and return SI32_ERROR_OVERFLOW when the result would exceed INT32_MAX.
  - `test_rng_align_down_pow2`, `test_rng_cubic_interp_basic`, `test_rng_round_up_to_multiple`

- `RNG_006` -- `si32_rng_is_aligned_pow2_f` SHALL return SI32_TRUE when value is an exact multiple of a power-of-two boundary and SI32_FALSE otherwise, including for non-power-of-two alignment.
  - `test_rng_align_down_pow2`, `test_rng_align_up_pow2`

- `RNG_007` -- `si32_rng_map_range_f` SHALL linearly map a value from [in_min, in_max] to [out_min, out_max] and return SI32_ERROR_DIVIDE_BY_ZERO when in_min == in_max.
  - `test_rng_distance_wrapped_null`, `test_rng_is_aligned_pow2`, `test_rng_min_max`
  - `test_rng_overflow_paths`, `test_rng_wrap_range_null`

- `RNG_008` -- `si32_rng_wrap_range_f` SHALL wrap a value into the half-open interval [lo, hi) and return SI32_ERROR_DOMAIN when hi <= lo.
  - `test_rng_map_range`, `test_rng_map_range_overflow`, `test_rng_min_max`
  - `test_rng_next_multiple_aligned`, `test_rng_overflow_paths`, `test_rng_round_up_aligned`

- `RNG_009` -- `si32_rng_distance_wrapped_f` SHALL compute the shortest circular distance between two values modulo period and return SI32_ERROR_DOMAIN when period <= 0.
  - `test_rng_map_range`, `test_rng_map_range_overflow`, `test_rng_next_multiple_aligned`
  - `test_rng_round_up_overflow`, `test_rng_wrap_range`, `test_rng_wrap_range_neg`
  - `test_rng_wrap_range_negative`, `test_rng_wrap_range_null`

- `RNG_010` -- `si32_rng_next_multiple_f` SHALL return the smallest non-negative multiple of multiple that is >= value and return SI32_ERROR_DOMAIN when multiple <= 0.
  - `test_rng_distance_wrapped_bv2`, `test_rng_round_up_aligned`, `test_rng_step`
  - `test_rng_within_tolerance`

- `RNG_011` -- `si32_rng_smoothstep_i_f` SHALL compute the integer Hermite smoothstep between edge0 and edge1 and return SI32_ERROR_DOMAIN when edge0 >= edge1.
  - `test_rng_cubic_interp_basic`, `test_rng_cubic_interp_null`, `test_rng_smoothstep_i_null`
  - `test_rng_wrap_range_inc_basic`, `test_rng_wrap_range_inc_null`

- `RNG_012` -- `si32_rng_inverse_lerp_f` SHALL compute the interpolation parameter t such that lerp(a, b, t) == x and return SI32_ERROR_DIVIDE_BY_ZERO when a == b.
  - `test_rng_distance_wrapped_null`, `test_rng_inverse_lerp_null`, `test_rng_map_range_clamp_basic`
  - `test_rng_map_range_clamp_null`, `test_rng_map_range_neg_overflow`

- `RNG_013` -- `si32_rng_bezier2_f` SHALL evaluate a quadratic Bezier curve at Q16 parameter t using De Casteljau's algorithm and return SI32_ERROR_OVERFLOW when intermediates exceed 64-bit range.
  - `test_rng_bezier2_null`, `test_rng_bezier2_overflow`, `test_rng_inverse_lerp_neg_overflow`
  - `test_rng_lerp3_overflow`, `test_rng_map_range_neg_overflow`, `test_rng_smoothstep_i_basic`
  - `test_rng_smoothstep_i_null`

- `RNG_014` -- `si32_rng_within_tolerance_f` SHALL return SI32_TRUE when \
  - `test_rng_distance_wrapped`, `test_rng_step`

- `RNG_015` -- `si32_rng_map_range_clamp_f` SHALL map and clamp a value from one range to another, clamping the output to [out_min, out_max], and return SI32_ERROR_DIVIDE_BY_ZERO when in_min == in_max.
  - `test_rng_map_range_clamp_null`, `test_rng_next_multiple`, `test_rng_ramp`

- `RNG_016` -- `si32_rng_lerp3_f` SHALL compute a barycentric weighted interpolation of three values and return SI32_ERROR_DIVIDE_BY_ZERO when w_total == 0.
  - `test_rng_bezier2_basic`, `test_rng_bezier2_null`, `test_rng_bezier2_overflow`
  - `test_rng_bezier2_positive_overflow_branch`, `test_rng_inverse_lerp_neg_overflow`
  - `test_rng_lerp3_null`, `test_rng_lerp3_overflow`

- `RNG_017` -- `si32_rng_cubic_interp_f` SHALL evaluate a cubic Hermite spline at Q16 parameter t using 64-bit intermediates and return SI32_ERROR_OVERFLOW when the result exceeds INT32 range.
  - `test_rng_bezier2_positive_overflow_branch`, `test_rng_cubic_interp_null`
  - `test_rng_cubic_interp_overflow`, `test_rng_lerp3_basic`, `test_rng_lerp3_null`
  - `test_rng_lerp3_positive_overflow_branch`

- `RNG_018` -- `si32_rng_wrap_range_inc_f` SHALL wrap a value into the inclusive interval [lo, hi] and return SI32_ERROR_DOMAIN when hi < lo.
  - `test_rng_cubic_interp_overflow_opposite_sign`, `test_rng_inverse_lerp_basic`
  - `test_rng_inverse_lerp_null`, `test_rng_round_up_overflow`, `test_rng_wrap_range_inc_null`

- `RNG_026` -- `si32_rng_ramp_f(value, slope, offset)` SHALL return `max(0, slope * value + offset)`, clamping to `[0, INT32_MAX]` using 64-bit intermediate arithmetic.
  - `test_rng_next_multiple`, `test_rng_within_tolerance`

- `RNG_027` -- `si32_rng_max_f` SHALL return the greater of two values with no overflow.
  - `test_rng_align_up_pow2`, `test_rng_is_aligned_pow2`

- `RNG_028` -- `si32_rng_min_f` SHALL return the lesser of two values with no overflow.
  - `test_rng_align_up_pow2`, `test_rng_is_aligned_pow2`

- `RNG_029` -- `si32_rng_step_f` SHALL return 0 when x < edge and 1 when x >= edge, implementing the Heaviside step function.
  - `test_rng_distance_wrapped`, `test_rng_wrap_range`

### si32_rational

**Test file:** `test_si32_rational.c` -- **101 tests**

#### Requirement Coverage -- si32_rational

- `RAT_001` -- Correct computation for valid inputs
  - `test_rat_add_approx_q16_div_make_mixed`, `test_rat_add_basic`, `test_rat_add_den_underflow`
  - `test_rat_add_gcd_reduction`, `test_rat_add_mediant_mul_reduce_mixed`
  - `test_rat_add_num_underflow`, `test_rat_add_reduce`
  - `test_rat_approx_q16_cmp_make_mediant_mixed`, `test_rat_best_approx_q16_basic`
  - `test_rat_best_rational_approx_pi`, `test_rat_best_rational_approx_small_denom`, `test_rat_cmp`
  - `test_rat_cmp_equal`, `test_rat_cmp_less`, `test_rat_coverage`, `test_rat_div_basic`
  - `test_rat_make_valid`, `test_rat_mediant_basic`, `test_rat_mediant_denominator_underflow`
  - `test_rat_mediant_num_underflow`, `test_rat_mul_basic`, `test_rat_mul_den_underflow`
  - `test_rat_mul_gcd_reduction`, `test_rat_mul_reduce`, `test_rat_reduce_basic`
  - `test_rat_reduce_negative`, `test_rat_rescale_bankers_basic`, `test_rat_rescale_bankers_even`
  - `test_rat_rescale_bankers_half_down`, `test_rat_rescale_bankers_half_up`
  - `test_rat_rescale_bankers_odd`, `test_rat_rescale_bankers_round_away_negative`
  - `test_rat_rescale_bankers_round_away_positive`, `test_rat_rescale_bankers_tie`
  - `test_rat_rescale_bankers_tie_even`, `test_rat_rescale_bankers_tie_odd`
  - `test_rat_rescale_ceil_basic`, `test_rat_rescale_ceil_pos`, `test_rat_rescale_errors`
  - `test_rat_rescale_floor_basic`, `test_rat_rescale_floor_negative`
  - `test_rat_rescale_nearest_basic`, `test_rat_rescale_nearest_half`, `test_rat_sub_basic`

- `RAT_002` -- NULL pointer rejection
  - `test_rat_add_null`, `test_rat_cmp_null`, `test_rat_make_null`, `test_rat_null_checks`
  - `test_rat_reduce_null`, `test_rat_rescale_bankers_null`, `test_rat_rescale_ceil_null`
  - `test_rat_rescale_floor_null`, `test_rat_rescale_nearest_null`

- `RAT_003` -- Overflow/error detection
  - `test_rat_add_approx_q16_cmp_div_overflow`, `test_rat_add_cmp_div_make_overflow`
  - `test_rat_add_den_overflow_neg`, `test_rat_add_denom_overflow`
  - `test_rat_add_denominator_positive_overflow_only`, `test_rat_add_overflow`
  - `test_rat_best_approx_domain`, `test_rat_cmp_cross_overflow`, `test_rat_cmp_neg_denom`
  - `test_rat_cmp_neg_denominator`, `test_rat_div_by_zero`, `test_rat_div_by_zero_bv2`
  - `test_rat_div_zero`, `test_rat_make_zero_denom`, `test_rat_make_zero_denom_bv2`
  - `test_rat_mediant_den_overflow`, `test_rat_mediant_num_overflow`, `test_rat_mediant_overflow`
  - `test_rat_mediant_zero_denominator`, `test_rat_mul_denom_overflow`, `test_rat_mul_overflow`
  - `test_rat_mul_overflow_neg`, `test_rat_overflow_paths`, `test_rat_reduce_neg_denom`
  - `test_rat_rescale_bankers_neg_tie`, `test_rat_rescale_bankers_negative_overflow_result`
  - `test_rat_rescale_bankers_positive_overflow_result`, `test_rat_rescale_ceil_neg`
  - `test_rat_rescale_ceil_overflow`, `test_rat_rescale_ceil_overflow_neg`
  - `test_rat_rescale_floor_denom_zero`, `test_rat_rescale_floor_div_zero`
  - `test_rat_rescale_floor_neg`, `test_rat_rescale_floor_overflow`
  - `test_rat_rescale_floor_overflow_neg`, `test_rat_rescale_nearest_neg`
  - `test_rat_rescale_nearest_neg_rem`, `test_rat_rescale_round_overflow_neg`
  - `test_rat_sub_min_overflow`, `test_rat_sub_num_overflow`, `test_rat_sub_overflow`
  - `test_rat_sub_overflow_bv2`, `test_rat_sub_overflow_neg`

- `RAT_004` -- Boundary value correctness
  - `test_rat_reduce_edge`, `test_rat_reduce_edge_already_coprime_exact`
  - `test_rat_sub_min_numerator`, `test_rat_sub_min_val`, `test_rational_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_rational

- `RAT_005` -- `si32_rat_sub_f` SHALL subtract two rational numbers using cross-multiplication, returning SI32_ERROR_OVERFLOW when the numerator or denominator would exceed 32-bit range.
  - `test_rat_add_basic`, `test_rat_add_null`, `test_rat_best_approx_domain`
  - `test_rat_best_rational_approx_pi`, `test_rat_best_rational_approx_small_denom`, `test_rat_cmp`
  - `test_rat_cmp_cross_overflow`, `test_rat_cmp_neg_denom`, `test_rat_reduce_edge`
  - `test_rat_reduce_neg_denom`, `test_rat_reduce_negative`, `test_rat_rescale_bankers_odd`
  - `test_rat_rescale_bankers_tie_even`, `test_rat_rescale_floor_denom_zero`
  - `test_rat_rescale_nearest_neg`, `test_rat_sub_overflow_bv2`

- `RAT_006` -- `si32_rat_mul_f` SHALL multiply two rational numbers with pre-reduction to prevent intermediate overflow, returning SI32_ERROR_OVERFLOW when the result cannot be represented.
  - `test_rat_add_basic`, `test_rat_add_den_overflow_neg`, `test_rat_add_den_underflow`
  - `test_rat_add_denom_overflow`, `test_rat_add_gcd_reduction`, `test_rat_add_num_underflow`
  - `test_rat_add_overflow`, `test_rat_add_reduce`, `test_rat_best_approx_domain`
  - `test_rat_cmp_neg_denominator`, `test_rat_make_zero_denom_bv2`, `test_rat_rescale_nearest_half`
  - `test_rat_sub_basic`, `test_rat_sub_min_overflow`

- `RAT_007` -- `si32_rat_div_f` SHALL divide two rational numbers by inverting the divisor, returning SI32_ERROR_DIVIDE_BY_ZERO when the divisor numerator is zero.
  - `test_rat_add_overflow`, `test_rat_best_approx_domain`, `test_rat_div_by_zero`
  - `test_rat_mul_basic`, `test_rat_mul_overflow`, `test_rat_rescale_bankers_tie_even`
  - `test_rat_sub_basic`, `test_rat_sub_overflow_neg`

- `RAT_008` -- `si32_rat_rescale_floor_f` SHALL rescale a rational to a new denominator rounding toward negative infinity, returning SI32_ERROR_DIVIDE_BY_ZERO for zero denominator.
  - `test_rat_add_den_overflow_neg`, `test_rat_best_approx_domain`, `test_rat_best_approx_q16_basic`
  - `test_rat_best_rational_approx_pi`, `test_rat_cmp`, `test_rat_div_basic`, `test_rat_div_by_zero`
  - `test_rat_div_by_zero_bv2`, `test_rat_div_zero`, `test_rat_mul_overflow`
  - `test_rat_mul_overflow_neg`, `test_rat_reduce_edge`, `test_rat_rescale_floor_neg`
  - `test_rat_rescale_floor_null`, `test_rat_sub_min_numerator`, `test_rat_sub_min_val`
  - `test_rat_sub_overflow`, `test_rat_sub_overflow_neg`

- `RAT_009` -- `si32_rat_rescale_ceil_f` SHALL rescale a rational to a new denominator rounding toward positive infinity, returning SI32_ERROR_DIVIDE_BY_ZERO for zero denominator.
  - `test_rat_add_denom_overflow`, `test_rat_best_approx_domain`, `test_rat_div_by_zero_bv2`
  - `test_rat_mediant_basic`, `test_rat_mul_denom_overflow`, `test_rat_mul_overflow_neg`
  - `test_rat_reduce_edge`, `test_rat_rescale_ceil_null`, `test_rat_rescale_floor_basic`
  - `test_rat_rescale_floor_div_zero`, `test_rat_rescale_floor_neg`
  - `test_rat_rescale_floor_overflow`, `test_rat_rescale_floor_overflow_neg`
  - `test_rat_sub_overflow`

- `RAT_010` -- `si32_rat_rescale_nearest_f` SHALL rescale a rational to a new denominator rounding to nearest (ties away from zero), returning SI32_ERROR_DIVIDE_BY_ZERO for zero denominator.
  - `test_rat_add_reduce`, `test_rat_best_approx_domain`, `test_rat_mediant_den_overflow`
  - `test_rat_mediant_overflow`, `test_rat_mul_reduce`, `test_rat_rescale_ceil_basic`
  - `test_rat_rescale_ceil_null`, `test_rat_rescale_ceil_pos`, `test_rat_rescale_floor_overflow`
  - `test_rat_rescale_nearest_neg_rem`, `test_rat_rescale_nearest_null`, `test_rat_sub_overflow`

- `RAT_011` -- `si32_rat_rescale_bankers_f` SHALL rescale a rational to a new denominator using banker's rounding (ties to even), returning SI32_ERROR_DIVIDE_BY_ZERO for zero denominator.
  - `test_rat_add_denominator_positive_overflow_only`, `test_rat_add_gcd_reduction`
  - `test_rat_best_approx_q16_basic`, `test_rat_mediant_num_overflow`
  - `test_rat_mediant_num_underflow`, `test_rat_mul_denom_overflow`, `test_rat_mul_gcd_reduction`
  - `test_rat_mul_reduce`, `test_rat_reduce_edge`, `test_rat_rescale_bankers_even`
  - `test_rat_rescale_bankers_half_down`, `test_rat_rescale_bankers_half_up`
  - `test_rat_rescale_bankers_null`, `test_rat_rescale_bankers_positive_overflow_result`
  - `test_rat_rescale_bankers_round_away_negative`, `test_rat_rescale_bankers_round_away_positive`
  - `test_rat_rescale_ceil_neg`, `test_rat_rescale_ceil_overflow`, `test_rat_rescale_floor_div_zero`
  - `test_rat_rescale_floor_negative`, `test_rat_rescale_nearest_basic`
  - `test_rat_rescale_nearest_neg`, `test_rat_rescale_nearest_null`, `test_rat_sub_min_numerator`
  - `test_rat_sub_overflow`

- `RAT_012` -- `si32_rat_mediant_f` SHALL compute the mediant fraction (a+c)/(b+d) of two rationals, returning SI32_ERROR_OVERFLOW for sum overflow.
  - `test_rat_add_num_underflow`, `test_rat_best_approx_domain`
  - `test_rat_mediant_denominator_underflow`, `test_rat_mediant_num_overflow`
  - `test_rat_mediant_overflow`, `test_rat_mul_den_underflow`
  - `test_rat_rescale_bankers_negative_overflow_result`
  - `test_rat_rescale_bankers_positive_overflow_result`, `test_rat_rescale_ceil_overflow_neg`
  - `test_rat_rescale_floor_basic`, `test_rat_rescale_floor_null`
  - `test_rat_rescale_floor_overflow_neg`

- `RAT_013` -- `si32_rat_best_rational_approx_q16_f` SHALL find the best rational approximation to a Q16 fixed-point value within max_denominator using the Stern-Brocot tree, returning SI32_ERROR_DOMAIN when max_denominator <= 0.
  - `test_rat_best_approx_domain`, `test_rat_best_approx_q16_basic`
  - `test_rat_best_rational_approx_small_denom`, `test_rat_mediant_num_underflow`
  - `test_rat_rescale_bankers_basic`, `test_rat_rescale_bankers_neg_tie`
  - `test_rat_rescale_bankers_null`, `test_rat_sub_overflow`

### si32_redundancy

**Test file:** `test_si32_redundancy.c` -- **94 tests**

#### Requirement Coverage -- si32_redundancy

- `RED_001` -- Correct computation for valid inputs
  - `test_red_agreement_count_all`, `test_red_agreement_count_confidence_update_q16_et_al_mixed`
  - `test_red_agreement_count_outlier_index3_vote_2oo2_vote_2oo3_mixed`
  - `test_red_channel_disagreement_span_basic`, `test_red_channel_span`, `test_red_confidence`
  - `test_red_confidence_update_q16_basic`, `test_red_confidence_weighted_mean_q16_basic`
  - `test_red_crosscheck_rate_basic`, `test_red_disagree_matrix_bad_count`
  - `test_red_disagreement_matrix`, `test_red_disagreement_matrix_basic`
  - `test_red_disagreement_matrix_bv2`, `test_red_disagreement_matrix_count_too_high`
  - `test_red_fuse_triple_median`, `test_red_outlier_b`, `test_red_outlier_b_is_outlier`
  - `test_red_outlier_c`, `test_red_outlier_c_is_outlier`, `test_red_outlier_index3`
  - `test_red_outlier_index3_a_outlier`, `test_red_outlier_index3_a_outlier_bv2`
  - `test_red_outlier_index3_b_outlier`, `test_red_outlier_index3_c_outlier`
  - `test_red_outlier_index3_c_outlier_bv2`, `test_red_outlier_index3_second_term_false_paths`
  - `test_red_pair_consistent`, `test_red_pair_consistent_exact`, `test_red_pair_consistent_false`
  - `test_red_pair_consistent_true`, `test_red_pair_inconsistent`, `test_red_sensor_fuse`
  - `test_red_sensor_fuse_a_median_condition_branches`, `test_red_sensor_fuse_a_median_descending`
  - `test_red_sensor_fuse_b_median`, `test_red_sensor_fuse_diverged`
  - `test_red_sensor_fuse_dual_fallback`, `test_red_sensor_fuse_median_a`
  - `test_red_sensor_fuse_triple_a_median`, `test_red_sensoruse_dual_q16_basic`
  - `test_red_triple_median_all_same`, `test_red_triple_median_basic`, `test_red_vote_1oo2_basic`
  - `test_red_vote_1oo2_prefer0`, `test_red_vote_2oo2_agree`, `test_red_vote_2oo2_disagree`
  - `test_red_vote_2oo3_a_b_agree`, `test_red_vote_2oo3_a_c_agree`, `test_red_vote_2oo3_all_agree`
  - `test_red_vote_2oo3_all_disagree`, `test_red_vote_2oo3_b_c_agree`, `test_red_vote_2oo3_branches`
  - `test_red_vote_2oo3_one_outlier`, `test_red_vote_2oo4`, `test_red_vote_2oo4_basic`
  - `test_red_vote_2oo4_no_agree`, `test_red_vote_masked`, `test_red_vote_masked_all_same`
  - `test_red_vote_masked_basic`, `test_red_vote_masked_count_too_high`
  - `test_red_vote_masked_disagreement`, `test_red_vote_masked_no_majority`
  - `test_redundancy_no_outlier`

- `RED_002` -- NULL pointer rejection
  - `test_red_agreement_count_null`, `test_red_agreement_count_null_result`
  - `test_red_channel_disagreement_span_null`, `test_red_conf_weighted_null_result`
  - `test_red_conf_weighted_null_w`, `test_red_confidence_update_q16_null`
  - `test_red_confidence_weighted_mean_q16_null`, `test_red_confidence_weighted_null`
  - `test_red_crosscheck_rate_null`, `test_red_disagree_span_null`
  - `test_red_disagree_span_null_result`, `test_red_disagreement_matrix_null`
  - `test_red_fuse_triple_null`, `test_red_outlier_index3_null`, `test_red_sensoruse_dual_q16_null`
  - `test_red_triple_median_null`, `test_red_vote_1oo2_null`, `test_red_vote_1oo2_null_bv2`
  - `test_red_vote_2oo2_null`, `test_red_vote_2oo3_null`, `test_red_vote_2oo4_null`
  - `test_red_vote_masked_null`

- `RED_003` -- Overflow/error detection
  - `test_red_agreement_count_zero`, `test_red_disagree_span_overflow`
  - `test_redundancy_span_neg_count`

- `RED_004` -- Boundary value correctness
  - `test_red_confidence_weighted_mean_q16_edge_equal_weights_exact`
  - `test_red_vote_2oo3_edge_tolerance_boundary_exact`
  - `test_red_vote_masked_edge_tie_no_majority_exact`, `test_redundancy_confidence_clamp`
  - `test_redundancy_confidence_clamp_upper`, `test_redundancy_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_redundancy

- `RED_005` -- `si32_red_outlier_index3_f` SHALL identify the index of the outlier in a three-channel set using pairwise agreement, returning SI32_ERROR_NOT_FOUND when all three channels agree within tolerance.
  - `test_red_agreement_count_null_result`, `test_red_disagreement_matrix`
  - `test_red_disagreement_matrix_basic`, `test_red_disagreement_matrix_bv2`
  - `test_red_disagreement_matrix_count_too_high`, `test_red_fuse_triple_median`
  - `test_red_fuse_triple_null`, `test_red_outlier_b`, `test_red_outlier_b_is_outlier`
  - `test_red_outlier_index3_a_outlier_bv2`, `test_red_outlier_index3_c_outlier`
  - `test_red_outlier_index3_c_outlier_bv2`, `test_red_outlier_index3_null`
  - `test_red_triple_median_all_same`, `test_red_triple_median_basic`, `test_red_vote_1oo2_null_bv2`
  - `test_red_vote_1oo2_prefer0`, `test_red_vote_2oo3_branches`, `test_red_vote_masked`
  - `test_redundancy_confidence_clamp_upper`

- `RED_006` -- `si32_red_channel_disagreement_span_f` SHALL compute the maximum pairwise disagreement across count channels, returning SI32_ERROR_OUT_OF_RANGE for count < 1.
  - `test_red_channel_disagreement_span_null`, `test_red_conf_weighted_null_result`
  - `test_red_conf_weighted_null_w`, `test_red_disagree_span_null`, `test_red_outlier_b`
  - `test_red_outlier_c`, `test_red_outlier_index3`, `test_red_vote_1oo2_basic`
  - `test_red_vote_1oo2_null`, `test_red_vote_2oo3_branches`, `test_redundancy_no_outlier`

- `RED_007` -- `si32_red_confidence_weighted_mean_q16_f` SHALL compute a Q16 confidence-weighted average across count channels, returning SI32_ERROR_DOMAIN when total weight is zero.
  - `test_red_agreement_count_zero`, `test_red_channel_disagreement_span_basic`
  - `test_red_channel_disagreement_span_null`, `test_red_channel_span`
  - `test_red_conf_weighted_null_w`, `test_red_confidence_weighted_mean_q16_null`
  - `test_red_outlier_b_is_outlier`, `test_red_outlier_c_is_outlier`, `test_red_outlier_index3`
  - `test_red_vote_2oo3_a_c_agree`, `test_red_vote_2oo3_b_c_agree`
  - `test_red_vote_2oo3_edge_tolerance_boundary_exact`

- `RED_008` -- `si32_red_confidence_update_q16_f` SHALL update a Q16 confidence level by a scaled delta, clamping the result to [0, SI32_Q16_ONE].
  - `test_red_channel_span`, `test_red_confidence_update_q16_null`
  - `test_red_confidence_weighted_mean_q16_basic`, `test_red_confidence_weighted_mean_q16_null`
  - `test_red_disagreement_matrix`, `test_red_outlier_index3`, `test_red_vote_masked`
  - `test_redundancy_confidence_clamp`, `test_redundancy_no_outlier`
  - `test_redundancy_span_neg_count`

- `RED_009` -- `si32_red_crosscheck_rate_f` SHALL compare two sensor values within tolerance and store SI32_TRUE or SI32_FALSE based on agreement.
  - `test_red_confidence_update_q16_basic`, `test_red_confidence_update_q16_null`
  - `test_red_crosscheck_rate_null`

- `RED_010` -- `si32_red_sensor_fuse_dual_q16_f` SHALL fuse two sensor channels weighted by Q16 confidence values, falling back to primary when channels diverge beyond tolerance_q16.
  - `test_red_channel_span`, `test_red_confidence`, `test_red_crosscheck_rate_basic`
  - `test_red_crosscheck_rate_null`, `test_red_disagree_span_overflow`, `test_red_outlier_c`
  - `test_red_sensor_fuse_a_median_condition_branches`, `test_red_sensor_fuse_a_median_descending`
  - `test_red_sensoruse_dual_q16_null`

- `RED_011` -- `si32_red_sensor_fuse_triple_median_f` SHALL select the median of three sensor channels as the fused output.
  - `test_red_disagree_span_null_result`, `test_red_disagreement_matrix`
  - `test_red_fuse_triple_median`, `test_red_outlier_index3_a_outlier_bv2`
  - `test_red_outlier_index3_b_outlier`, `test_red_outlier_index3_c_outlier_bv2`
  - `test_red_outlier_index3_second_term_false_paths`
  - `test_red_sensor_fuse_a_median_condition_branches`, `test_red_sensor_fuse_a_median_descending`
  - `test_red_sensor_fuse_b_median`, `test_red_sensor_fuse_dual_fallback`
  - `test_red_triple_median_basic`, `test_red_triple_median_null`, `test_red_vote_2oo3_all_agree`
  - `test_red_vote_2oo3_all_disagree`, `test_red_vote_2oo3_one_outlier`

- `RED_012` -- `si32_red_vote_2oo4_f` SHALL select the value agreed upon by at least one pair among four channels, returning SI32_ERROR_DOMAIN when no pair agrees within tolerance.
  - `test_red_disagree_span_overflow`, `test_red_sensor_fuse`, `test_red_sensor_fuse_diverged`
  - `test_red_sensoruse_dual_q16_basic`, `test_red_sensoruse_dual_q16_null`
  - `test_red_vote_2oo4_null`

- `RED_013` -- `si32_red_vote_masked_f` SHALL perform majority voting across up to 32 channels using a validity bitmask, returning SI32_ERROR_DOMAIN when no majority exists.
  - `test_red_confidence_weighted_mean_q16_edge_equal_weights_exact`
  - `test_red_disagree_matrix_bad_count`, `test_red_disagreement_matrix`
  - `test_red_outlier_index3_b_outlier`, `test_red_sensor_fuse`, `test_red_sensor_fuse_diverged`
  - `test_red_sensor_fuse_median_a`, `test_red_vote_2oo3_edge_tolerance_boundary_exact`
  - `test_red_vote_2oo4`, `test_red_vote_2oo4_basic`, `test_red_vote_2oo4_no_agree`
  - `test_red_vote_2oo4_null`, `test_red_vote_masked_all_same`, `test_red_vote_masked_no_majority`
  - `test_red_vote_masked_null`

- `RED_014` -- `si32_red_disagreement_matrix_f` SHALL populate an N×N symmetric pairwise disagreement matrix for count channels, returning SI32_ERROR_OUT_OF_RANGE for count < 1 or > 32.
  - `test_red_disagreement_matrix_null`, `test_red_pair_consistent`, `test_red_pair_inconsistent`
  - `test_red_sensor_fuse_median_a`, `test_red_vote_2oo4`, `test_red_vote_2oo4_no_agree`
  - `test_red_vote_masked`, `test_red_vote_masked_basic`, `test_red_vote_masked_count_too_high`
  - `test_red_vote_masked_no_majority`, `test_red_vote_masked_null`

- `RED_015` -- `si32_red_agreement_count_f` SHALL count the number of channel pairs that agree within tolerance, returning SI32_ERROR_OUT_OF_RANGE for count < 1.
  - `test_red_agreement_count_null`, `test_red_disagreement_matrix`
  - `test_red_disagreement_matrix_count_too_high`, `test_red_outlier_index3_a_outlier`
  - `test_red_outlier_index3_c_outlier`, `test_red_sensor_fuse_dual_fallback`
  - `test_red_sensor_fuse_triple_a_median`, `test_red_vote_masked`
  - `test_red_vote_masked_count_too_high`

### si32_safestate

**Test file:** `test_si32_safestate.c` -- **29 tests**

#### Requirement Coverage -- si32_safestate

- `SS_001` -- Correct computation for valid inputs
  - `test_ss_dwell_ok_exact`, `test_ss_dwell_ok_no`, `test_ss_dwell_ok_yes`
  - `test_ss_dwell_step_changed`, `test_ss_dwell_step_increment`, `test_ss_dwell_step_reset`
  - `test_ss_guard_and_fail`, `test_ss_guard_and_pass`, `test_ss_guard_or_fail`
  - `test_ss_guard_or_pass`, `test_ss_is_safe_no`, `test_ss_is_safe_yes`
  - `test_ss_recheck_budget_errors`, `test_ss_recheck_budget_exceeded`
  - `test_ss_recheck_budget_remaining`, `test_ss_state_forbidden_no`, `test_ss_state_forbidden_yes`
  - `test_ss_transition_allowed_basic`, `test_ss_transition_allowed_denied`
  - `test_ss_transition_oor`

- `SS_002` -- NULL pointer rejection
  - `test_ss_dwell_step_null`, `test_ss_recheck_budget_null`, `test_ss_transition_null_table`

- `SS_003` -- Overflow/error detection
  - `test_ss_is_safe_neg`, `test_ss_state_forbidden_neg`, `test_ss_transition_invalid_count`

- `SS_004` -- Boundary value correctness
  - `test_safestate_incremental_edge_wave`, `test_ss_dwell_step_at_max`
  - `test_ss_state_forbidden_edge_bit31_exact`

#### Function-Level Requirement Coverage -- si32_safestate

- `SS_005` -- `si32_ss_is_safe_f` SHALL return `SI32_TRUE` for all states designated safe in the transition table, and `SI32_FALSE` otherwise.
  - `test_ss_dwell_step_increment`, `test_ss_dwell_step_reset`, `test_ss_is_safe_yes`
  - `test_ss_state_forbidden_neg`, `test_ss_transition_oor`

- `SS_006` -- `si32_ss_guard_and_f` SHALL return `SI32_TRUE` if and only if both input conditions are `SI32_TRUE`.
  - `test_ss_guard_and_pass`, `test_ss_is_safe_no`, `test_ss_is_safe_yes`

- `SS_007` -- `si32_ss_guard_or_f` SHALL return `SI32_TRUE` if at least one input condition is `SI32_TRUE`.
  - `test_ss_guard_and_fail`, `test_ss_guard_and_pass`, `test_ss_guard_or_pass`

- `SS_008` -- `si32_ss_recheck_budget_f` SHALL return the correct remaining tick budget and decrement correctly at each call; SHALL return `SI32_ERROR_INVALID_ARGUMENT` when `max_dwell_ticks < 0`.
  - `test_ss_guard_or_fail`, `test_ss_guard_or_pass`, `test_ss_is_safe_neg`
  - `test_ss_recheck_budget_null`, `test_ss_recheck_budget_remaining`, `test_ss_state_forbidden_neg`

### si32_schedule

**Test file:** `test_si32_schedule.c` -- **87 tests**

#### Requirement Coverage -- si32_schedule

- `SCH_001` -- Correct computation for valid inputs
  - `test_sch_age_of_info_basic`, `test_sch_age_of_information_backoff_exp2_et_al_mixed`
  - `test_sch_age_of_information_backoff_exp2_et_al_mixed_2`
  - `test_sch_age_of_information_backoff_exp2_et_al_mixed_3`, `test_sch_backoff_cap`
  - `test_sch_backoff_cap_below_base`, `test_sch_backoff_exp2_basic`
  - `test_sch_backoff_exp2_budget_consume_et_al_mixed`
  - `test_sch_backoff_exp2_budget_replenish_et_al_mixed`, `test_sch_backoff_exp2_doubling`
  - `test_sch_backoff_large_exp`, `test_sch_branch_coverage`, `test_sch_budget_consume_basic`
  - `test_sch_budget_consume_overdraw`, `test_sch_budget_consume_overdraw_bv2`
  - `test_sch_budget_deplete`, `test_sch_budget_replenish_basic`, `test_sch_budget_replenish_cap`
  - `test_sch_budget_replenish_capped`, `test_sch_budget_replenish_normal`
  - `test_sch_budget_replenish_partial`, `test_sch_coverage`, `test_sch_deadline_margin_missed`
  - `test_sch_deadline_margin_positive`, `test_sch_earliest_deadline_basic`
  - `test_sch_hyperperiod_lcm_basic`, `test_sch_jitter_bounds_step_basic`
  - `test_sch_jitter_from_period_positive`, `test_sch_overrun_step_basic`
  - `test_sch_overrun_step_multi`, `test_sch_period_miss_count_basic`
  - `test_sch_release_time_next_basic`, `test_sch_release_time_next_underflow`
  - `test_sch_release_time_normal`, `test_sch_schedule_slack_basic`, `test_sch_slot_index_basic`
  - `test_sch_slot_index_valid`, `test_sch_tdm_slot_basic`, `test_sch_timestamp_fresh_no`
  - `test_sch_timestamp_fresh_yes`, `test_sch_utilization_sum_q16_basic`
  - `test_schedule_backoff_cap`

- `SCH_002` -- NULL pointer rejection
  - `test_sch_age_of_info_null`, `test_sch_backoff_exp2_null`, `test_sch_budget_consume_null`
  - `test_sch_budget_replenish_null`, `test_sch_deadline_margin_null`
  - `test_sch_earliest_deadline_null`, `test_sch_earliest_deadline_null_result`
  - `test_sch_earliest_deadline_null_result_bv2`, `test_sch_hyperperiod_lcm_null`
  - `test_sch_jitter_bounds_step_null`, `test_sch_jitter_from_period_null`, `test_sch_null_errors`
  - `test_sch_overrun_step_null`, `test_sch_period_miss_count_null`, `test_sch_phase_error_mod_null`
  - `test_sch_release_time_next_null`, `test_sch_schedule_slack_null`, `test_sch_slot_index_null`
  - `test_sch_tdm_slot_null`, `test_sch_util_sum_null`, `test_sch_util_sum_null_result`
  - `test_sch_utilization_sum_q16_null`

- `SCH_003` -- Overflow/error detection
  - `test_sch_age_below_zero`, `test_sch_age_of_information_backoff_exp2_et_al_overflow`
  - `test_sch_backoff_invalid`, `test_sch_backoff_neg_base`, `test_sch_backoff_zero_exp`
  - `test_sch_hyperperiod_lcm_overflow`, `test_sch_jitter_bounds_overflow`
  - `test_sch_jitter_from_period_zero`, `test_sch_period_miss_neg_elapsed`
  - `test_sch_phase_error_mod_basic`, `test_sch_release_time_next_overflow`
  - `test_sch_release_time_overflow`, `test_sch_slot_index_invalid`
  - `test_sch_slot_index_zero_count`, `test_sch_slot_index_zero_period`
  - `test_schedule_budget_overflow_cap`, `test_schedule_hyperperiod_zero`

- `SCH_004` -- Boundary value correctness
  - `test_sch_earliest_deadline_edge_tie_returns_first_exact`, `test_sch_edge_paths`
  - `test_sch_overrun_step_edge_equal_threshold_trips_exact`, `test_sch_overrun_step_saturate`
  - `test_sch_slot_index_edge_full_cycle_wrap_exact`, `test_schedule_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_schedule

- `SCH_005` -- `si32_sch_slot_index_f` SHALL return the correct slot index for valid epoch, period, and count inputs; SHALL return `SI32_ERROR_INVALID_ARGUMENT` or `SI32_ERROR_DOMAIN` for invalid inputs.
  - `test_sch_age_below_zero`, `test_sch_age_of_info_null`, `test_sch_backoff_exp2_doubling`
  - `test_sch_earliest_deadline_null`, `test_sch_earliest_deadline_null_result_bv2`
  - `test_sch_edge_paths`, `test_sch_jitter_bounds_overflow`, `test_sch_release_time_next_overflow`
  - `test_sch_release_time_next_underflow`, `test_sch_release_time_normal`
  - `test_sch_slot_index_null`, `test_sch_slot_index_zero_period`

- `SCH_006` -- `si32_sch_budget_consume_f` SHALL decrement the budget by the exact cost and return `SI32_ERROR_DOMAIN` when cost exceeds remaining budget.
  - `test_sch_backoff_large_exp`, `test_sch_budget_consume_basic`, `test_sch_budget_consume_null`
  - `test_sch_jitter_from_period_positive`, `test_sch_jitter_from_period_zero`
  - `test_sch_overrun_step_multi`, `test_sch_release_time_normal`, `test_sch_release_time_overflow`
  - `test_sch_slot_index_valid`

- `SCH_007` -- `si32_sch_budget_replenish_f` SHALL increase the budget by refill clamped to capacity; SHALL return `SI32_ERROR_DOMAIN` for non-positive capacity.
  - `test_sch_budget_consume_basic`, `test_sch_budget_consume_overdraw`
  - `test_sch_budget_consume_overdraw_bv2`, `test_sch_budget_replenish_basic`
  - `test_sch_budget_replenish_normal`, `test_sch_budget_replenish_null`
  - `test_sch_jitter_bounds_overflow`, `test_sch_slot_index_invalid`, `test_sch_slot_index_valid`
  - `test_schedule_backoff_cap`, `test_schedule_hyperperiod_zero`

- `SCH_008` -- `si32_sch_age_of_information_f` SHALL return `0` when `now < sample_time`; otherwise it SHALL return `now - sample_time` as the non-negative age; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output.
  - `test_sch_age_of_info_basic`, `test_sch_age_of_info_null`, `test_sch_overrun_step_multi`
  - `test_sch_timestamp_fresh_no`, `test_sch_timestamp_fresh_yes`

- `SCH_009` -- `si32_sch_timestamp_fresh_f` SHALL return `SI32_TRUE` when `(now - sample_time) <= max_age`, `SI32_FALSE` otherwise.
  - `test_sch_budget_replenish_basic`, `test_sch_budget_replenish_capped`
  - `test_sch_timestamp_fresh_yes`

- `SCH_010` -- `si32_sch_hyperperiod_lcm_f` SHALL return the exact LCM of all periods; SHALL return `SI32_ERROR_OVERFLOW` when the LCM exceeds `INT32_MAX`; SHALL return `SI32_ERROR_DOMAIN` for any zero period.
  - `test_sch_budget_consume_overdraw_bv2`, `test_sch_budget_replenish_partial`
  - `test_sch_hyperperiod_lcm_null`, `test_sch_overrun_step_multi`, `test_sch_overrun_step_null`
  - `test_sch_release_time_next_basic`, `test_sch_release_time_next_null`
  - `test_schedule_backoff_cap`, `test_schedule_budget_overflow_cap`
  - `test_schedule_hyperperiod_zero`

- `SCH_011` -- `si32_sch_period_miss_count_f` SHALL return the number of missed periods; SHALL return `SI32_ERROR_DOMAIN` for zero or negative period.
  - `test_sch_budget_replenish_partial`, `test_sch_hyperperiod_lcm_basic`
  - `test_sch_hyperperiod_lcm_null`, `test_sch_hyperperiod_lcm_overflow`
  - `test_sch_overrun_step_multi`, `test_sch_overrun_step_null`, `test_sch_period_miss_count_null`

- `SCH_012` -- `si32_sch_backoff_exp2_f` SHALL return a delay clamped to `cap_delay` for any exponent; SHALL return `SI32_ERROR_DOMAIN` for invalid bound relationships.
  - `test_sch_backoff_cap_below_base`, `test_sch_backoff_exp2_null`, `test_sch_backoff_invalid`
  - `test_sch_backoff_neg_base`, `test_sch_backoff_zero_exp`, `test_sch_budget_replenish_cap`
  - `test_sch_budget_replenish_normal`, `test_sch_hyperperiod_lcm_overflow`
  - `test_sch_overrun_step_multi`, `test_sch_overrun_step_null`, `test_sch_period_miss_count_basic`
  - `test_sch_period_miss_count_null`, `test_sch_period_miss_neg_elapsed`
  - `test_sch_slot_index_zero_count`, `test_sch_slot_index_zero_period`
  - `test_schedule_budget_overflow_cap`, `test_schedule_hyperperiod_zero`

- `SCH_013` -- `si32_sch_phase_error_mod_f` SHALL return the signed phase error in `(-period/2, period/2]`; SHALL return `SI32_ERROR_DOMAIN` for zero or negative period.
  - `test_sch_backoff_exp2_basic`, `test_sch_backoff_exp2_null`, `test_sch_phase_error_mod_null`

- `SCH_014` -- `si32_sch_schedule_slack_f` SHALL return `deadline - (now + wcet)`; the result is defined for negative slack (deadline already missed); SHALL return `SI32_ERROR_NULL_POINTER` for NULL output.
  - `test_sch_phase_error_mod_basic`, `test_sch_phase_error_mod_null`
  - `test_sch_schedule_slack_null`

- `SCH_015` -- `si32_sch_tdm_slot_f` SHALL return the correct slot index for the current frame time; SHALL return `SI32_ERROR_DOMAIN` for non-positive `num_slots` or `slot_duration`.
  - `test_sch_schedule_slack_basic`, `test_sch_schedule_slack_null`, `test_sch_tdm_slot_null`

- `SCH_016` -- `si32_sch_utilization_sum_q16_f` SHALL return the sum of `wcet_i / period_i` in Q16 format; SHALL return `SI32_ERROR_OVERFLOW` when the total utilization exceeds 100% (65536 Q16) or when the running sum underflows INT32_MIN.
  - `test_sch_backoff_cap`, `test_sch_backoff_invalid`, `test_sch_tdm_slot_basic`
  - `test_sch_tdm_slot_null`, `test_sch_util_sum_null`, `test_sch_utilization_sum_q16_null`

- `SCH_017` -- `si32_sch_overrun_step_f` SHALL set `*tripped = SI32_TRUE` when accumulated overrun reaches threshold; SHALL return `SI32_ERROR_DOMAIN` for non-positive threshold.
  - `test_sch_overrun_step_basic`, `test_sch_overrun_step_null`
  - `test_sch_release_time_next_underflow`, `test_sch_slot_index_edge_full_cycle_wrap_exact`
  - `test_sch_util_sum_null`, `test_sch_util_sum_null_result`, `test_sch_utilization_sum_q16_basic`
  - `test_sch_utilization_sum_q16_null`

- `SCH_018` -- `si32_sch_earliest_deadline_f` SHALL return the index of the task with the smallest deadline; SHALL return `SI32_ERROR_OUT_OF_RANGE` for empty task set.
  - `test_sch_earliest_deadline_null`, `test_sch_earliest_deadline_null_result`
  - `test_sch_overrun_step_edge_equal_threshold_trips_exact`, `test_sch_overrun_step_saturate`
  - `test_sch_slot_index_basic`, `test_sch_slot_index_edge_full_cycle_wrap_exact`
  - `test_sch_slot_index_null`, `test_sch_util_sum_null_result`

### si32_secd

**Test file:** `test_si32_secd.c` -- **57 tests**

#### Requirement Coverage -- si32_secd

- `SEC_001` -- Correct computation for valid inputs
  - `test_sec_correct_32_basic`, `test_sec_correct_32_syndrome`
  - `test_sec_correct_negative_syndrome`, `test_sec_correct_out_of_range_syndrome`
  - `test_sec_correct_single`, `test_sec_correct_single_bit`, `test_sec_correct_valid_syndrome`
  - `test_sec_count_errors_double`, `test_sec_count_errors_none`, `test_sec_count_errors_single`
  - `test_sec_ecc_only_not`, `test_sec_encode_16_basic`, `test_sec_encode_32_basic`
  - `test_sec_flip_bit_basic`, `test_sec_flip_bit_oor_high`, `test_sec_flip_bit_out_of_range`
  - `test_sec_parity_word_one`, `test_sec_syndrome_32_clean`, `test_sec_syndrome_32_corrupted`
  - `test_secd_correct_32_count_errors_mixed`, `test_secd_correct_syndrome_in_range`
  - `test_secd_count_errors_syndrome_parity_true`, `test_secd_ecc_only_no_syndrome`
  - `test_secd_is_double_no_syndrome`, `test_secd_is_double_syndrome_parity_true`
  - `test_secd_is_single_no_syndrome`, `test_secd_is_single_parity_false`

- `SEC_002` -- NULL pointer rejection
  - `test_sec_correct_32_null`, `test_sec_correct_null_corrected`, `test_sec_count_errors_null`
  - `test_sec_encode_16_null`, `test_sec_encode_32_null`, `test_sec_flip_bit_null`
  - `test_sec_syndrome_32_null`

- `SEC_003` -- Overflow/error detection
  - `test_sec_correct_double_error`, `test_sec_correct_no_error`, `test_sec_ecc_only_error`
  - `test_sec_ecc_only_error_basic`, `test_sec_ecc_only_error_false`
  - `test_sec_ecc_only_error_false_parity`, `test_sec_ecc_only_error_negative_syndrome`
  - `test_sec_ecc_only_error_true`, `test_sec_flip_bit_oor_neg`, `test_sec_is_double_error`
  - `test_sec_is_double_error_no`, `test_sec_is_double_error_no_syndrome`
  - `test_sec_is_double_error_true`, `test_sec_is_double_error_yes`
  - `test_sec_is_single_error_false_zero_syn`, `test_sec_is_single_error_no`
  - `test_sec_is_single_error_true`, `test_sec_is_single_error_yes`, `test_sec_parity_word_zero`

- `SEC_004` -- Boundary value correctness
  - `test_sec_correct_32_edge_top_bit_flip_exact`, `test_sec_edge_paths`
  - `test_sec_flip_bit_edge_top_bit_exact`, `test_secd_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_secd

- `SEC_005` -- `si32_sec_is_double_error_f` SHALL return `SI32_TRUE` when syndrome is non-zero and overall parity is even (indicating a double-bit error).
  - `test_sec_correct_negative_syndrome`, `test_sec_correct_no_error`
  - `test_sec_correct_out_of_range_syndrome`, `test_sec_correct_single`
  - `test_sec_count_errors_single`, `test_sec_ecc_only_error_false_parity`
  - `test_sec_ecc_only_error_negative_syndrome`, `test_sec_flip_bit_out_of_range`
  - `test_sec_is_double_error_yes`, `test_sec_is_single_error_no`, `test_sec_is_single_error_yes`
  - `test_secd_is_double_no_syndrome`

- `SEC_006` -- `si32_sec_is_single_error_f` SHALL return `SI32_TRUE` when syndrome is non-zero and overall parity is odd (indicating a correctable single-bit error).
  - `test_sec_count_errors_single`, `test_sec_is_double_error_true`, `test_sec_is_single_error_no`
  - `test_sec_is_single_error_true`, `test_sec_parity_word_one`, `test_sec_parity_word_zero`
  - `test_secd_is_double_no_syndrome`, `test_secd_is_double_syndrome_parity_true`
  - `test_secd_is_single_no_syndrome`

- `SEC_007` -- `si32_sec_ecc_only_error_f` SHALL return `SI32_TRUE` when the syndrome identifies an ECC-check-bit position, indicating no data-bit corruption.
  - `test_sec_correct_double_error`, `test_sec_correct_negative_syndrome`, `test_sec_correct_single`
  - `test_sec_correct_single_bit`, `test_sec_count_errors_none`, `test_sec_count_errors_null`
  - `test_sec_ecc_only_error`, `test_sec_ecc_only_error_false`
  - `test_sec_ecc_only_error_false_parity`, `test_sec_is_double_error`
  - `test_sec_is_double_error_no_syndrome`, `test_secd_is_single_no_syndrome`
  - `test_secd_is_single_parity_false`

- `SEC_008` -- `si32_sec_count_errors_f` SHALL set `*result` to 0 (no error), 1 (single-bit), or 2 (double-bit) based on the syndrome and overall parity; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output.
  - `test_sec_correct_32_null`, `test_sec_correct_32_syndrome`, `test_sec_count_errors_null`
  - `test_sec_ecc_only_not`, `test_sec_flip_bit_basic`, `test_sec_flip_bit_null`
  - `test_sec_flip_bit_out_of_range`, `test_secd_correct_32_count_errors_mixed`
  - `test_secd_correct_syndrome_in_range`, `test_secd_count_errors_syndrome_parity_true`
  - `test_secd_ecc_only_no_syndrome`, `test_secd_is_single_parity_false`

- `SEC_009` -- `si32_sec_encode_16_f` SHALL compute the correct SECDED check bits for any 16-bit data word; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output.
  - `test_sec_count_errors_none`, `test_sec_ecc_only_error_basic`, `test_sec_encode_16_null`

- `SEC_010` -- `si32_sec_flip_bit_f` SHALL invert bit `bit_pos` in a 32-bit data word; SHALL return `SI32_ERROR_OUT_OF_RANGE` for `bit_pos` outside [0, 31]; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output.
  - `test_sec_correct_32_edge_top_bit_flip_exact`, `test_sec_correct_32_syndrome`
  - `test_sec_count_errors_double`, `test_sec_ecc_only_error`, `test_sec_ecc_only_not`
  - `test_sec_flip_bit_null`, `test_sec_flip_bit_oor_neg`, `test_sec_is_double_error_no`
  - `test_sec_is_double_error_yes`, `test_sec_is_single_error_false_zero_syn`
  - `test_sec_is_single_error_true`

### si32_serialization

**Test file:** `test_si32_serialization.c` -- **81 tests**

#### Requirement Coverage -- si32_serialization

- `SER_001` -- Correct computation for valid inputs
  - `test_ser_additive_checksum_basic`, `test_ser_bitstream_align_up_already`
  - `test_ser_bitstream_align_up_basic`, `test_ser_bitstream_align_up_bitstream_get_et_al_mixed`
  - `test_ser_bitstream_align_up_unity_alignment_exact`, `test_ser_bitstream_get_basic`
  - `test_ser_bitstream_get_bitstream_put_le32_decode_le32_encode_mixed`
  - `test_ser_bitstream_put_basic`, `test_ser_branch_coverage`, `test_ser_checksum_window_update`
  - `test_ser_checksum_window_update_basic`, `test_ser_coverage`, `test_ser_le16_decode_basic`
  - `test_ser_le16_encode_basic`, `test_ser_le32_decode_basic`, `test_ser_le32_encode_basic`
  - `test_ser_packed_u32_get_be`, `test_ser_packed_u32_get_be_bad_offsets`
  - `test_ser_packed_u32_get_be_basic`, `test_ser_packed_u32_put_be_bad_offsets`
  - `test_ser_packed_u32_put_be_basic`, `test_ser_packedield_get_basic`
  - `test_ser_packedield_put_basic`, `test_ser_tlv_next_basic`
  - `test_ser_tlv_next_negative_buffer_size`, `test_ser_tlv_next_offset_past_end`
  - `test_ser_tlv_next_tlv_skip_varint_decode_bounded_varint_decode_si32_mixed`
  - `test_ser_tlv_next_truncated_header`, `test_ser_tlv_skip_basic`
  - `test_ser_tlv_skip_varint_decode_bounded_et_al_mixed`, `test_ser_tlv_truncated`
  - `test_ser_varint_decode_bounded_basic`, `test_ser_varint_decode_bounded_exceed`
  - `test_ser_varint_decode_test_basic`, `test_ser_varint_encode_buffer_too_small`
  - `test_ser_varint_encode_decode_roundtrip`, `test_ser_varint_encode_test_basic`
  - `test_ser_varint_size_medium`, `test_ser_varint_size_small`, `test_ser_zigzag_encode_negative`
  - `test_ser_zigzag_encode_positive`, `test_ser_zigzag_roundtrip`
  - `test_ser_zigzag_roundtrip_positive`

- `SER_002` -- NULL pointer rejection
  - `test_ser_additive_checksum_null`, `test_ser_additive_checksum_null_buf`
  - `test_ser_additive_checksum_null_result`, `test_ser_bitstream_align_up_null`
  - `test_ser_bitstream_get_null`, `test_ser_bitstream_put_null`
  - `test_ser_checksum_window_update_null`, `test_ser_le16_decode_null`
  - `test_ser_le16_decode_null_buf`, `test_ser_le16_decode_null_result`, `test_ser_le16_encode_null`
  - `test_ser_le32_decode_null`, `test_ser_le32_encode_null`, `test_ser_null_errors`
  - `test_ser_packed_u32_get_be_null`, `test_ser_packed_u32_get_be_null_data`
  - `test_ser_packed_u32_get_be_null_result`, `test_ser_packed_u32_put_be_null`
  - `test_ser_packedield_get_null`, `test_ser_packedield_put_null`, `test_ser_tlv_next_null`
  - `test_ser_tlv_next_null_length`, `test_ser_tlv_next_null_next_off`
  - `test_ser_tlv_next_null_type`, `test_ser_tlv_next_null_value_offset`, `test_ser_tlv_skip_null`
  - `test_ser_varint_decode_bounded_null`, `test_ser_varint_decode_test_null`
  - `test_ser_varint_encode_null`, `test_ser_varint_encode_null_written`
  - `test_ser_varint_encode_test_null`

- `SER_003` -- Overflow/error detection
  - `test_ser_bitstream_align_up_bitstream_put_packed_field_get_tlv_next_overflow`
  - `test_ser_bitstream_get_invalid_ranges`, `test_ser_bitstream_put_invalid_ranges`
  - `test_ser_tlv_next_neg_offset`, `test_ser_varint_size_zero`, `test_ser_zigzag_encode_zero`

- `SER_004` -- Boundary value correctness
  - `test_serialization_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_serialization

- `SER_005` -- `si32_ser_varint_encode_si32_f` SHALL encode a signed integer using ZigZag + LEB128; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output; SHALL return `SI32_ERROR_OUT_OF_RANGE` for insufficient buffer space.
  - `test_ser_bitstream_align_up_already`, `test_ser_bitstream_align_up_basic`
  - `test_ser_varint_encode_test_null`

- `SER_006` -- `si32_ser_varint_decode_u32_f` SHALL decode a LEB128 unsigned varint from a byte buffer; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for values exceeding 32 bits; SHALL return `SI32_ERROR_TRUNCATED` for incomplete encoding.
  - `test_ser_varint_encode_null`, `test_ser_varint_size_medium`

- `SER_007` -- `si32_ser_varint_decode_si32_f` SHALL decode a ZigZag+LEB128 signed varint; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for values exceeding 32 bits; SHALL return `SI32_ERROR_TRUNCATED` for incomplete encoding.
  - `test_ser_varint_decode_test_null`, `test_ser_varint_encode_test_basic`
  - `test_ser_varint_encode_test_null`

- `SER_008` -- `si32_ser_bitstream_get_f` SHALL extract a bit field of width `width` from a bit stream at `bit_offset`; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds access.
  - `test_ser_additive_checksum_basic`, `test_ser_bitstream_get_basic`
  - `test_ser_bitstream_get_null`, `test_ser_varint_decode_test_basic`
  - `test_ser_varint_decode_test_null`

- `SER_009` -- `si32_ser_bitstream_put_f` SHALL insert a bit field of width `width` into a bit stream at `bit_offset`; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds access.
  - `test_ser_additive_checksum_basic`, `test_ser_bitstream_get_basic`
  - `test_ser_bitstream_get_invalid_ranges`, `test_ser_bitstream_put_basic`
  - `test_ser_bitstream_put_null`

- `SER_010` -- `si32_ser_packed_u32_get_be_f` SHALL read a packed big-endian unsigned 32-bit value from a byte array; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_ser_additive_checksum_null_result`, `test_ser_bitstream_put_basic`
  - `test_ser_bitstream_put_invalid_ranges`, `test_ser_packed_u32_get_be_basic`
  - `test_ser_packed_u32_get_be_null`, `test_ser_packed_u32_get_be_null_data`
  - `test_ser_tlv_truncated`, `test_ser_varint_encode_null_written`

- `SER_011` -- `si32_ser_packed_u32_put_be_f` SHALL write a packed big-endian unsigned 32-bit value into a byte array; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_ser_packed_u32_get_be_bad_offsets`, `test_ser_packed_u32_get_be_basic`
  - `test_ser_packed_u32_put_be_basic`, `test_ser_packed_u32_put_be_null`

- `SER_012` -- `si32_ser_tlv_next_f` SHALL advance to the next TLV entry in a buffer; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for access past buffer; SHALL return `SI32_ERROR_TRUNCATED` for incomplete entry.
  - `test_ser_additive_checksum_basic`, `test_ser_additive_checksum_null_buf`
  - `test_ser_additive_checksum_null_result`, `test_ser_le16_decode_null_result`
  - `test_ser_packed_u32_get_be`, `test_ser_packed_u32_get_be_null_result`
  - `test_ser_packed_u32_put_be_bad_offsets`, `test_ser_packed_u32_put_be_basic`
  - `test_ser_tlv_next_negative_buffer_size`, `test_ser_tlv_next_null`
  - `test_ser_tlv_next_null_length`, `test_ser_tlv_next_null_next_off`
  - `test_ser_tlv_next_null_type`, `test_ser_tlv_next_null_value_offset`
  - `test_ser_tlv_next_offset_past_end`, `test_ser_tlv_truncated`
  - `test_ser_varint_encode_null_written`

- `SER_013` -- `si32_ser_tlv_skip_f` SHALL skip a TLV entry and advance the offset; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for access past buffer; SHALL return `SI32_ERROR_TRUNCATED` for incomplete entry.
  - `test_ser_tlv_next_basic`, `test_ser_tlv_next_negative_buffer_size`, `test_ser_tlv_skip_null`

- `SER_014` -- `si32_ser_bitstream_align_up_f` SHALL advance a bit stream offset to the next `align_bits`-aligned boundary; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero alignment.
  - `test_ser_bitstream_align_up_basic`, `test_ser_bitstream_align_up_null`
  - `test_ser_checksum_window_update`, `test_ser_varint_decode_bounded_exceed`
  - `test_ser_varint_encode_buffer_too_small`, `test_ser_varint_encode_decode_roundtrip`

- `SER_015` -- `si32_ser_packed_field_get_f` SHALL extract a packed field using a field descriptor; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid field bounds.
  - `test_ser_additive_checksum_basic`, `test_ser_additive_checksum_null_buf`
  - `test_ser_packedield_get_null`, `test_ser_tlv_skip_basic`, `test_ser_tlv_skip_null`

- `SER_016` -- `si32_ser_packed_field_put_f` SHALL insert a value into a packed field using a field descriptor; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid field bounds.
  - `test_ser_packedield_get_basic`, `test_ser_packedield_get_null`, `test_ser_packedield_put_null`

- `SER_017` -- `si32_ser_varint_decode_bounded_f` SHALL decode a varint and enforce a maximum decoded value; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` if decoded value exceeds `max_value`; SHALL return `SI32_ERROR_OVERFLOW` or `SI32_ERROR_TRUNCATED` for malformed input; on success, `*value` SHALL be `<= max_value`.
  - `test_ser_additive_checksum_basic`, `test_ser_additive_checksum_null_buf`
  - `test_ser_packedield_put_basic`, `test_ser_packedield_put_null`
  - `test_ser_tlv_next_offset_past_end`, `test_ser_tlv_next_truncated_header`
  - `test_ser_varint_decode_bounded_null`

- `SER_018` -- `si32_ser_checksum_window_update_f` SHALL update a running checksum over a sliding window of bytes; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_ser_checksum_window_update_null`, `test_ser_tlv_next_truncated_header`
  - `test_ser_varint_decode_bounded_basic`, `test_ser_varint_decode_bounded_exceed`
  - `test_ser_varint_decode_bounded_null`

- `SER_019` -- `si32_ser_le32_encode_f` SHALL encode a 32-bit integer into a 4-byte little-endian byte array; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_ser_checksum_window_update_basic`, `test_ser_checksum_window_update_null`
  - `test_ser_le32_encode_null`

- `SER_020` -- `si32_ser_le32_decode_f` SHALL decode a 4-byte little-endian byte array into a 32-bit integer; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_ser_le32_decode_null`, `test_ser_le32_encode_basic`, `test_ser_le32_encode_null`

- `SER_021` -- `si32_ser_le16_encode_f` SHALL encode a 16-bit integer into a 2-byte little-endian byte array; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_ser_le16_encode_null`, `test_ser_le32_decode_basic`, `test_ser_le32_decode_null`

- `SER_022` -- `si32_ser_le16_decode_f` SHALL decode a 2-byte little-endian byte array into a 16-bit integer; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_ser_le16_decode_null`, `test_ser_le16_decode_null_buf`, `test_ser_le16_encode_basic`
  - `test_ser_le16_encode_null`, `test_ser_tlv_next_neg_offset`, `test_ser_tlv_next_null_next_off`

- `SER_023` -- `si32_ser_additive_checksum_f` SHALL compute an additive checksum over an array of bytes in O(n); SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_ser_additive_checksum_null`, `test_ser_additive_checksum_null_buf`
  - `test_ser_le16_decode_basic`, `test_ser_le16_decode_null_buf`
  - `test_ser_le16_decode_null_result`, `test_ser_tlv_next_neg_offset`

### si32_signal

**Test file:** `test_si32_signal.c` -- **162 tests**

#### Requirement Coverage -- si32_signal

- `SIG_001` -- Correct computation for valid inputs
  - `test_sig_agc_step_q16_atan2_q16_biquad_step_q16_bit_rev_index_mixed`
  - `test_sig_agc_step_q16_basic`, `test_sig_atan2`, `test_sig_atan2_q16_basic`
  - `test_sig_atan2_q16_biquad_step_q16_cordic_rotate_step_dtmf_decode_mixed`
  - `test_sig_atan2_q16_cordic_rotate_step_et_al_mixed`, `test_sig_atan2_third_quad`
  - `test_sig_atan2_x_negative`, `test_sig_atan_rms_dtmf`, `test_sig_biquad_step`
  - `test_sig_bit_rev_index`, `test_sig_bit_rev_index_bv2`, `test_sig_bit_rev_index_i_out_of_range`
  - `test_sig_cordic_out_of_range`, `test_sig_cordic_rotate_step_basic`
  - `test_sig_cordic_step_bad_i`, `test_sig_cordic_step_high_i`, `test_sig_cordic_z_negative`
  - `test_sig_corr_step_basic`, `test_sig_crestactor_sq_basic`, `test_sig_dc_block_step`
  - `test_sig_dc_estimator_step_q16_basic`, `test_sig_dtmf_decode_basic`, `test_sig_ema_step`
  - `test_sig_energy_accumulate_basic`, `test_sig_energy_accumulate_fir_tap_q16_goertzel_step_mixed`
  - `test_sig_envelope_decay`, `test_sig_envelope_step_q16_basic`, `test_sig_fft_wht`
  - `test_sig_fir_tap`, `test_sig_goertzel`, `test_sig_goertzel_mag_sq`
  - `test_sig_goertzel_mag_sq_q16_basic`, `test_sig_goertzel_step`, `test_sig_iq_magnitude_sq_basic`
  - `test_sig_iq_phase_q16_basic`, `test_sig_median3_b_is_median`, `test_sig_median3_c_is_median`
  - `test_sig_median5`, `test_sig_median5_ascending`, `test_sig_median5_b_biggest`
  - `test_sig_median5_descending`, `test_sig_median5_equal`, `test_sig_median5_mixed`
  - `test_sig_median5_ordering`, `test_sig_median5_reversed`, `test_sig_median_filter3`
  - `test_sig_median_filter3_condition_matrix`, `test_sig_median_filter3_descending`
  - `test_sig_median_filter3_sorted`, `test_sig_moving_sum_step`, `test_sig_nco_step`
  - `test_sig_notch_step`, `test_sig_notch_step_q16_basic`, `test_sig_peak_hold`
  - `test_sig_pll_step_q16_basic`, `test_sig_quantize_dither_basic`
  - `test_sig_quantize_dither_bits0`, `test_sig_resample_linear_step_basic`
  - `test_sig_resonator_null2`, `test_sig_resonator_step_q16_basic`, `test_sig_rms_accumulate_basic`
  - `test_sig_rmsinalize_q16_basic`, `test_sig_schmitt_trigger`
  - `test_sig_schmitt_trigger_exact_high_threshold_transition`, `test_sig_sin_cos_lut8`
  - `test_sig_variance_welford_count1`, `test_sig_variance_welford_step_basic`
  - `test_sig_wht_butterfly_basic`, `test_sig_window_blackman_q16_basic`
  - `test_sig_window_hamming_q16_basic`, `test_sig_window_hann`, `test_sig_window_hann_bv2`
  - `test_sig_zc_count_step`, `test_sigft_butterfly_q16_basic`, `test_stats_coverage`

- `SIG_002` -- NULL pointer rejection
  - `test_sig_agc_null`, `test_sig_agc_step_q16_null`, `test_sig_atan2_q16_null`
  - `test_sig_biquad_null_w1`, `test_sig_biquad_null_y`, `test_sig_cordic_null`
  - `test_sig_cordic_null_xo`, `test_sig_cordic_null_zo`, `test_sig_cordic_rotate_null_yo`
  - `test_sig_cordic_rotate_null_zo`, `test_sig_cordic_rotate_step_null`, `test_sig_corr_step_null`
  - `test_sig_dc_estimator_step_q16_null`, `test_sig_dtmf_decode_null`
  - `test_sig_energy_accumulate_null`, `test_sig_envelope_null`, `test_sig_envelope_null_envelope`
  - `test_sig_envelope_null_result`, `test_sig_envelope_step_q16_null`
  - `test_sig_fft_butterfly_null`, `test_sig_fft_butterfly_null_oi`
  - `test_sig_fft_butterfly_null_pi`, `test_sig_goertzel_mag_sq_q16_null`, `test_sig_goertzel_null`
  - `test_sig_iq_magnitude_sq_null`, `test_sig_iq_phase_q16_null`, `test_sig_notch_null`
  - `test_sig_notch_step_null`, `test_sig_notch_step_null_result`, `test_sig_notch_step_null_s2`
  - `test_sig_notch_step_q16_null`, `test_sig_null_checks`, `test_sig_pll_null`
  - `test_sig_pll_null_freq`, `test_sig_pll_null_phase`, `test_sig_pll_step_q16_null`
  - `test_sig_quantize_dither_null`, `test_sig_quantize_dither_null_bv2`
  - `test_sig_quantize_dither_null_result`, `test_sig_resample_linear_step_null`
  - `test_sig_resonator_null`, `test_sig_resonator_null_ns0`, `test_sig_resonator_null_ns1`
  - `test_sig_resonator_step_q16_null`, `test_sig_rms_accumulate_null`
  - `test_sig_rmsinalize_q16_null`, `test_sig_variance_welford_null`
  - `test_sig_variance_welford_step_null`, `test_sig_welford_null`, `test_sig_welford_null_m2`
  - `test_sig_welford_null_mean`, `test_sig_wht_butterfly_null`, `test_sig_wht_butterfly_null_bv2`
  - `test_sig_window_blackman_q16_null`, `test_sig_window_hamming_q16_null`
  - `test_sigft_butterfly_q16_null`

- `SIG_003` -- Overflow/error detection
  - `test_sig_agc_step_q16_corr_step_step_q16_step_q16_overflow`, `test_sig_atan2_both_zero`
  - `test_sig_atan2_x_zero_y_neg`, `test_sig_atan2_x_zero_y_pos`, `test_sig_bit_rev_index_invalid`
  - `test_sig_cordic_neg_iter`, `test_sig_corr_overflow`, `test_sig_corr_step_neg_overflow`
  - `test_sig_dtmf_zero_col_energy`, `test_sig_dtmf_zero_energy`, `test_sig_error_paths`
  - `test_sig_goertzel_mag_sq_overflow`, `test_sig_moving_sum_negative_overflow`
  - `test_sig_moving_sum_overflow`, `test_sig_moving_sum_overflow_neg`, `test_sig_notch_neg_r`
  - `test_sig_quantize_dither_bits_zero`, `test_sig_rms_acc_overflow`
  - `test_sig_rms_accumulate_overflow`, `test_sig_rms_finalize_zero_count`
  - `test_sig_variance_welford_count_zero`, `test_sig_wht_butterfly_overflow`
  - `test_sig_window_blackman_domain`, `test_sig_window_blackman_n_zero`, `test_sig_zero_crossing`
  - `test_signal_atan2_zero`, `test_signal_overflow_neg`

- `SIG_004` -- Boundary value correctness
  - `test_sig_edge_paths`, `test_sig_slew_rate_limit`, `test_signal_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_signal

- `SIG_005` -- `si32_sig_peak_hold_step_f` SHALL update a peak detector holding the maximum value seen; result is deterministic.
  - `test_sig_schmitt_trigger`, `test_sig_zc_count_step`

- `SIG_006` -- `si32_sig_zero_crossing_f` SHALL detect a sign change between successive samples; result is deterministic.
  - `test_sig_ema_step`, `test_sig_moving_sum_step`

- `SIG_007` -- `si32_sig_zc_count_step_f` SHALL increment a zero-crossing counter when a crossing is detected; result is deterministic.
  - `test_sig_moving_sum_step`, `test_sig_zero_crossing`

- `SIG_008` -- `si32_sig_schmitt_trigger_f` SHALL apply Schmitt trigger hysteresis and return the new output state; result is deterministic.
  - `test_sig_quantize_dither_null_result`, `test_sig_rms_acc_overflow`, `test_sig_zc_count_step`
  - `test_sig_zero_crossing`

- `SIG_009` -- `si32_sig_cordic_rotate_step_f` SHALL perform one CORDIC rotation step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for iteration index > 15.
  - `test_sig_atan2_both_zero`, `test_sig_cordic_null`, `test_sig_cordic_null_zo`
  - `test_sig_cordic_rotate_null_zo`, `test_sig_cordic_rotate_step_null`
  - `test_sig_cordic_step_bad_i`, `test_sig_cordic_z_negative`, `test_sig_dc_block_step`
  - `test_sig_envelope_null`, `test_sig_envelope_step_q16_basic`, `test_sig_median5_b_biggest`
  - `test_sig_median5_equal`, `test_sig_moving_sum_overflow_neg`, `test_sig_notch_step_null_s2`
  - `test_sig_pll_null_phase`, `test_sig_quantize_dither_bits0`, `test_sig_quantize_dither_null_bv2`
  - `test_sig_resonator_null_ns0`, `test_sig_variance_welford_count1`, `test_sig_window_hann`
  - `test_stats_coverage`

- `SIG_010` -- `si32_sig_goertzel_step_f` SHALL advance one Goertzel filter step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_atan_rms_dtmf`, `test_sig_biquad_step`, `test_sig_bit_rev_index`
  - `test_sig_energy_accumulate_fir_tap_q16_goertzel_step_mixed`, `test_sig_null_checks`
  - `test_signal_atan2_zero`, `test_stats_coverage`

- `SIG_011` -- `si32_sig_goertzel_mag_sq_q16_f` SHALL compute the squared magnitude of a Goertzel result in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_atan2_third_quad`, `test_sig_cordic_neg_iter`, `test_sig_cordic_null_xo`
  - `test_sig_cordic_rotate_step_basic`, `test_sig_cordic_rotate_step_null`
  - `test_sig_envelope_null`, `test_sig_fft_wht`, `test_sig_goertzel_mag_sq_q16_null`
  - `test_sig_null_checks`, `test_sig_rms_accumulate_overflow`, `test_sig_wht_butterfly_overflow`
  - `test_stats_coverage`

- `SIG_012` -- `si32_sig_fft_butterfly_q16_f` SHALL compute one FFT butterfly operation in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_cordic_rotate_null_yo`, `test_sig_cordic_rotate_null_zo`, `test_sig_envelope_decay`
  - `test_sig_fft_butterfly_null_pi`, `test_sig_goertzel`, `test_sig_goertzel_mag_sq_q16_basic`
  - `test_sig_goertzel_mag_sq_q16_null`, `test_sig_null_checks`
  - `test_sig_quantize_dither_bits_zero`, `test_sigft_butterfly_q16_null`

- `SIG_013` -- `si32_sig_bit_rev_index_f` SHALL compute the bit-reversed index for a given log2 size; SHALL return `SI32_ERROR_OUT_OF_RANGE` when `i < 0` or `i >= (1 << log2n)`, or when `log2n` is outside [1, 30].
  - `test_sig_fft_wht`, `test_sig_goertzel`, `test_sig_goertzel_mag_sq_overflow`
  - `test_sig_nco_step`, `test_sig_null_checks`, `test_sig_resonator_null`
  - `test_sig_rms_accumulate_overflow`, `test_sig_sin_cos_lut8`, `test_sig_window_hann_bv2`

- `SIG_014` -- `si32_sig_wht_butterfly_f` SHALL compute one Walsh-Hadamard transform butterfly; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_cordic_out_of_range`, `test_sig_dtmf_zero_energy`, `test_sig_goertzel`
  - `test_sig_moving_sum_negative_overflow`, `test_sig_moving_sum_overflow`, `test_sig_null_checks`
  - `test_sig_wht_butterfly_null`, `test_sigft_butterfly_q16_basic`, `test_sigft_butterfly_q16_null`

- `SIG_015` -- `si32_sig_nco_step_f` SHALL advance a numerically controlled oscillator phase accumulator; result is deterministic.
  - `test_sig_median5`, `test_sig_slew_rate_limit`

- `SIG_016` -- `si32_sig_sin_lut8_f` SHALL return a Q16 sine approximation using an 8-bit lookup table; result is deterministic.
  - `test_sig_nco_step`, `test_sig_slew_rate_limit`

- `SIG_017` -- `si32_sig_cos_lut8_f` SHALL return a Q16 cosine approximation using an 8-bit lookup table; result is deterministic.
  - `test_sig_nco_step`, `test_sig_slew_rate_limit`

- `SIG_018` -- `si32_sig_atan2_q16_f` SHALL compute the Q16 arctangent of y/x; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_atan2_q16_null`, `test_sig_atan2_third_quad`, `test_sig_atan2_x_negative`
  - `test_sig_atan2_x_zero_y_pos`, `test_sig_bit_rev_index_bv2`, `test_sig_bit_rev_index_invalid`
  - `test_sig_cordic_neg_iter`, `test_sig_energy_accumulate_fir_tap_q16_goertzel_step_mixed`
  - `test_sig_fft_wht`, `test_sig_goertzel`, `test_sig_goertzel_mag_sq`
  - `test_sig_goertzel_mag_sq_overflow`, `test_sig_notch_step`, `test_sig_notch_step_null_s2`
  - `test_sig_wht_butterfly_basic`, `test_sig_wht_butterfly_null`, `test_sig_window_hann_bv2`
  - `test_signal_atan2_zero`, `test_signal_overflow_neg`

- `SIG_019` -- `si32_sig_rms_accumulate_f` SHALL accumulate a squared sample for RMS computation; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for accumulator saturation.
  - `test_sig_atan2_q16_basic`, `test_sig_atan2_q16_null`, `test_sig_atan2_x_zero_y_neg`
  - `test_sig_atan2_x_zero_y_pos`, `test_sig_goertzel`, `test_sig_moving_sum_negative_overflow`
  - `test_sig_rms_accumulate_null`, `test_sig_wht_butterfly_overflow`

- `SIG_020` -- `si32_sig_dtmf_decode_f` SHALL decode a DTMF tone pair from two Goertzel magnitudes; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_atan2`, `test_sig_bit_rev_index_bv2`, `test_sig_cordic_null`
  - `test_sig_cordic_out_of_range`, `test_sig_dtmf_decode_null`, `test_sig_goertzel`
  - `test_sig_rms_accumulate_basic`, `test_sig_rms_accumulate_null`

- `SIG_021` -- `si32_sig_median_filter3_f` SHALL return the median of three values; result is deterministic.
  - `test_sig_cordic_step_bad_i`, `test_sig_cordic_step_high_i`, `test_sig_envelope_decay`
  - `test_sig_fft_butterfly_null`, `test_sig_fft_butterfly_null_oi`
  - `test_sig_fft_butterfly_null_pi`, `test_sig_fir_tap`, `test_sig_median_filter3_descending`
  - `test_sig_median_filter3_sorted`, `test_sig_peak_hold`

- `SIG_022` -- `si32_sig_dc_block_step_q16_f` SHALL advance one DC-blocking filter step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_biquad_step`, `test_sig_goertzel_step`

- `SIG_023` -- `si32_sig_agc_step_q16_f` SHALL advance one AGC gain step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_agc_step_q16_null`, `test_sig_cordic_null_xo`, `test_sig_dtmf_decode_basic`
  - `test_sig_dtmf_decode_null`, `test_sig_goertzel_null`

- `SIG_024` -- `si32_sig_slew_rate_limit_f` SHALL apply slew-rate limiting to a signal sample; result is deterministic.
  - `test_sig_median5`, `test_sig_median_filter3`

- `SIG_025` -- `si32_sig_resonator_step_q16_f` SHALL advance one resonator filter step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_agc_step_q16_basic`, `test_sig_agc_step_q16_null`, `test_sig_cordic_step_high_i`
  - `test_sig_dtmf_zero_energy`, `test_sig_median3_c_is_median`, `test_sig_resonator_null_ns1`
  - `test_sig_resonator_step_q16_null`, `test_sig_welford_null_m2`, `test_sig_welford_null_mean`
  - `test_sig_wht_butterfly_null_bv2`

- `SIG_026` -- `si32_sig_window_hann_q16_f` SHALL compute a Hann window coefficient array in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero window length.
  - `test_sig_dc_block_step`, `test_sig_goertzel_step`, `test_sig_resonator_null`
  - `test_sig_wht_butterfly_null_bv2`

- `SIG_027` -- `si32_sig_window_hamming_q16_f` SHALL compute a Hamming window coefficient array in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero window length.
  - `test_sig_resonator_step_q16_basic`, `test_sig_resonator_step_q16_null`
  - `test_sig_window_hamming_q16_null`

- `SIG_028` -- `si32_sig_crest_factor_sq_f` SHALL compute the squared crest factor from peak and RMS-squared values; returns -1 for zero or negative RMS.
  - `test_sig_window_hamming_q16_basic`, `test_sig_window_hamming_q16_null`

- `SIG_029` -- `si32_sig_energy_accumulate_f` SHALL accumulate signal energy (squared sample); SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for accumulator saturation.
  - `test_sig_crestactor_sq_basic`, `test_sig_energy_accumulate_null`
  - `test_sig_window_hamming_q16_basic`

- `SIG_030` -- `si32_sig_corr_step_f` SHALL accumulate one cross-correlation product step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for accumulator saturation.
  - `test_sig_atan2`, `test_sig_corr_step_null`, `test_sig_dtmf_zero_col_energy`
  - `test_sig_edge_paths`, `test_sig_energy_accumulate_basic`, `test_sig_energy_accumulate_null`
  - `test_signal_overflow_neg`

- `SIG_031` -- `si32_sig_resample_linear_step_f` SHALL advance one linear resampling step using fractional interpolation; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_corr_step_basic`, `test_sig_corr_step_null`, `test_sig_resample_linear_step_null`
  - `test_signal_atan2_zero`, `test_signal_overflow_neg`

- `SIG_032` -- `si32_sig_pll_step_q16_f` SHALL advance one phase-locked loop step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_agc_null`, `test_sig_fft_butterfly_null`, `test_sig_goertzel_null`
  - `test_sig_median3_b_is_median`, `test_sig_pll_step_q16_null`
  - `test_sig_resample_linear_step_basic`, `test_sig_resample_linear_step_null`
  - `test_sig_resonator_null_ns0`, `test_sig_resonator_null_ns1`

- `SIG_033` -- `si32_sig_iq_magnitude_sq_f` SHALL compute the squared magnitude of an I/Q sample pair; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OVERFLOW` for magnitude overflow.
  - `test_sig_iq_magnitude_sq_null`, `test_sig_pll_step_q16_basic`, `test_sig_pll_step_q16_null`

- `SIG_034` -- `si32_sig_iq_phase_q16_f` SHALL compute the Q16 phase angle of an I/Q sample pair; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_iq_magnitude_sq_basic`, `test_sig_iq_magnitude_sq_null`, `test_sig_iq_phase_q16_null`

- `SIG_035` -- `si32_sig_window_blackman_q16_f` SHALL compute a Blackman window coefficient array in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero window length.
  - `test_sig_agc_null`, `test_sig_corr_step_neg_overflow`, `test_sig_dtmf_zero_col_energy`
  - `test_sig_iq_phase_q16_basic`, `test_sig_iq_phase_q16_null`, `test_sig_pll_null_freq`
  - `test_sig_window_blackman_q16_null`

- `SIG_036` -- `si32_sig_dc_estimator_step_q16_f` SHALL advance one DC estimator step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_dc_estimator_step_q16_null`, `test_sig_window_blackman_q16_basic`
  - `test_sig_window_blackman_q16_null`

- `SIG_037` -- `si32_sig_rms_finalize_q16_f` SHALL finalize an RMS computation from accumulated squares and count in O(n); SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero count.
  - `test_sig_dc_estimator_step_q16_basic`, `test_sig_dc_estimator_step_q16_null`
  - `test_sig_envelope_null_envelope`, `test_sig_envelope_null_result`
  - `test_sig_envelope_step_q16_basic`, `test_sig_envelope_step_q16_null`
  - `test_sig_rmsinalize_q16_null`

- `SIG_038` -- `si32_sig_notch_step_q16_f` SHALL advance one IIR notch filter step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_atan2_x_negative`, `test_sig_cordic_null_zo`, `test_sig_goertzel_mag_sq`
  - `test_sig_median3_b_is_median`, `test_sig_median3_c_is_median`, `test_sig_median5_b_biggest`
  - `test_sig_median5_ordering`, `test_sig_median_filter3_condition_matrix`
  - `test_sig_median_filter3_descending`, `test_sig_notch_step_q16_null`, `test_sig_pll_null`
  - `test_sig_resonator_null2`, `test_sig_rms_finalize_zero_count`, `test_sig_rmsinalize_q16_basic`
  - `test_sig_rmsinalize_q16_null`

- `SIG_039` -- `si32_sig_median5_f` SHALL return the median of five values; result is deterministic.
  - `test_sig_envelope_null_result`, `test_sig_fir_tap`, `test_sig_median5_ascending`
  - `test_sig_median5_descending`, `test_sig_median5_equal`, `test_sig_median5_mixed`
  - `test_sig_median_filter3`, `test_sig_median_filter3_condition_matrix`, `test_sig_notch_neg_r`
  - `test_sig_notch_step_null_result`, `test_sig_pll_null`, `test_sig_rms_finalize_zero_count`

- `SIG_040` -- `si32_sig_variance_welford_step_f` SHALL advance one Welford online variance step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_DOMAIN` for zero count.
  - `test_sig_biquad_null_w1`, `test_sig_biquad_null_y`, `test_sig_corr_step_neg_overflow`
  - `test_sig_median5_ordering`, `test_sig_median5_reversed`, `test_sig_notch_neg_r`
  - `test_sig_notch_null`, `test_sig_notch_step_null`, `test_sig_notch_step_q16_basic`
  - `test_sig_notch_step_q16_null`, `test_sig_resonator_null2`
  - `test_sig_variance_welford_step_null`, `test_sig_welford_null_m2`
  - `test_sig_window_blackman_domain`

- `SIG_041` -- `si32_sig_quantize_dither_f` SHALL quantize with triangular dithering; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers; SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid bit width.
  - `test_sig_atan2_x_zero_y_neg`, `test_sig_median5_reversed`, `test_sig_notch_step_null`
  - `test_sig_quantize_dither_null`, `test_sig_rms_acc_overflow`, `test_sig_variance_welford_count1`
  - `test_sig_variance_welford_count_zero`, `test_sig_variance_welford_step_basic`
  - `test_sig_variance_welford_step_null`, `test_sig_welford_null`
  - `test_sig_window_blackman_domain`

- `SIG_042` -- `si32_sig_envelope_step_q16_f` SHALL advance one envelope follower step in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sig_envelope_null_envelope`, `test_sig_envelope_step_q16_null`, `test_sig_pll_null_freq`
  - `test_sig_quantize_dither_basic`, `test_sig_quantize_dither_bits_zero`
  - `test_sig_quantize_dither_null`, `test_sig_quantize_dither_null_bv2`
  - `test_sig_variance_welford_count_zero`, `test_sig_welford_null`
  - `test_sig_window_blackman_n_zero`

### si32_slew

**Test file:** `test_si32_slew.c` -- **43 tests**

#### Requirement Coverage -- si32_slew

- `SLW_001` -- Correct computation for valid inputs
  - `test_slw_branch_coverage`, `test_slw_delta_negative`, `test_slw_delta_positive`
  - `test_slw_ramp_finished_no`, `test_slw_ramp_finished_yes`, `test_slw_ramp_position_bad_steps`
  - `test_slw_ramp_position_basic`, `test_slw_rate_exceeded_no`, `test_slw_rate_exceeded_yes`
  - `test_slw_rate_monitor_multi`, `test_slw_rate_monitor_step_basic`
  - `test_slw_steps_to_target_basic`, `test_slw_symmetric_step_up`

- `SLW_002` -- NULL pointer rejection
  - `test_slw_clamp_rate_null`, `test_slw_delta_null`, `test_slw_limit_step_null`
  - `test_slw_limit_step_null_bv2`, `test_slw_limit_step_q16_null`, `test_slw_null_errors`
  - `test_slw_ramp_position_null`, `test_slw_rate_monitor_null`, `test_slw_steps_to_target_null`
  - `test_slw_symmetric_step_null`

- `SLW_003` -- Overflow/error detection
  - `test_slw_delta_overflow`, `test_slw_delta_overflow_negative_path`, `test_slw_limit_neg_fall`
  - `test_slw_limit_neg_rise`, `test_slw_ramp_step_neg`, `test_slw_ramp_steps_zero`
  - `test_slw_rate_limit_neg_rise`, `test_slw_steps_to_target_neg_rate`

- `SLW_004` -- Boundary value correctness
  - `test_slew_incremental_edge_wave`, `test_slw_clamp_rate_basic`
  - `test_slw_clamp_rate_delta_limit_step_limit_step_q16_mixed`, `test_slw_limit_fall`
  - `test_slw_limit_step_fall`, `test_slw_limit_step_large_gap`, `test_slw_limit_step_q16_basic`
  - `test_slw_limit_step_q16_negative_exact`, `test_slw_limit_step_q16_negative_fractional`
  - `test_slw_limit_step_q16_rise`, `test_slw_limit_step_small_gap`
  - `test_slw_ramp_position_at_end_boundary`

#### Function-Level Requirement Coverage -- si32_slew

- `SLW_005` -- `si32_slw_ramp_finished_f` SHALL return `SI32_TRUE` if \
  - `test_slw_ramp_finished_yes`, `test_slw_rate_exceeded_yes`

- `SLW_006` -- `si32_slw_limit_step_q16_f` SHALL advance one Q16 slew-rate-limited step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_slw_limit_step_null_bv2`, `test_slw_limit_step_q16_basic`
  - `test_slw_limit_step_q16_negative_fractional`, `test_slw_limit_step_q16_null`
  - `test_slw_ramp_steps_zero`, `test_slw_rate_monitor_multi`, `test_slw_steps_to_target_basic`
  - `test_slw_steps_to_target_null`

- `SLW_007` -- `si32_slw_clamp_rate_f` SHALL clamp the rate of change to a maximum absolute rate; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_slw_clamp_rate_null`, `test_slw_limit_step_q16_negative_exact`
  - `test_slw_limit_step_q16_negative_fractional`, `test_slw_rate_monitor_multi`
  - `test_slw_rate_monitor_null`

- `SLW_008` -- `si32_slw_delta_f` SHALL compute the bounded delta between current and target values; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_slw_delta_null`, `test_slw_delta_positive`, `test_slw_limit_fall`
  - `test_slw_limit_neg_fall`, `test_slw_limit_neg_rise`, `test_slw_ramp_finished_no`
  - `test_slw_ramp_finished_yes`, `test_slw_rate_monitor_multi`, `test_slw_rate_monitor_null`

- `SLW_009` -- `si32_slw_steps_to_target_f` SHALL compute the number of steps required to reach a target value at a given rate; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_slw_delta_negative`, `test_slw_delta_positive`, `test_slw_ramp_step_neg`
  - `test_slw_rate_limit_neg_rise`, `test_slw_rate_monitor_multi`, `test_slw_steps_to_target_null`

- `SLW_010` -- `si32_slw_ramp_position_f` SHALL compute the ramp output value at a given step along a defined ramp; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_slw_clamp_rate_basic`, `test_slw_clamp_rate_null`, `test_slw_delta_overflow`
  - `test_slw_delta_overflow_negative_path`, `test_slw_limit_neg_fall`, `test_slw_limit_neg_rise`
  - `test_slw_limit_step_null_bv2`, `test_slw_limit_step_q16_rise`
  - `test_slw_ramp_position_bad_steps`, `test_slw_ramp_position_null`
  - `test_slw_rate_limit_neg_rise`, `test_slw_rate_monitor_multi`

### si32_space

**Test file:** `test_si32_space.c` -- **30 tests**

#### Requirement Coverage -- si32_space

- `SPC_001` -- Correct computation for valid inputs
  - `test_spc_a653_budget_remaining_basic`, `test_spc_a653_window_bad_duration`
  - `test_spc_a653_window_bad_offset`, `test_spc_a653_window_fail`, `test_spc_a653_window_ok_true`
  - `test_spc_a653_window_ok_valid`, `test_spc_ccsds_apid_basic`, `test_spc_ccsds_length_ok_too_big`
  - `test_spc_ccsds_length_ok_valid`, `test_spc_ccsds_seq_ok_gap`
  - `test_spc_ccsds_seq_ok_sequential`, `test_spc_ccsds_version_basic`
  - `test_spc_spw_logical_addr_ok_valid`, `test_spc_spw_rmap_crc8_step_nonzero`
  - `test_spc_tm_seq_gap_no`, `test_spc_tm_seq_gap_yes`

- `SPC_002` -- NULL pointer rejection
  - `test_spc_a653_budget_remaining_null`, `test_spc_ccsds_apid_null`, `test_spc_ccsds_version_null`

- `SPC_003` -- Overflow/error detection
  - `test_space_a653_neg_frame`, `test_space_ccsds_length_neg`
  - `test_spc_a653_budget_remaining_edge_past_end_clamps_zero_exact`
  - `test_spc_a653_window_ok_overflow`, `test_spc_spw_addr_neg`
  - `test_spc_spw_logical_addr_ok_invalid`, `test_spc_spw_rmap_crc8_step_zero`

- `SPC_004` -- Boundary value correctness
  - `test_space_incremental_edge_wave`, `test_spc_ccsds_seq_ok_edge_wrap_exact`
  - `test_spc_spw_logical_addr_edge_upper_valid_exact`, `test_spc_tm_seq_gap_edge_wrap_exact`

#### Function-Level Requirement Coverage -- si32_space

- `SPC_005` -- `si32_spc_spw_logical_addr_ok_f` SHALL return `SI32_TRUE` for addresses in [0, 254]; `SI32_FALSE` for 255 (broadcast) and negative values.
  - `test_space_a653_neg_frame`, `test_space_ccsds_length_neg`, `test_spc_a653_window_fail`
  - `test_spc_ccsds_length_ok_too_big`, `test_spc_ccsds_length_ok_valid`
  - `test_spc_ccsds_seq_ok_edge_wrap_exact`, `test_spc_spw_logical_addr_ok_valid`

- `SPC_006` -- `si32_spc_spw_rmap_crc8_step_f` SHALL advance the RMAP CRC-8 accumulator by one byte using polynomial 0x07.
  - `test_spc_spw_logical_addr_ok_invalid`, `test_spc_spw_logical_addr_ok_valid`
  - `test_spc_spw_rmap_crc8_step_zero`

- `SPC_007` -- `si32_spc_a653_window_ok_f` SHALL return `SI32_TRUE` when the partition window fits within the minor frame and has positive duration; `SI32_FALSE` otherwise.
  - `test_space_a653_neg_frame`, `test_space_ccsds_length_neg`, `test_spc_a653_window_bad_duration`
  - `test_spc_a653_window_bad_offset`, `test_spc_a653_window_ok_true`
  - `test_spc_a653_window_ok_valid`, `test_spc_spw_addr_neg`, `test_spc_spw_rmap_crc8_step_nonzero`
  - `test_spc_spw_rmap_crc8_step_zero`, `test_spc_tm_seq_gap_yes`

- `SPC_008` -- `si32_spc_a653_budget_remaining_f` SHALL compute the remaining ticks clamped to zero; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_spc_a653_budget_remaining_null`, `test_spc_a653_window_ok_overflow`
  - `test_spc_a653_window_ok_valid`, `test_spc_ccsds_seq_ok_edge_wrap_exact`
  - `test_spc_spw_logical_addr_edge_upper_valid_exact`

- `SPC_009` -- `si32_spc_tm_seq_gap_f` SHALL return `SI32_TRUE` when the telemetry frame sequence modular delta is not 1; `SI32_FALSE` on correct increment.
  - `test_spc_a653_budget_remaining_basic`
  - `test_spc_a653_budget_remaining_edge_past_end_clamps_zero_exact`
  - `test_spc_a653_budget_remaining_null`, `test_spc_spw_logical_addr_edge_upper_valid_exact`
  - `test_spc_tm_seq_gap_no`

### si32_stack

**Test file:** `test_si32_stack.c` -- **28 tests**

#### Requirement Coverage -- si32_stack

- `STK_001` -- Correct computation for valid inputs
  - `test_stk_budget_exceeded`
  - `test_stk_budget_exceeded_canary_init_canary_ok_fill_remaining_mixed`, `test_stk_canary`
  - `test_stk_fill_remaining`, `test_stk_fill_remaining_frame_valid_et_al_mixed`
  - `test_stk_frame_valid`, `test_stk_guard_all_intact`, `test_stk_guard_broken`
  - `test_stk_guard_intact_count`, `test_stk_hwm_update`, `test_stk_region_contained`
  - `test_stk_region_contained_false`, `test_stk_regions_no_overlap`, `test_stk_regions_overlap`
  - `test_stk_regions_overlap_bv2`

- `STK_002` -- NULL pointer rejection
  - `test_stk_null_errors`

- `STK_003` -- Overflow/error detection
  - `test_stack_contained_neg_size`, `test_stack_frame_overflow`, `test_stack_overlap_neg_size`
  - `test_stk_contained_neg_size`, `test_stk_contains_max_overflow`, `test_stk_overlap_max_overflow`
  - `test_stk_overlap_neg_size`, `test_stk_overlap_overflow_guard`
  - `test_stk_region_contained_inner_overflow`, `test_stk_regions_overlap_base_b_overflow`

- `STK_004` -- Boundary value correctness
  - `test_stack_incremental_edge_wave`, `test_stk_region_contained_exact_end_boundary`

#### Function-Level Requirement Coverage -- si32_stack

- `STK_005` -- `si32_stk_hwm_update_f` SHALL update the high-water-mark if the current usage exceeds it; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer, `SI32_ERROR_DOMAIN` for negative usage.
  - `test_stk_guard_intact_count`, `test_stk_region_contained`, `test_stk_regions_overlap`

- `STK_006` -- `si32_stk_budget_exceeded_f` SHALL return `SI32_TRUE` when current usage exceeds the budget; `SI32_FALSE` otherwise.
  - `test_stk_frame_valid`, `test_stk_guard_intact_count`, `test_stk_hwm_update`
  - `test_stk_region_contained`

- `STK_007` -- `si32_stk_fill_remaining_f` SHALL count words still holding the fill pattern from the buffer start; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_stk_budget_exceeded`, `test_stk_guard_intact_count`, `test_stk_hwm_update`

- `STK_008` -- `si32_stk_frame_valid_f` SHALL return `SI32_TRUE` when frame_base >= 0, frame_size > 0, and their sum does not overflow; `SI32_FALSE` otherwise.
  - `test_stack_contained_neg_size`, `test_stack_overlap_neg_size`, `test_stk_budget_exceeded`
  - `test_stk_fill_remaining`, `test_stk_guard_intact_count`

- `STK_009` -- `si32_stk_guard_intact_count_f` SHALL count consecutive intact guard words from the buffer start; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_stk_contained_neg_size`, `test_stk_fill_remaining`, `test_stk_frame_valid`
  - `test_stk_guard_intact_count`, `test_stk_overlap_overflow_guard`
  - `test_stk_region_contained_inner_overflow`, `test_stk_regions_overlap_base_b_overflow`

### si32_stats

**Test file:** `test_si32_stats.c` -- **125 tests**

#### Requirement Coverage -- si32_stats

- `STA_001` -- Correct computation for valid inputs
  - `test_sta_branch_coverage`, `test_sta_correlation`, `test_sta_correlation_all_same`
  - `test_sta_correlation_const_y`, `test_sta_correlation_constant`
  - `test_sta_correlation_count_lt_2`, `test_sta_correlation_orthogonal`, `test_sta_correlation_q16`
  - `test_sta_correlation_q16_covariance_q16_et_al_mixed`
  - `test_sta_correlation_q16_covariance_q16_et_al_mixed_2`
  - `test_sta_correlation_q16_covariance_q16_et_al_mixed_3`
  - `test_sta_correlation_q16_ewma_step_q16_ewvar_step_q16_iqr_sorted_mixed`
  - `test_sta_correlation_q16_ewvar_step_q16_et_al_mixed`, `test_sta_covariance`
  - `test_sta_covariance_count_lt_2`, `test_sta_covariance_normal`, `test_sta_covariance_overflow2`
  - `test_sta_cusum_step`, `test_sta_cusum_step_normal`, `test_sta_ewma_step`
  - `test_sta_ewma_step_normal`, `test_sta_ewvar_step`, `test_sta_ewvar_underflow`
  - `test_sta_histogram_bucket`, `test_sta_histogram_bucket_paths`, `test_sta_histogram_cdf_step`
  - `test_sta_iqr_sorted`, `test_sta_iqr_sorted_count_lt_4`, `test_sta_iqr_sorted_four`
  - `test_sta_iqr_sorted_odd`, `test_sta_linear_regression`, `test_sta_linear_regression_normal`
  - `test_sta_linreg_basic`, `test_sta_mad_large_count`, `test_sta_mad_sorted`
  - `test_sta_mean_array`, `test_sta_median_sorted`, `test_sta_median_sorted_empty`
  - `test_sta_median_sorted_even`, `test_sta_median_sorted_singleton_exact`, `test_sta_minmax_array`
  - `test_sta_mode_from_histogram`, `test_sta_percentile_count1`, `test_sta_percentile_count_one`
  - `test_sta_percentile_rank_sorted`, `test_sta_percentile_single`, `test_sta_percentile_sorted`
  - `test_sta_percentile_sorted_bv2`, `test_sta_quartile_bad_index`, `test_sta_quartile_index_4`
  - `test_sta_quartile_index_high`, `test_sta_quartile_sorted`, `test_sta_stddev`
  - `test_sta_sum_array`, `test_sta_threshold_crossed`, `test_sta_threshold_falling`
  - `test_sta_threshold_no_cross`, `test_sta_threshold_rising`, `test_sta_trimmed_mean_sorted`
  - `test_sta_trimmed_mean_trim_too_large`, `test_sta_welford`, `test_sta_welford_stddev`
  - `test_sta_zscore`, `test_sta_zscore_errors`, `test_sta_zscore_normal`
  - `test_stats_correlation_q16_cusum_step_ewma_step_q16_ewvar_step_q16_mixed`

- `STA_002` -- NULL pointer rejection
  - `test_sta_correlation_null_result`, `test_sta_correlation_null_y`
  - `test_sta_correlation_result_null`, `test_sta_linear_regression_null_y`, `test_sta_linreg_null`
  - `test_sta_linreg_slope_null`, `test_sta_mad_sorted_null`, `test_sta_mean_null_result`
  - `test_sta_mode_from_histogram_null`, `test_sta_mode_null_result`, `test_sta_pearson_corr_null_x`
  - `test_sta_percentile_null_result`, `test_sta_percentile_null_values`
  - `test_sta_percentile_sorted_null`, `test_sta_quartile_null_result`
  - `test_sta_regression_null_intercept`, `test_sta_trimmed_mean_null`
  - `test_stats_mean_array_null_result`, `test_stats_minmax_null_max`, `test_stats_minmax_null_min`

- `STA_003` -- Overflow/error detection
  - `test_sta_covariance_overflow`
  - `test_sta_covariance_q16_histogram_bucket_iqr_sorted_mad_sorted_overflow`
  - `test_sta_error_paths`, `test_sta_error_paths_bv2`, `test_sta_ewma_alpha_invalid`
  - `test_sta_ewma_overflow`, `test_sta_ewvar_overflow`, `test_sta_ewvar_step_overflow`
  - `test_sta_histogram_bucket_width_zero`, `test_sta_linear_regression_overflow`
  - `test_sta_linear_regression_overflow_branches`, `test_sta_linreg_overflow`
  - `test_sta_mean_array_overflow`, `test_sta_mode_hist_zero_bins`, `test_sta_percentile_count_zero`
  - `test_sta_quartile_count_zero`, `test_sta_quartile_index_zero`
  - `test_sta_quartile_invalid_index`, `test_sta_regression_overflow`
  - `test_sta_regression_slope_overflow`, `test_sta_sum_array_negative_overflow`
  - `test_sta_sum_array_overflow`, `test_sta_sum_overflow`, `test_sta_welford_variance_count_zero`
  - `test_sta_zscore_overflow`, `test_sta_zscore_overflow_both_signs`, `test_sta_zscore_stddev_zero`

- `STA_004` -- Boundary value correctness
  - `test_sta_ewma_step_saturate`, `test_sta_ewvar_new_var_clamp_and_passthrough`
  - `test_sta_ewvar_saturate`, `test_sta_ewvar_saturation`, `test_sta_ewvar_step_saturation`
  - `test_sta_histogram_below_min`, `test_sta_mad_sorted_extreme`
  - `test_sta_percentile_sorted_q16_edge_100th_exact`, `test_sta_welford_count_max`
  - `test_sta_welford_saturate`, `test_sta_zscore_extreme`, `test_stats_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_stats

- `STA_005` -- `si32_sta_welford_update_q16_f` SHALL update mean and M2 in Q16; SHALL return `SI32_ERROR_OVERFLOW` on accumulator overflow, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sta_cusum_step_normal`, `test_sta_linreg_overflow`, `test_sta_mean_array`
  - `test_sta_minmax_array`, `test_sta_mode_from_histogram_null`, `test_sta_zscore_errors`
  - `test_sta_zscore_extreme`

- `STA_006` -- `si32_sta_welford_variance_q16_f` SHALL compute the sample variance (Bessel-corrected) in Q16; SHALL return `SI32_ERROR_DOMAIN` when count < 2, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sta_mean_array`, `test_sta_minmax_array`, `test_sta_zscore_errors`
  - `test_stats_minmax_null_max`, `test_stats_minmax_null_min`

- `STA_007` -- `si32_sta_stddev_q16_f` SHALL compute the integer-approximated standard deviation in Q16; SHALL return `SI32_ERROR_DOMAIN` when count < 2, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sta_minmax_array`, `test_sta_zscore_errors`

- `STA_008` -- `si32_sta_median_sorted_f` SHALL return the middle element for odd count and the average of the two middle elements for even count; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero count, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_ewvar_new_var_clamp_and_passthrough`, `test_sta_median_sorted_empty`
  - `test_sta_stddev`, `test_sta_welford_variance_count_zero`, `test_sta_zscore_errors`
  - `test_sta_zscore_overflow_both_signs`, `test_stats_minmax_null_max`

- `STA_009` -- `si32_sta_percentile_sorted_q16_f` SHALL return the linearly interpolated percentile value in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero count, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_correlation_all_same`, `test_sta_ewvar_new_var_clamp_and_passthrough`
  - `test_sta_ewvar_saturation`, `test_sta_ewvar_underflow`, `test_sta_iqr_sorted_odd`
  - `test_sta_linear_regression_normal`, `test_sta_linreg_basic`, `test_sta_median_sorted`
  - `test_sta_median_sorted_empty`, `test_sta_median_sorted_even`
  - `test_sta_median_sorted_singleton_exact`, `test_sta_mode_from_histogram_null`
  - `test_sta_mode_null_result`, `test_sta_regression_overflow`, `test_sta_stddev`
  - `test_sta_threshold_falling`, `test_sta_threshold_no_cross`, `test_sta_trimmed_mean_null`
  - `test_sta_welford_count_max`, `test_sta_zscore_errors`, `test_sta_zscore_overflow`

- `STA_010` -- `si32_sta_trimmed_mean_sorted_f` SHALL compute the mean excluding the outer trim_each_side elements; SHALL return `SI32_ERROR_OUT_OF_RANGE` or `SI32_ERROR_DIVIDE_BY_ZERO` on invalid trim, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_mean_null_result`, `test_sta_median_sorted`, `test_sta_median_sorted_even`
  - `test_sta_mode_null_result`, `test_sta_percentile_null_values`, `test_sta_percentile_sorted`
  - `test_sta_zscore_errors`

- `STA_011` -- `si32_sta_mad_sorted_f` SHALL compute the median absolute deviation for arrays up to 32 elements; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero or oversized count, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_covariance_overflow`, `test_sta_mean_array_overflow`, `test_sta_percentile_single`
  - `test_sta_percentile_sorted`, `test_sta_percentile_sorted_null`, `test_sta_threshold_no_cross`
  - `test_sta_trimmed_mean_sorted`, `test_sta_welford_count_max`, `test_sta_zscore_errors`

- `STA_012` -- `si32_sta_histogram_cdf_step_f` SHALL compute the normalised cumulative value in Q16; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero bin_count, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sta_mad_sorted`, `test_sta_trimmed_mean_sorted`

- `STA_013` -- `si32_sta_covariance_q16_f` SHALL compute the sample covariance in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for count < 2, `SI32_ERROR_OVERFLOW` on accumulator overflow, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_correlation_q16`, `test_sta_covariance_overflow2`, `test_sta_ewma_step_saturate`
  - `test_sta_ewvar_step_overflow`, `test_sta_histogram_cdf_step`, `test_sta_mad_sorted`
  - `test_sta_mean_array_overflow`, `test_sta_percentile_null_values`
  - `test_sta_sum_array_negative_overflow`, `test_sta_trimmed_mean_trim_too_large`
  - `test_sta_zscore_errors`

- `STA_014` -- `si32_sta_correlation_q16_f` SHALL compute the Pearson correlation coefficient in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for count < 2, `SI32_ERROR_DIVIDE_BY_ZERO` for zero variance, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_correlation_null_result`, `test_sta_correlation_orthogonal`
  - `test_sta_correlation_q16`, `test_sta_covariance`, `test_sta_covariance_count_lt_2`
  - `test_sta_ewvar_saturate`, `test_sta_ewvar_step_saturation`, `test_sta_histogram_below_min`
  - `test_sta_histogram_bucket`, `test_sta_histogram_cdf_step`
  - `test_sta_linear_regression_overflow`, `test_sta_mad_sorted_null`
  - `test_sta_mode_hist_zero_bins`, `test_sta_percentile_count_one`
  - `test_sta_percentile_sorted_null`, `test_sta_quartile_index_4`, `test_sta_quartile_index_high`
  - `test_sta_quartile_index_zero`, `test_sta_regression_null_intercept`
  - `test_sta_trimmed_mean_trim_too_large`, `test_sta_zscore_errors`

- `STA_015` -- `si32_sta_linear_regression_q16_f` SHALL compute the OLS slope and intercept in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for count < 2, `SI32_ERROR_DIVIDE_BY_ZERO` for zero denominator, `SI32_ERROR_OVERFLOW` on accumulator overflow, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_correlation`, `test_sta_correlation_all_same`, `test_sta_correlation_null_result`
  - `test_sta_correlation_null_y`, `test_sta_correlation_result_null`, `test_sta_covariance`
  - `test_sta_ewma_step_normal`, `test_sta_ewvar_step_saturation`, `test_sta_iqr_sorted_four`
  - `test_sta_iqr_sorted_odd`, `test_sta_linear_regression_null_y`, `test_sta_linreg_null`
  - `test_sta_linreg_slope_null`, `test_sta_mad_sorted_null`, `test_sta_mode_hist_zero_bins`
  - `test_sta_pearson_corr_null_x`, `test_sta_percentile_null_result`
  - `test_sta_quartile_null_result`, `test_sta_regression_slope_overflow`, `test_sta_zscore_normal`

- `STA_016` -- `si32_sta_iqr_sorted_f` SHALL compute Q3 minus Q1 from sorted data; SHALL return `SI32_ERROR_OUT_OF_RANGE` for insufficient count, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_correlation`, `test_sta_correlation_count_lt_2`, `test_sta_covariance_count_lt_2`
  - `test_sta_covariance_normal`, `test_sta_covariance_overflow2`, `test_sta_iqr_sorted_four`
  - `test_sta_linear_regression`, `test_sta_zscore_errors`

- `STA_017` -- `si32_sta_quartile_sorted_f` SHALL compute Q1, Q2, or Q3 for quartile_index in {1, 2, 3}; SHALL return `SI32_ERROR_OUT_OF_RANGE` for invalid count or index, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_correlation_count_lt_2`, `test_sta_ewvar_saturation`, `test_sta_ewvar_underflow`
  - `test_sta_iqr_sorted`, `test_sta_iqr_sorted_count_lt_4`, `test_sta_linear_regression`
  - `test_sta_mad_large_count`, `test_sta_percentile_count_one`, `test_sta_percentile_count_zero`
  - `test_sta_percentile_null_result`, `test_sta_percentile_single`, `test_sta_quartile_bad_index`
  - `test_sta_quartile_count_zero`, `test_sta_trimmed_mean_null`, `test_sta_zscore_errors`

- `STA_018` -- `si32_sta_percentile_rank_sorted_f` SHALL compute the percentile rank of a value as count_below / count in Q16; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero count, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_iqr_sorted`, `test_sta_quartile_sorted`

- `STA_019` -- `si32_sta_zscore_q16_f` SHALL compute the z-score in Q16; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for zero stddev, `SI32_ERROR_OVERFLOW` on intermediate overflow, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sta_correlation_const_y`, `test_sta_correlation_q16`, `test_sta_ewma_step_normal`
  - `test_sta_histogram_below_min`, `test_sta_iqr_sorted_count_lt_4`
  - `test_sta_linear_regression_normal`, `test_sta_linreg_overflow`, `test_sta_linreg_slope_null`
  - `test_sta_percentile_rank_sorted`, `test_sta_percentile_sorted_bv2`
  - `test_sta_quartile_invalid_index`, `test_sta_quartile_sorted`

- `STA_020` -- `si32_sta_ewma_step_q16_f` SHALL advance the exponentially weighted moving average by one sample in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sta_correlation_constant`, `test_sta_correlation_orthogonal`, `test_sta_correlation_q16`
  - `test_sta_percentile_count1`, `test_sta_percentile_rank_sorted`
  - `test_sta_percentile_sorted_bv2`, `test_sta_quartile_invalid_index`
  - `test_sta_regression_overflow`, `test_sta_zscore`, `test_sta_zscore_normal`
  - `test_sta_zscore_stddev_zero`

- `STA_021` -- `si32_sta_ewvar_step_q16_f` SHALL advance both the exponentially weighted mean and variance by one sample in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_correlation_const_y`, `test_sta_correlation_constant`, `test_sta_ewma_overflow`
  - `test_sta_ewma_step`, `test_sta_ewma_step_saturate`, `test_sta_linear_regression_null_y`
  - `test_sta_linear_regression_overflow`, `test_sta_linreg_basic`, `test_sta_linreg_null`
  - `test_sta_percentile_count1`, `test_sta_regression_null_intercept`
  - `test_sta_regression_slope_overflow`, `test_sta_zscore`, `test_sta_zscore_overflow`
  - `test_sta_zscore_overflow_both_signs`

- `STA_022` -- `si32_sta_mode_from_histogram_f` SHALL return the index of the highest bin; ties resolved by first occurrence; SHALL return `SI32_ERROR_OUT_OF_RANGE` for zero bin_count, `SI32_ERROR_NULL_POINTER` for NULL pointers.
  - `test_sta_cusum_step_normal`, `test_sta_ewma_step`, `test_sta_ewvar_step`
  - `test_sta_histogram_bucket_width_zero`, `test_sta_mean_null_result`
  - `test_sta_quartile_bad_index`, `test_sta_quartile_index_4`, `test_sta_sum_overflow`

- `STA_023` -- `si32_sta_cusum_step_f` SHALL advance the one-sided CUSUM accumulator; SHALL return `SI32_ERROR_DOMAIN` for negative slack, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sta_ewma_alpha_invalid`, `test_sta_ewvar_step`, `test_sta_histogram_bucket_width_zero`
  - `test_sta_mode_from_histogram`

- `STA_024` -- `si32_sta_threshold_crossed_f` SHALL return `SI32_TRUE` on a rising or falling threshold crossing; `SI32_FALSE` if no crossing occurred.
  - `test_sta_cusum_step`, `test_sta_ewma_overflow`, `test_sta_ewvar_overflow`
  - `test_sta_mode_from_histogram`, `test_sta_threshold_falling`, `test_sta_threshold_rising`

- `STA_025` -- `si32_sta_histogram_bucket_f` SHALL map a value to a bucket index clamped to [0, bucket_count-1]; SHALL return `SI32_ERROR_DOMAIN` for non-positive bucket_width or bucket_count, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sta_cusum_step`, `test_sta_ewma_alpha_invalid`, `test_sta_histogram_bucket`
  - `test_sta_mad_large_count`, `test_sta_quartile_index_zero`, `test_sta_threshold_crossed`
  - `test_sta_zscore_stddev_zero`

### si32_supervision

**Test file:** `test_si32_supervision.c` -- **102 tests**

#### Requirement Coverage -- si32_supervision

- `SUP_001` -- Correct computation for valid inputs
  - `test_sup_data_loss_ratio_basic`, `test_sup_data_loss_received_gt_expected`
  - `test_sup_debounce_multi_step`, `test_sup_debounce_off`, `test_sup_debounce_off_path`
  - `test_sup_debounce_off_trip`, `test_sup_debounce_ticks_off`
  - `test_sup_debounce_ticks_step_basic`
  - `test_sup_debounce_ticks_step_glitch_filter_step_et_al_mixed`, `test_sup_glitch_filter_accept`
  - `test_sup_glitch_filter_multi_step`, `test_sup_glitch_filter_step_basic`
  - `test_sup_glitch_filter_unstable`, `test_sup_heartbeat_missed_no`
  - `test_sup_heartbeat_missed_yes`, `test_sup_heartbeat_not_missed`
  - `test_sup_heartbeat_window_ok_no`, `test_sup_heartbeat_window_ok_yes`
  - `test_sup_hysteresis_step_basic`, `test_sup_monoflop_decrement`, `test_sup_monoflop_multi_step`
  - `test_sup_monoflop_no_trigger_empty`, `test_sup_monoflop_remaining`
  - `test_sup_monoflop_step_basic`, `test_sup_nmr_too_few`, `test_sup_nmr_vote_basic`
  - `test_sup_nmr_vote_disagreement`, `test_sup_rate_plausibility_basic`
  - `test_sup_ratio_q16_debounce_ticks_step_et_al_mixed`, `test_sup_seq_counter_bad_modulus`
  - `test_sup_seq_counter_delta_basic`, `test_sup_seq_counter_next_basic`
  - `test_sup_seq_counter_valid_no`, `test_sup_seq_counter_valid_yes`
  - `test_sup_seq_counter_wraparound`, `test_sup_sequence_counter_valid_skip`
  - `test_sup_sequence_counter_valid_too_far`, `test_sup_sequence_delta_normal`
  - `test_sup_stale_data_no`, `test_sup_stale_data_yes`, `test_sup_stuck_signal_changes`
  - `test_sup_stuck_signal_maxval`, `test_sup_stuck_signal_multi_step`
  - `test_sup_stuck_signal_step_basic`, `test_sup_trip_counter_clear`, `test_sup_trip_counter_event`
  - `test_sup_trip_counter_multi_step`, `test_sup_trip_counter_no_event_no_clear`
  - `test_sup_trip_counter_step_basic`, `test_sup_watchdog_trigger_due_no`
  - `test_sup_watchdog_trigger_due_yes`, `test_sup_watchdog_window_ok_too_early`
  - `test_sup_watchdog_window_ok_too_late`, `test_sup_watchdog_window_ok_yes`
  - `test_sup_window_comparator_above_hi`, `test_sup_window_comparator_basic`
  - `test_sup_window_comparator_below_lo`

- `SUP_002` -- NULL pointer rejection
  - `test_sup_data_loss_ratio_null`, `test_sup_debounce_null_checks`
  - `test_sup_glitch_filter_null_checks`, `test_sup_hysteresis_step_null`
  - `test_sup_monoflop_null_checks`, `test_sup_nmr_vote_null`, `test_sup_nmr_vote_null_bv2`
  - `test_sup_nmr_vote_null_result`, `test_sup_null_errors`, `test_sup_seq_counter_delta_null`
  - `test_sup_seq_counter_next_null`, `test_sup_stuck_signal_null_checks`
  - `test_sup_trip_counter_null_checks`

- `SUP_003` -- Overflow/error detection
  - `test_sup_debounce_neg_on_ticks`, `test_sup_debounce_neg_ticks`
  - `test_sup_debounce_zero_off_ticks`, `test_sup_debounce_zero_on_ticks`
  - `test_sup_glitch_filter_neg_tolerance`, `test_sup_glitch_filter_zero_required`
  - `test_sup_glitch_neg_tolerance`, `test_sup_monoflop_neg_hold`
  - `test_sup_monoflop_neg_hold_ticks`, `test_sup_ratio_q16_glitch_filter_step_et_al_overflow`
  - `test_sup_seq_counter_invalid_modulus`, `test_sup_seq_counter_neg_mod`
  - `test_sup_seq_counter_neg_modulus`, `test_sup_sequence_counter_valid_zero_delta`
  - `test_sup_stuck_neg_deadband`, `test_sup_stuck_signal_neg_deadband`
  - `test_sup_stuck_signal_neg_threshold`, `test_sup_trip_counter_neg_limit`
  - `test_sup_trip_neg_limit`

- `SUP_004` -- Boundary value correctness
  - `test_sup_data_loss_ratio_clamp_negative`, `test_sup_data_loss_ratio_clamp_positive`
  - `test_sup_heartbeat_above_max`, `test_sup_heartbeat_below_min`
  - `test_sup_seq_counter_delta_wrap`, `test_sup_seq_counter_next_wrap`, `test_sup_seq_counter_wrap`
  - `test_sup_sequence_delta_wrap`, `test_sup_trip_counter_saturate`
  - `test_sup_watchdog_window_ok_exact_lower_boundary`, `test_sup_window_comparator_boundary_hi`
  - `test_sup_window_comparator_boundary_lo`, `test_supervision_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_supervision

- `SUP_005` -- `si32_sup_sequence_counter_next_f` SHALL return (counter + 1) % modulus; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for modulus <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_data_loss_received_gt_expected`, `test_sup_nmr_too_few`
  - `test_sup_seq_counter_bad_modulus`, `test_sup_seq_counter_next_basic`
  - `test_sup_seq_counter_next_null`, `test_sup_stale_data_no`, `test_sup_stale_data_yes`
  - `test_sup_trip_counter_multi_step`

- `SUP_006` -- `si32_sup_sequence_counter_delta_f` SHALL return (current - previous + modulus) % modulus; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for modulus <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_heartbeat_not_missed`, `test_sup_nmr_vote_null_bv2`, `test_sup_nmr_vote_null_result`
  - `test_sup_seq_counter_bad_modulus`, `test_sup_seq_counter_delta_null`
  - `test_sup_seq_counter_neg_modulus`, `test_sup_seq_counter_next_basic`
  - `test_sup_seq_counter_next_wrap`, `test_sup_sequence_delta_normal`
  - `test_sup_trip_counter_multi_step`, `test_sup_trip_neg_limit`

- `SUP_007` -- `si32_sup_sequence_counter_valid_f` SHALL return `SI32_TRUE` when 0 < delta <= max_skip; `SI32_FALSE` otherwise.
  - `test_sup_debounce_off`, `test_sup_debounce_ticks_off`, `test_sup_debounce_zero_off_ticks`
  - `test_sup_glitch_filter_accept`, `test_sup_heartbeat_above_max`, `test_sup_heartbeat_below_min`
  - `test_sup_heartbeat_not_missed`, `test_sup_seq_counter_delta_basic`
  - `test_sup_seq_counter_delta_null`, `test_sup_seq_counter_valid_yes`
  - `test_sup_seq_counter_wraparound`, `test_sup_sequence_counter_valid_skip`

- `SUP_008` -- `si32_sup_stale_data_f` SHALL return `SI32_TRUE` when (now - sample_time) > max_age; `SI32_FALSE` otherwise.
  - `test_sup_heartbeat_window_ok_no`, `test_sup_heartbeat_window_ok_yes`, `test_sup_stale_data_yes`
  - `test_sup_trip_counter_multi_step`

- `SUP_009` -- `si32_sup_stuck_signal_step_f` SHALL increment same_count when \
  - `test_sup_glitch_filter_multi_step`, `test_sup_glitch_filter_null_checks`
  - `test_sup_glitch_filter_step_basic`, `test_sup_heartbeat_above_max`
  - `test_sup_monoflop_multi_step`, `test_sup_monoflop_null_checks`, `test_sup_monoflop_step_basic`
  - `test_sup_seq_counter_delta_wrap`, `test_sup_seq_counter_invalid_modulus`
  - `test_sup_seq_counter_neg_modulus`, `test_sup_seq_counter_wrap`
  - `test_sup_seq_counter_wraparound`, `test_sup_sequence_delta_normal`
  - `test_sup_sequence_delta_wrap`, `test_sup_stuck_signal_maxval`
  - `test_sup_trip_counter_multi_step`

- `SUP_010` -- `si32_sup_glitch_filter_step_f` SHALL update accepted when stable_count reaches required_count; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative tolerance or required_count, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_debounce_multi_step`, `test_sup_debounce_null_checks`
  - `test_sup_debounce_ticks_step_basic`, `test_sup_nmr_vote_basic`
  - `test_sup_seq_counter_invalid_modulus`, `test_sup_seq_counter_wrap`
  - `test_sup_sequence_counter_valid_skip`, `test_sup_sequence_counter_valid_too_far`
  - `test_sup_sequence_delta_wrap`, `test_sup_stuck_neg_deadband`, `test_sup_stuck_signal_changes`
  - `test_sup_stuck_signal_maxval`, `test_sup_stuck_signal_multi_step`
  - `test_sup_stuck_signal_neg_deadband`, `test_sup_stuck_signal_neg_threshold`
  - `test_sup_trip_counter_multi_step`, `test_sup_trip_counter_null_checks`
  - `test_sup_trip_counter_step_basic`

- `SUP_011` -- `si32_sup_debounce_ticks_step_f` SHALL transition state after reaching on_ticks or off_ticks; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative on_ticks or off_ticks, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_debounce_off_path`, `test_sup_debounce_zero_off_ticks`
  - `test_sup_debounce_zero_on_ticks`, `test_sup_glitch_filter_accept`
  - `test_sup_glitch_filter_neg_tolerance`, `test_sup_glitch_filter_unstable`
  - `test_sup_glitch_filter_zero_required`, `test_sup_glitch_neg_tolerance`
  - `test_sup_nmr_vote_basic`, `test_sup_nmr_vote_null`, `test_sup_sequence_counter_valid_too_far`
  - `test_sup_stuck_neg_deadband`, `test_sup_stuck_signal_changes`
  - `test_sup_stuck_signal_multi_step`, `test_sup_stuck_signal_neg_deadband`
  - `test_sup_stuck_signal_neg_threshold`, `test_sup_stuck_signal_null_checks`
  - `test_sup_stuck_signal_step_basic`, `test_sup_trip_counter_multi_step`
  - `test_sup_trip_counter_null_checks`, `test_sup_trip_counter_step_basic`

- `SUP_012` -- `si32_sup_monoflop_step_f` SHALL reload counter to hold_ticks on trigger and decrement each step; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative hold_ticks, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_debounce_multi_step`, `test_sup_debounce_neg_on_ticks`, `test_sup_debounce_neg_ticks`
  - `test_sup_debounce_null_checks`, `test_sup_debounce_off_path`, `test_sup_debounce_off_trip`
  - `test_sup_debounce_ticks_off`, `test_sup_debounce_ticks_step_basic`
  - `test_sup_glitch_filter_multi_step`, `test_sup_glitch_filter_neg_tolerance`
  - `test_sup_glitch_filter_null_checks`, `test_sup_glitch_filter_step_basic`
  - `test_sup_glitch_neg_tolerance`, `test_sup_sequence_counter_valid_zero_delta`
  - `test_sup_trip_counter_multi_step`

- `SUP_013` -- `si32_sup_trip_counter_step_f` SHALL increment counter on event, clear on clear, and set result to `SI32_TRUE` when counter >= limit; SHALL return `SI32_ERROR_INVALID_ARGUMENT` for negative limit, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_debounce_neg_on_ticks`, `test_sup_debounce_off_trip`, `test_sup_monoflop_decrement`
  - `test_sup_monoflop_multi_step`, `test_sup_monoflop_neg_hold`
  - `test_sup_monoflop_no_trigger_empty`, `test_sup_monoflop_null_checks`
  - `test_sup_monoflop_step_basic`, `test_sup_seq_counter_neg_mod`
  - `test_sup_sequence_counter_valid_zero_delta`, `test_sup_stuck_signal_multi_step`
  - `test_sup_stuck_signal_null_checks`, `test_sup_stuck_signal_step_basic`
  - `test_sup_trip_counter_event`, `test_sup_trip_counter_multi_step`
  - `test_sup_trip_counter_neg_limit`

- `SUP_014` -- `si32_sup_data_loss_ratio_q16_f` SHALL compute (expected - received) * 65536 / expected and clamp the result to [INT32_MIN, INT32_MAX]; a negative result indicates over-delivery (received > expected); SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for expected == 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_data_loss_ratio_null`, `test_sup_seq_counter_valid_no`
  - `test_sup_seq_counter_valid_yes`, `test_sup_stuck_signal_multi_step`
  - `test_sup_trip_counter_clear`, `test_sup_trip_counter_multi_step`
  - `test_sup_trip_counter_neg_limit`

- `SUP_015` -- `si32_sup_hysteresis_step_f` SHALL implement a Schmitt-trigger comparator; SHALL return `SI32_ERROR_DOMAIN` for lo > hi, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_data_loss_ratio_basic`, `test_sup_data_loss_ratio_null`
  - `test_sup_hysteresis_step_null`, `test_sup_trip_counter_multi_step`

- `SUP_016` -- `si32_sup_window_comparator_f` SHALL return `SI32_TRUE` if lo <= value <= hi; `SI32_FALSE` otherwise.
  - `test_sup_hysteresis_step_basic`, `test_sup_hysteresis_step_null`
  - `test_sup_window_comparator_basic`, `test_sup_window_comparator_below_lo`
  - `test_sup_window_comparator_boundary_hi`, `test_sup_window_comparator_boundary_lo`

- `SUP_017` -- `si32_sup_rate_plausibility_f` SHALL return `SI32_TRUE` if \
  - `test_sup_window_comparator_above_hi`

- `SUP_018` -- `si32_sup_nmr_vote_f` SHALL return the majority-voted value from N channels within tolerance; SHALL return `SI32_ERROR_DOMAIN` for no majority, `SI32_ERROR_OUT_OF_RANGE` for count < 2, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_sup_data_loss_received_gt_expected`, `test_sup_debounce_neg_ticks`
  - `test_sup_monoflop_remaining`, `test_sup_nmr_vote_null`, `test_sup_nmr_vote_null_bv2`
  - `test_sup_rate_plausibility_basic`, `test_sup_trip_counter_clear`, `test_sup_trip_counter_event`
  - `test_sup_trip_counter_saturate`, `test_sup_window_comparator_above_hi`

### si32_time

**Test file:** `test_si32_time.c` -- **55 tests**

#### Requirement Coverage -- si32_time

- `TIM_001` -- Correct computation for valid inputs
  - `test_tim_align_ceil_exact`, `test_tim_align_period_ceil`, `test_tim_align_period_floor`
  - `test_tim_deadline_reached`, `test_tim_deadline_too_early`, `test_tim_deadline_window_ok`
  - `test_tim_elapsed_since`, `test_tim_format_ms`, `test_tim_format_ms_large`
  - `test_tim_jitter_outside`, `test_tim_jitter_window_ok`, `test_tim_monotonic_interval_valid`
  - `test_tim_next_aligned`, `test_tim_next_aligned_already`, `test_tim_next_aligned_bv2`
  - `test_tim_next_aligned_exact`, `test_tim_next_aligned_nonzero_delta`, `test_tim_period_phase`
  - `test_tim_period_phase_bv2`, `test_tim_periodic_next`, `test_tim_phase_accumulate`
  - `test_tim_rate_hz_q16`, `test_tim_remaining_ahead`, `test_tim_tick_after`
  - `test_tim_tick_before`, `test_tim_tick_distance_signed`, `test_tim_tick_elapsed`
  - `test_tim_tick_outside_window`, `test_tim_tick_within_window`
  - `test_tim_tick_within_window_false`, `test_tim_tick_within_window_outside`
  - `test_tim_timeout_extend`, `test_tim_timeout_extend_bv2`, `test_tim_timeout_shrink`
  - `test_tim_timer_remaining`, `test_time_align_ceil_negative_tick`
  - `test_time_align_floor_negative_rem`, `test_time_elapsed_since_underflow`
  - `test_time_rate_hz_q16_negative_freq`

- `TIM_002` -- NULL pointer rejection
  - `test_tim_format_ms_null_hours`, `test_tim_format_ms_null_millis`
  - `test_tim_format_ms_null_minutes`, `test_tim_format_ms_null_seconds`

- `TIM_003` -- Overflow/error detection
  - `test_tim_monotonic_invalid`, `test_tim_next_aligned_zero_delta`, `test_tim_period_phase_neg`
  - `test_tim_rate_hz_zero_period`, `test_tim_timeout_extend_overflow`
  - `test_time_align_ceil_overflow`, `test_time_align_floor_overflow`
  - `test_time_elapsed_since_overflow`, `test_time_next_aligned_overflow`
  - `test_time_rate_hz_q16_neg_period`

- `TIM_004` -- Boundary value correctness
  - `test_tim_phase_accumulate_exact_modulus_wrap`, `test_time_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_time

- `TIM_005` -- `si32_tim_periodic_next_f` SHALL compute the next multiple of period after now; SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_deadline_reached`, `test_tim_tick_elapsed`

- `TIM_006` -- `si32_tim_align_period_floor_f` SHALL compute floor(tick / period) * period; SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_OVERFLOW` when the floor result is below INT32_MIN, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_deadline_reached`, `test_tim_periodic_next`

- `TIM_007` -- `si32_tim_align_period_ceil_f` SHALL compute ceil(tick / period) * period; SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer, `SI32_ERROR_OVERFLOW` when the aligned result exceeds INT32_MAX.
  - `test_tim_align_period_floor`, `test_tim_format_ms_large`, `test_tim_next_aligned_bv2`
  - `test_tim_periodic_next`, `test_time_align_ceil_negative_tick`, `test_time_align_floor_overflow`

- `TIM_008` -- `si32_tim_phase_accumulate_f` SHALL advance phase by increment modulo modulus; SHALL return `SI32_ERROR_DOMAIN` for modulus <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_align_period_ceil`, `test_tim_align_period_floor`, `test_tim_next_aligned_already`
  - `test_tim_next_aligned_nonzero_delta`

- `TIM_009` -- `si32_tim_timer_remaining_f` SHALL return max(deadline - now, 0) using unsigned subtraction; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_align_ceil_exact`, `test_tim_align_period_ceil`, `test_tim_next_aligned_bv2`
  - `test_tim_phase_accumulate`

- `TIM_010` -- `si32_tim_monotonic_interval_valid_f` SHALL return `SI32_TRUE` when elapsed(start, end) <= max_span; `SI32_FALSE` otherwise.
  - `test_tim_align_ceil_exact`, `test_tim_phase_accumulate`, `test_tim_remaining_ahead`
  - `test_tim_timer_remaining`

- `TIM_011` -- `si32_tim_tick_distance_signed_f` SHALL return signed modular distance as (si32_t)((si32_u32_t)b - (si32_u32_t)a); SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_monotonic_interval_valid`, `test_tim_timer_remaining`

- `TIM_012` -- `si32_tim_tick_within_window_f` SHALL return `SI32_TRUE` when (value - start) as unsigned < width; `SI32_FALSE` otherwise.
  - `test_tim_deadline_too_early`, `test_tim_jitter_outside`, `test_tim_monotonic_interval_valid`
  - `test_tim_monotonic_invalid`, `test_tim_next_aligned_exact`, `test_tim_next_aligned_zero_delta`
  - `test_tim_rate_hz_zero_period`, `test_tim_tick_distance_signed`

- `TIM_013` -- `si32_tim_deadline_window_ok_f` SHALL return `SI32_TRUE` when earliest <= now <= latest using modular comparison; `SI32_FALSE` otherwise.
  - `test_tim_next_aligned_zero_delta`, `test_tim_tick_distance_signed`
  - `test_tim_tick_outside_window`, `test_tim_tick_within_window`

- `TIM_014` -- `si32_tim_period_phase_f` SHALL return now mod period in [0, period); SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_deadline_window_ok`, `test_tim_elapsed_since`, `test_tim_format_ms_null_minutes`
  - `test_tim_format_ms_null_seconds`, `test_tim_next_aligned`, `test_tim_tick_within_window`

- `TIM_015` -- `si32_tim_timeout_extend_f` SHALL return deadline + extension via 64-bit widening; SHALL return `SI32_ERROR_OVERFLOW` on overflow, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_deadline_window_ok`, `test_tim_next_aligned`, `test_tim_period_phase`
  - `test_tim_period_phase_bv2`, `test_tim_timeout_extend`

- `TIM_016` -- `si32_tim_timeout_shrink_f` SHALL return deadline - reduction using wrapping unsigned subtraction; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_timeout_extend`, `test_tim_timeout_extend_overflow`

- `TIM_017` -- `si32_tim_rate_hz_q16_f` SHALL compute tick_freq_hz / period_ticks in Q16; SHALL return `SI32_ERROR_DIVIDE_BY_ZERO` for period_ticks == 0, `SI32_ERROR_DOMAIN` for period_ticks < 0 or tick_freq_hz <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_format_ms_null_seconds`, `test_tim_period_phase_neg`
  - `test_tim_timeout_extend_overflow`, `test_tim_timeout_shrink`, `test_time_align_ceil_overflow`

- `TIM_018` -- `si32_tim_format_ms_f` SHALL decompose total_ms into days/hours/minutes/seconds/millis; SHALL return `SI32_ERROR_NULL_POINTER` for any NULL output pointer.
  - `test_tim_format_ms_null_hours`, `test_tim_format_ms_null_millis`
  - `test_tim_format_ms_null_minutes`, `test_tim_jitter_outside`, `test_tim_period_phase_bv2`
  - `test_tim_rate_hz_q16`, `test_tim_tick_within_window_false`, `test_tim_timeout_extend_bv2`
  - `test_tim_timeout_shrink`

- `TIM_019` -- `si32_tim_jitter_window_ok_f` SHALL return `SI32_TRUE` when actual_tick is within [expected + early_jitter, expected + late_jitter]; `SI32_FALSE` otherwise.
  - `test_tim_deadline_too_early`, `test_tim_format_ms`, `test_tim_rate_hz_q16`
  - `test_tim_tick_outside_window`

- `TIM_020` -- `si32_tim_elapsed_since_f` SHALL compute (now - reference) using 64-bit widening; if the raw delta is below INT32_MIN (indicating a 32-bit counter wrap), one 2^32 wrap period SHALL be added before clamping; the result SHALL be clamped to [INT32_MIN, INT32_MAX]; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_format_ms`, `test_tim_jitter_window_ok`, `test_time_elapsed_since_underflow`
  - `test_time_rate_hz_q16_neg_period`

- `TIM_021` -- `si32_tim_next_aligned_f` SHALL return the smallest tick t > now such that (t - phase) mod period == 0; SHALL return `SI32_ERROR_DOMAIN` for period <= 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tim_elapsed_since`, `test_tim_format_ms_large`, `test_tim_jitter_window_ok`
  - `test_tim_monotonic_invalid`, `test_tim_next_aligned_already`, `test_tim_next_aligned_exact`
  - `test_tim_period_phase_neg`, `test_tim_rate_hz_zero_period`, `test_tim_remaining_ahead`
  - `test_tim_tick_within_window_outside`, `test_tim_timeout_extend_bv2`

### si32_tmr

**Test file:** `test_si32_tmr.c` -- **44 tests**

#### Requirement Coverage -- si32_tmr

- `TMR_001` -- Correct computation for valid inputs
  - `test_tmr_compare_bits_different`, `test_tmr_compare_bits_different_bv2`
  - `test_tmr_compare_bits_same`, `test_tmr_compare_bits_same_bv2`, `test_tmr_decode_bit_all_high`
  - `test_tmr_decode_bit_all_low`, `test_tmr_decode_bit_majority_high`
  - `test_tmr_decode_bit_majority_low`, `test_tmr_decode_byte_encode_byte_scrub_nibble_mixed`
  - `test_tmr_decode_nibble_encode_byte_encode_nibble_scrub_bit_mixed`, `test_tmr_encode_bit_high`
  - `test_tmr_encode_bit_low`, `test_tmr_encode_byte_256`, `test_tmr_encode_decode_byte_roundtrip`
  - `test_tmr_encode_decode_nibble_roundtrip`, `test_tmr_encode_nibble_oor`
  - `test_tmr_has_disagreement_no`, `test_tmr_has_disagreement_true`
  - `test_tmr_has_disagreement_yes`, `test_tmr_nibble_agreement`
  - `test_tmr_nibble_disagree_all_equal`, `test_tmr_nibble_disagreement`
  - `test_tmr_nibble_disagreement_all_equal`, `test_tmr_nibble_disagreement_basic`
  - `test_tmr_nibble_disagreement_c0_eq_c1`, `test_tmr_nibble_disagreement_true`
  - `test_tmr_nibble_no_disagreement`, `test_tmr_scrub_bit`, `test_tmr_scrub_bit_clean`
  - `test_tmr_scrub_bit_upset`, `test_tmr_scrub_nibble_basic`, `test_tmr_upset_count`
  - `test_tmr_upset_count_none`, `test_tmr_upset_count_nonzero`, `test_tmr_upset_count_one`
  - `test_tmr_upset_count_two_separate_upsets`

- `TMR_002` -- NULL pointer rejection
  - `test_tmr_encode_byte_null`, `test_tmr_encode_byte_null_hi`, `test_tmr_encode_nibble_null`
  - `test_tmr_null_errors`, `test_tmr_scrub_bit_null`, `test_tmr_scrub_nibble_null`

- `TMR_003` -- Overflow/error detection
  - `test_tmr_encode_byte_neg`

- `TMR_004` -- Boundary value correctness
  - `test_tmr_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_tmr

- `TMR_005` -- `si32_tmr_scrub_nibble_f` SHALL decode and re-encode a TMR nibble word; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tmr_encode_byte_null`, `test_tmr_encode_decode_byte_roundtrip`
  - `test_tmr_nibble_disagreement_basic`, `test_tmr_scrub_nibble_null`

- `TMR_006` -- `si32_tmr_has_disagreement_f` SHALL return `SI32_TRUE` if any 3-bit group in the low 30 bits contains a disagreement; `SI32_FALSE` otherwise.
  - `test_tmr_encode_byte_null_hi`, `test_tmr_has_disagreement_no`
  - `test_tmr_nibble_disagreement_true`, `test_tmr_scrub_bit_clean`, `test_tmr_scrub_bit_upset`

- `TMR_007` -- `si32_tmr_nibble_disagreement_f` SHALL return `SI32_TRUE` if any bit across the three nibble copies disagrees; `SI32_FALSE` otherwise.
  - `test_tmr_decode_byte_encode_byte_scrub_nibble_mixed`, `test_tmr_encode_byte_256`
  - `test_tmr_encode_byte_neg`, `test_tmr_encode_nibble_oor`, `test_tmr_has_disagreement_true`
  - `test_tmr_nibble_disagreement`, `test_tmr_nibble_disagreement_c0_eq_c1`
  - `test_tmr_nibble_no_disagreement`, `test_tmr_scrub_nibble_basic`, `test_tmr_scrub_nibble_null`
  - `test_tmr_upset_count`, `test_tmr_upset_count_nonzero`

- `TMR_008` -- `si32_tmr_compare_bits_f` SHALL return `SI32_TRUE` if both TMR words majority-vote to the same bit; `SI32_FALSE` otherwise.
  - `test_tmr_compare_bits_same`, `test_tmr_compare_bits_same_bv2`, `test_tmr_nibble_agreement`
  - `test_tmr_nibble_disagreement`, `test_tmr_upset_count_none`, `test_tmr_upset_count_one`

- `TMR_009` -- `si32_tmr_encode_byte_f` SHALL split a byte into low and high nibbles and encode each as a TMR word; SHALL return `SI32_ERROR_OUT_OF_RANGE` for byte > 255 or < 0, `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tmr_compare_bits_different`, `test_tmr_compare_bits_same`
  - `test_tmr_decode_byte_encode_byte_scrub_nibble_mixed`, `test_tmr_encode_byte_null`
  - `test_tmr_nibble_disagree_all_equal`, `test_tmr_nibble_disagreement_basic`
  - `test_tmr_nibble_disagreement_true`, `test_tmr_nibble_no_disagreement`, `test_tmr_scrub_bit`
  - `test_tmr_upset_count`

- `TMR_010` -- `si32_tmr_decode_byte_f` SHALL decode two TMR nibble words and reassemble the byte; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_tmr_compare_bits_different`, `test_tmr_encode_byte_null`
  - `test_tmr_nibble_disagreement_basic`, `test_tmr_scrub_nibble_basic`

- `TMR_011` -- `si32_tmr_upset_count_f` SHALL count the number of 3-bit groups with disagreement in the low 30 bits; result SHALL be in [0, 10].
  - `test_tmr_compare_bits_different_bv2`, `test_tmr_encode_byte_null_hi`
  - `test_tmr_has_disagreement_no`, `test_tmr_has_disagreement_true`
  - `test_tmr_has_disagreement_yes`, `test_tmr_nibble_disagreement_all_equal`
  - `test_tmr_nibble_disagreement_basic`, `test_tmr_nibble_disagreement_c0_eq_c1`
  - `test_tmr_scrub_bit`, `test_tmr_upset_count_none`

- `TMR_012` -- `si32_tmr_encode_bit_f` SHALL replicate bit into positions 0, 1, and 2 with all other bits zero; result SHALL round-trip via `si32_tmr_decode_bit_f`.
  - `test_tmr_encode_bit_low`, `test_tmr_nibble_disagreement_basic`

### si32_units

**Test file:** `test_si32_units.c` -- **80 tests**

#### Requirement Coverage -- si32_units

- `UNI_001` -- Correct computation for valid inputs
  - `test_uni_bps_scale_basic`, `test_uni_calibrate_linear_identity`
  - `test_uni_calibrate_piecewise_above`, `test_uni_calibrate_piecewise_basic`
  - `test_uni_calibrate_piecewise_below`, `test_uni_calibrate_piecewise_dup`
  - `test_uni_calibrate_piecewise_edges`, `test_uni_calibrate_two_point_q16`
  - `test_uni_calibrate_two_point_q16_basic`, `test_uni_celsius_to_kelvin_checked_basic`
  - `test_uni_celsius_toahrenheit_basic`, `test_uni_hz_to_period_us_basic`
  - `test_uni_kelvin_to_celsius_checked_basic`, `test_uni_kmh_to_mmps_basic`
  - `test_uni_mbar_to_pa_basic`, `test_uni_mg_to_q16_ms2_basic`, `test_uni_mmps_to_kmh_q16_basic`
  - `test_uni_mph_to_mmps_basic`, `test_uni_ms_to_hz_q16_basic`, `test_uni_pa_to_mbar_basic`
  - `test_uni_percent_to_q16_50`, `test_uni_piecewise_paths`, `test_uni_plausibility_below_window`
  - `test_uni_plausibility_outside`, `test_uni_plausibility_window_basic`
  - `test_uni_plausibility_window_false`, `test_uni_ppb_scale_basic`, `test_uni_ppm_scale_basic`
  - `test_uni_ppm_scale_normal`, `test_uni_q16_ms2_to_mg_basic`
  - `test_uni_q16_rad_per_s_to_rpm_basic`, `test_uni_q16_to_percent_50`
  - `test_uni_rate_of_change_exceeded`, `test_uni_rate_of_change_ok`
  - `test_uni_rate_of_change_ok_no`, `test_uni_rate_of_change_ok_yes`
  - `test_uni_rpm_to_q16_rad_per_s_basic`, `test_uni_scale_pow10_positive`
  - `test_uni_scale_pow10_scale_pow2_mixed`, `test_uni_scale_pow2_edges`
  - `test_uni_scale_pow2_positive`, `test_uniahrenheit_to_celsius_basic`
  - `test_units_calibrate_piecewise_scale_pow10_mixed`

- `UNI_002` -- NULL pointer rejection
  - `test_uni_bps_scale_null`, `test_uni_calibrate_linear_null`, `test_uni_calibrate_piecewise_null`
  - `test_uni_calibrate_piecewise_null_bv2`, `test_uni_calibrate_piecewise_null_phys`
  - `test_uni_calibrate_piecewise_null_result`, `test_uni_calibrate_two_point_q16_null`
  - `test_uni_celsius_to_kelvin_checked_null`, `test_uni_celsius_toahrenheit_null`
  - `test_uni_hz_to_period_us_null`, `test_uni_kelvin_to_celsius_checked_null`
  - `test_uni_kmh_to_mmps_null`, `test_uni_mbar_to_pa_null`, `test_uni_mg_to_q16_ms2_null`
  - `test_uni_mmps_to_kmh_q16_null`, `test_uni_mph_to_mmps_null`, `test_uni_ms_to_hz_q16_null`
  - `test_uni_pa_to_mbar_null`, `test_uni_percent_to_q16_null`, `test_uni_ppb_scale_null`
  - `test_uni_ppm_scale_null`, `test_uni_q16_ms2_to_mg_null`, `test_uni_q16_rad_per_s_to_rpm_null`
  - `test_uni_q16_to_percent_null`, `test_uni_rpm_to_q16_rad_per_s_null`
  - `test_uni_scale_pow10_null`, `test_uni_scale_pow2_null`, `test_uniahrenheit_to_celsius_null`

- `UNI_003` -- Overflow/error detection
  - `test_uni_celsius_kelvin_domain`, `test_uni_hz_to_period_divzero`, `test_uni_ms_to_hz_divzero`
  - `test_uni_rate_of_change_neg`, `test_uni_scale_pow10_neg`, `test_uni_scale_pow10_neg_bv2`
  - `test_uni_scale_pow10_zero_exponent`, `test_uni_scale_pow2_neg`

- `UNI_004` -- Boundary value correctness
  - `test_units_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_units

- `UNI_005` -- `si32_uni_scale_pow2_f` SHALL shift a value by a signed power-of-two exponent in [-31, 31]; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_OUT_OF_RANGE` for exponent outside [-31, 31].
  - `test_uni_hz_to_period_divzero`, `test_uni_ppm_scale_normal`, `test_uni_scale_pow10_neg`
  - `test_uni_scale_pow10_neg_bv2`, `test_uni_scale_pow10_null`, `test_uni_scale_pow10_positive`
  - `test_uni_scale_pow2_null`, `test_uniahrenheit_to_celsius_basic`

- `UNI_006` -- `si32_uni_calibrate_linear_f` SHALL apply a linear calibration offset; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_calibrate_linear_null`, `test_uni_kmh_to_mmps_basic`, `test_uni_kmh_to_mmps_null`

- `UNI_007` -- `si32_uni_calibrate_two_point_q16_f` SHALL compute a Q16 linear interpolation between two calibration points; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DIVIDE_BY_ZERO` when the two raw points are identical.
  - `test_uni_bps_scale_basic`, `test_uni_bps_scale_null`, `test_uni_calibrate_two_point_q16_null`
  - `test_uni_scale_pow10_neg`, `test_uni_scale_pow2_edges`

- `UNI_008` -- `si32_uni_calibrate_piecewise_f` SHALL interpolate within a sorted piecewise-linear calibration table; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_OUT_OF_RANGE` for insufficient breakpoints; complexity is O(n) where n is the breakpoint count.
  - `test_uni_calibrate_piecewise_below`, `test_uni_calibrate_piecewise_null`
  - `test_uni_calibrate_piecewise_null_phys`, `test_uni_calibrate_piecewise_null_result`
  - `test_uni_calibrate_two_point_q16`, `test_uni_calibrate_two_point_q16_basic`
  - `test_uni_calibrate_two_point_q16_null`, `test_uni_hz_to_period_divzero`
  - `test_uni_ms_to_hz_divzero`, `test_uni_piecewise_paths`, `test_uni_plausibility_window_false`
  - `test_uni_rate_of_change_exceeded`, `test_uni_rate_of_change_ok`, `test_uni_scale_pow10_neg_bv2`
  - `test_uni_scale_pow10_scale_pow2_mixed`, `test_uni_scale_pow2_edges`, `test_uni_scale_pow2_neg`

- `UNI_009` -- `si32_uni_rate_of_change_ok_f` SHALL return `SI32_TRUE` when \
  - `test_uni_calibrate_piecewise_edges`, `test_uni_calibrate_piecewise_null_bv2`
  - `test_uni_calibrate_two_point_q16`, `test_uni_q16_to_percent_50`, `test_uni_q16_to_percent_null`
  - `test_uni_rate_of_change_ok`, `test_uni_rate_of_change_ok_yes`, `test_uni_scale_pow2_neg`

- `UNI_010` -- `si32_uni_plausibility_window_f` SHALL return `SI32_TRUE` when value is within [minimum − tolerance, maximum + tolerance], `SI32_FALSE` otherwise.
  - `test_uni_calibrate_piecewise_above`, `test_uni_calibrate_piecewise_basic`
  - `test_uni_calibrate_piecewise_below`, `test_uni_calibrate_piecewise_null`
  - `test_uni_calibrate_piecewise_null_phys`, `test_uni_calibrate_piecewise_null_result`
  - `test_uni_plausibility_outside`

- `UNI_011` -- `si32_uni_percent_to_q16_f` SHALL convert a percentage (0–100) to a Q16 fraction; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_percent_to_q16_null`, `test_uni_scale_pow2_null`, `test_uni_scale_pow2_positive`

- `UNI_012` -- `si32_uni_q16_to_percent_f` SHALL convert a Q16 fraction to a percentage; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_percent_to_q16_50`, `test_uni_percent_to_q16_null`, `test_uni_q16_to_percent_null`

- `UNI_013` -- `si32_uni_kmh_to_mmps_f` SHALL convert kilometres per hour to millimetres per second; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_kmh_to_mmps_null`, `test_uni_rate_of_change_ok_no`, `test_uni_rate_of_change_ok_yes`

- `UNI_014` -- `si32_uni_mmps_to_kmh_q16_f` SHALL convert millimetres per second to a Q16 km/h value; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_calibrate_piecewise_basic`, `test_uni_mmps_to_kmh_q16_null`
  - `test_uni_plausibility_window_basic`

- `UNI_015` -- `si32_uni_rpm_to_q16_rad_per_s_f` SHALL convert revolutions per minute to Q16 radians per second; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_mmps_to_kmh_q16_basic`, `test_uni_mmps_to_kmh_q16_null`
  - `test_uni_rpm_to_q16_rad_per_s_null`

- `UNI_016` -- `si32_uni_q16_rad_per_s_to_rpm_f` SHALL convert Q16 radians per second to revolutions per minute; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_q16_rad_per_s_to_rpm_null`, `test_uni_rpm_to_q16_rad_per_s_basic`
  - `test_uni_rpm_to_q16_rad_per_s_null`

- `UNI_017` -- `si32_uni_celsius_to_kelvin_checked_f` SHALL convert centi-Celsius to centi-Kelvin; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DOMAIN` for input below absolute zero (< −27315).
  - `test_uni_calibrate_piecewise_edges`, `test_uni_celsius_to_kelvin_checked_null`
  - `test_uni_q16_rad_per_s_to_rpm_basic`, `test_uni_q16_rad_per_s_to_rpm_null`
  - `test_uni_rate_of_change_neg`

- `UNI_018` -- `si32_uni_kelvin_to_celsius_checked_f` SHALL convert centi-Kelvin to centi-Celsius; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DOMAIN` for negative Kelvin input.
  - `test_uni_calibrate_piecewise_edges`, `test_uni_celsius_to_kelvin_checked_basic`
  - `test_uni_celsius_to_kelvin_checked_null`, `test_uni_kelvin_to_celsius_checked_null`
  - `test_uni_rate_of_change_neg`

- `UNI_019` -- `si32_uni_ms_to_hz_q16_f` SHALL convert a period in milliseconds to a Q16 frequency in Hz; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DIVIDE_BY_ZERO` for zero period.
  - `test_uni_celsius_kelvin_domain`, `test_uni_kelvin_to_celsius_checked_basic`
  - `test_uni_kelvin_to_celsius_checked_null`, `test_uni_ms_to_hz_q16_null`
  - `test_uni_rate_of_change_neg`

- `UNI_020` -- `si32_uni_hz_to_period_us_f` SHALL convert a frequency in Hz to a period in microseconds; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DIVIDE_BY_ZERO` for zero frequency.
  - `test_uni_celsius_kelvin_domain`, `test_uni_hz_to_period_us_null`, `test_uni_ms_to_hz_divzero`
  - `test_uni_ms_to_hz_q16_basic`, `test_uni_ms_to_hz_q16_null`

- `UNI_021` -- `si32_uni_mg_to_q16_ms2_f` SHALL convert milligravity to Q16 m/s²; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_hz_to_period_us_basic`, `test_uni_hz_to_period_us_null`, `test_uni_mg_to_q16_ms2_null`

- `UNI_022` -- `si32_uni_q16_ms2_to_mg_f` SHALL convert Q16 m/s² to milligravity; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_mg_to_q16_ms2_basic`, `test_uni_mg_to_q16_ms2_null`, `test_uni_q16_ms2_to_mg_null`

- `UNI_023` -- `si32_uni_pa_to_mbar_f` SHALL convert Pascals to millibars; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_pa_to_mbar_null`, `test_uni_q16_ms2_to_mg_basic`, `test_uni_q16_ms2_to_mg_null`

- `UNI_024` -- `si32_uni_mbar_to_pa_f` SHALL convert millibars to Pascals; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_mbar_to_pa_null`, `test_uni_pa_to_mbar_basic`, `test_uni_pa_to_mbar_null`

- `UNI_025` -- `si32_uni_mph_to_mmps_f` SHALL convert miles per hour to millimetres per second; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_mbar_to_pa_basic`, `test_uni_mbar_to_pa_null`, `test_uni_mph_to_mmps_null`

- `UNI_026` -- `si32_uni_celsius_to_fahrenheit_f` SHALL convert centi-Celsius to centi-Fahrenheit; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_celsius_toahrenheit_null`, `test_uni_mph_to_mmps_basic`, `test_uni_mph_to_mmps_null`

- `UNI_027` -- `si32_uni_fahrenheit_to_celsius_f` SHALL convert centi-Fahrenheit to centi-Celsius; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_uni_celsius_toahrenheit_basic`, `test_uni_celsius_toahrenheit_null`
  - `test_uniahrenheit_to_celsius_null`

### si32_vision

**Test file:** `test_si32_vision.c` -- **128 tests**

#### Requirement Coverage -- si32_vision

- `VIS_001` -- Correct computation for valid inputs
  - `test_vis_adaptive_threshold_above`, `test_vis_adaptive_threshold_below`, `test_vis_area_step`
  - `test_vis_argb_green_dominant`, `test_vis_argb_to_hsv_h_branches`, `test_vis_argb_to_hsv_h_red`
  - `test_vis_argb_to_sv_branches`, `test_vis_argb_to_y_black`, `test_vis_argb_to_y_white`
  - `test_vis_bbox_step`, `test_vis_bilinear_interp_center`, `test_vis_bilinear_interp_corner`
  - `test_vis_bilinear_interp_negative_fractional`, `test_vis_box_filter_step_basic`
  - `test_vis_branch_coverage`, `test_vis_canny_none`, `test_vis_canny_strong`
  - `test_vis_canny_threshold_pair_color_threshold_hsv_et_al_mixed`, `test_vis_canny_weak`
  - `test_vis_canny_weak_bv2`, `test_vis_cc_area_off`, `test_vis_cc_area_on`
  - `test_vis_cc_bbox_basic`, `test_vis_census_bit_brighter`, `test_vis_census_bit_darker`
  - `test_vis_color_paths`, `test_vis_color_threshold_hsv`, `test_vis_color_threshold_hsv_match`
  - `test_vis_dilation_step_basic`, `test_vis_erosion_dilation`, `test_vis_erosion_step_all_uniform`
  - `test_vis_erosion_step_basic`, `test_vis_fast_pixel_class_brighter`
  - `test_vis_fast_pixel_class_darker`, `test_vis_fast_pixel_class_similar`, `test_vis_filter_paths`
  - `test_vis_gradient_mag_sq_basic`, `test_vis_harris_measure_basic`
  - `test_vis_histogram_increment_basic`, `test_vis_histogram_paths`, `test_vis_histogram_range`
  - `test_vis_hough_rho`, `test_vis_hough_rho_basic`
  - `test_vis_hsv_h_canny_threshold_pair_area_step_bbox_step_mixed`
  - `test_vis_hsv_h_canny_threshold_pair_color_threshold_hsv_area_step_mixed`
  - `test_vis_hsv_h_color_threshold_hsv_area_step_bbox_step_mixed`
  - `test_vis_integral_box_sum_basic`, `test_vis_integral_image_step`
  - `test_vis_integral_image_step_basic`, `test_vis_laplacian_uniform`, `test_vis_lbp_bit_greater`
  - `test_vis_lbp_bit_less`, `test_vis_lbp_code8`, `test_vis_lbp_code8_basic`
  - `test_vis_matching_paths`, `test_vis_ncc_step_basic`, `test_vis_nms_1d_no_peak`
  - `test_vis_nms_1d_not_peak`, `test_vis_nms_1d_peak`, `test_vis_nms_1d_second_condition_false`
  - `test_vis_otsu_step_basic`, `test_vis_otsu_step_errors`, `test_vis_prewitt_x_uniform`
  - `test_vis_prewitt_y_uniform`, `test_vis_pyramid_box_sum`, `test_vis_pyramid_down2_basic`
  - `test_vis_sad_step_basic`, `test_vis_scharr_x_uniform`, `test_vis_scharr_y_uniform`
  - `test_vis_sobel_x_uniform`, `test_vis_sobel_y_gradient`, `test_vis_sobel_y_uniform`
  - `test_vis_ssd_step_basic`, `test_vis_ssim_contrast_paths`, `test_vis_ssim_contrast_same`
  - `test_vis_ssim_luminance_same`, `test_vis_uf_find_basic`, `test_vis_uf_find_chain`
  - `test_vis_uf_find_cycle`, `test_vis_uf_find_errors`, `test_vis_uf_find_negative`
  - `test_vis_uf_find_out_of_bounds`, `test_vis_uf_find_self`, `test_vis_uf_union_basic`
  - `test_vis_uf_union_errors`, `test_vis_uf_union_rank_paths`, `test_vis_ycbcr_to_argb_gray`

- `VIS_002` -- NULL pointer rejection
  - `test_vis_argb_to_sv_null`, `test_vis_argb_to_sv_null_sat`, `test_vis_bbox_null_max_x`
  - `test_vis_bbox_null_max_y`, `test_vis_bbox_null_min_x`, `test_vis_bbox_null_min_y`
  - `test_vis_bilinear_interp_null`, `test_vis_bilinear_interp_null_bv2`
  - `test_vis_box_filter_step_null`, `test_vis_harris_measure_null`, `test_vis_harris_null`
  - `test_vis_histogram_increment_null`, `test_vis_integral_null`, `test_vis_nms_3x3_null`
  - `test_vis_sad_step_null`, `test_vis_ssd_step_null`, `test_vis_ssd_step_null_bv2`

- `VIS_003` -- Overflow/error detection
  - `test_vis_edge_direction_neg`, `test_vis_error_paths`, `test_vis_gradient_mag_sq_zero`
  - `test_vis_hough_neg_theta`, `test_vis_ssim_contrast_neg`, `test_vis_ssim_contrast_zero_den`
  - `test_vis_ssim_lum_zero_den`, `test_vis_ssim_luminance_divzero`, `test_vis_ssim_luminance_neg`
  - `test_vis_uf_find_domain`, `test_vis_uf_find_neg_parent_entry`

- `VIS_004` -- Boundary value correctness
  - `test_vis_argb_clamp_bounds`, `test_vis_edge_direction_bin`, `test_vis_edge_direction_bin_horiz`
  - `test_vis_edge_direction_bin_vert`, `test_vis_edge_paths`, `test_vis_edge_vertical`
  - `test_vis_gradient_mag_sq_saturate`, `test_vis_ncc_step_edge_exact_product`
  - `test_vis_nms_3x3_edge_equal_neighbor_false_exact`, `test_vis_nms_3x3_max`
  - `test_vis_nms_3x3_not_max`, `test_vis_nms_not_max`, `test_vision_incremental_edge_wave`

#### Function-Level Requirement Coverage -- si32_vision

- `VIS_005` -- `si32_vis_sobel_y_f` SHALL compute the Sobel vertical gradient Gy = (bl+2·bc+br) − (tl+2·tc+tr) from six neighbouring pixels.
  - `test_vis_argb_to_sv_null`, `test_vis_sobel_y_uniform`, `test_vis_ycbcr_to_argb_gray`

- `VIS_006` -- `si32_vis_gradient_mag_sq_f` SHALL compute Gx²+Gy² using 64-bit intermediates, clamping to `INT32_MAX` on overflow.
  - `test_vis_argb_to_y_black`, `test_vis_argb_to_y_white`, `test_vis_color_threshold_hsv_match`
  - `test_vis_gradient_mag_sq_zero`

- `VIS_007` -- `si32_vis_laplacian_f` SHALL compute L = top+left+right+bottom − 4·center for a 3×3 cross kernel.
  - `test_vis_color_threshold_hsv_match`, `test_vis_sobel_x_uniform`, `test_vis_ssd_step_basic`

- `VIS_008` -- `si32_vis_box_filter_step_f` SHALL compute sum + add_col − remove_col for an incremental sliding-window box filter; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_argb_to_hsv_h_branches`, `test_vis_bilinear_interp_negative_fractional`
  - `test_vis_bilinear_interp_null`, `test_vis_box_filter_step_basic`
  - `test_vis_color_threshold_hsv_match`

- `VIS_009` -- `si32_vis_bilinear_interp_f` SHALL interpolate four pixel values using Q16 fractional coordinates with 64-bit intermediates; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_argb_to_hsv_h_branches`, `test_vis_argb_to_sv_null_sat`
  - `test_vis_bilinear_interp_center`, `test_vis_bilinear_interp_corner`
  - `test_vis_bilinear_interp_null`, `test_vis_hough_neg_theta`, `test_vis_lbp_code8`
  - `test_vis_sobel_y_gradient`, `test_vis_sobel_y_uniform`

- `VIS_010` -- `si32_vis_census_bit_f` SHALL return `SI32_TRUE` if neighbor < center, `SI32_FALSE` otherwise.
  - `test_vis_census_bit_darker`, `test_vis_gradient_mag_sq_basic`, `test_vis_gradient_mag_sq_zero`

- `VIS_011` -- `si32_vis_lbp_bit_f` SHALL return `SI32_TRUE` if neighbor >= center, `SI32_FALSE` otherwise.
  - `test_vis_census_bit_brighter`, `test_vis_census_bit_darker`, `test_vis_lbp_bit_greater`

- `VIS_012` -- `si32_vis_harris_measure_f` SHALL compute the Harris response R = det(M) − k·trace(M)² using 64-bit intermediates; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_argb_to_hsv_h_branches`, `test_vis_bilinear_interp_null_bv2`
  - `test_vis_box_filter_step_basic`, `test_vis_box_filter_step_null`
  - `test_vis_harris_measure_basic`, `test_vis_ssd_step_null_bv2`

- `VIS_013` -- `si32_vis_fast_pixel_class_f` SHALL return +1 if pixel > center+threshold, −1 if pixel < center−threshold, 0 otherwise.
  - `test_vis_fast_pixel_class_brighter`, `test_vis_fast_pixel_class_darker`
  - `test_vis_histogram_paths`, `test_vis_lbp_bit_greater`, `test_vis_lbp_bit_less`

- `VIS_014` -- `si32_vis_sad_step_f` SHALL accumulate acc + \
  - `test_vis_argb_to_hsv_h_branches`, `test_vis_fast_pixel_class_darker`
  - `test_vis_fast_pixel_class_similar`, `test_vis_histogram_paths`, `test_vis_sad_step_null`

- `VIS_015` -- `si32_vis_ssd_step_f` SHALL accumulate acc + (a−b)² using a 64-bit intermediate for the squaring step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_argb_to_sv_null_sat`, `test_vis_bilinear_interp_null_bv2`, `test_vis_histogram_paths`
  - `test_vis_sad_step_basic`, `test_vis_sad_step_null`, `test_vis_ssd_step_null`

- `VIS_016` -- `si32_vis_ncc_step_f` SHALL accumulate acc + a·b; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_erosion_step_all_uniform`, `test_vis_histogram_paths`, `test_vis_ssim_contrast_same`
  - `test_vis_ssim_luminance_same`, `test_vis_uf_find_neg_parent_entry`

- `VIS_017` -- `si32_vis_histogram_increment_f` SHALL increment hist[index] by 1; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer and `SI32_ERROR_OUT_OF_RANGE` for index > 255.
  - `test_vis_argb_clamp_bounds`, `test_vis_argb_to_hsv_h_branches`, `test_vis_argb_to_sv_branches`
  - `test_vis_harris_measure_basic`, `test_vis_harris_measure_null`
  - `test_vis_histogram_increment_basic`

- `VIS_018` -- `si32_vis_otsu_step_f` SHALL compute the inter-class variance for threshold t in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DIVIDE_BY_ZERO` for zero total_pixels.
  - `test_vis_argb_to_hsv_h_red`, `test_vis_argb_to_sv_branches`, `test_vis_histogram_range`
  - `test_vis_ncc_step_basic`

- `VIS_019` -- `si32_vis_uf_find_f` SHALL traverse the union-find parent chain to the root with path compression; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer, `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds x, and `SI32_ERROR_DOMAIN` for invalid parent chain; complexity is O(n).
  - `test_vis_argb_to_hsv_h_red`, `test_vis_edge_direction_neg`, `test_vis_edge_paths`
  - `test_vis_histogram_range`, `test_vis_nms_1d_second_condition_false`, `test_vis_otsu_step_basic`
  - `test_vis_otsu_step_errors`, `test_vis_uf_find_chain`, `test_vis_uf_find_negative`
  - `test_vis_uf_find_out_of_bounds`, `test_vis_uf_find_self`

- `VIS_020` -- `si32_vis_uf_union_f` SHALL merge two union-find trees by rank; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer and `SI32_ERROR_OUT_OF_RANGE` for out-of-bounds x or y.
  - `test_vis_otsu_step_basic`, `test_vis_otsu_step_errors`, `test_vis_uf_find_basic`
  - `test_vis_uf_find_errors`, `test_vis_uf_union_errors`

- `VIS_021` -- `si32_vis_ssim_luminance_q16_f` SHALL compute the SSIM luminance term (2·μx·μy+C1)/(μx²+μy²+C1) in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DOMAIN` for zero denominator.
  - `test_vis_bbox_null_max_y`, `test_vis_bbox_null_min_x`, `test_vis_cc_area_off`
  - `test_vis_cc_bbox_basic`, `test_vis_edge_paths`, `test_vis_uf_find_domain`
  - `test_vis_uf_union_errors`, `test_vis_uf_union_rank_paths`

- `VIS_022` -- `si32_vis_ssim_contrast_q16_f` SHALL compute the SSIM contrast-structure term in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer and `SI32_ERROR_DOMAIN` for zero denominator.
  - `test_vis_bbox_null_min_x`, `test_vis_cc_bbox_basic`, `test_vis_ssim_lum_zero_den`
  - `test_vis_ssim_luminance_divzero`, `test_vis_ssim_luminance_neg`, `test_vis_ssim_luminance_same`
  - `test_vis_uf_find_domain`, `test_vis_uf_union_rank_paths`

- `VIS_023` -- `si32_vis_scharr_x_f` SHALL compute the Scharr horizontal gradient (3·tr+10·mr+3·br) − (3·tl+10·ml+3·bl) for improved isotropy.
  - `test_vis_prewitt_x_uniform`, `test_vis_prewitt_y_uniform`

- `VIS_024` -- `si32_vis_scharr_y_f` SHALL compute the Scharr vertical gradient (3·bl+10·bc+3·br) − (3·tl+10·tc+3·tr).
  - `test_vis_prewitt_y_uniform`, `test_vis_scharr_x_uniform`

- `VIS_025` -- `si32_vis_prewitt_x_f` SHALL compute the Prewitt horizontal gradient (tr+mr+br) − (tl+ml+bl).
  - `test_vis_dilation_step_basic`, `test_vis_erosion_step_basic`

- `VIS_026` -- `si32_vis_prewitt_y_f` SHALL compute the Prewitt vertical gradient (bl+bc+br) − (tl+tc+tr).
  - `test_vis_erosion_step_basic`, `test_vis_prewitt_x_uniform`

- `VIS_027` -- `si32_vis_erosion_step_f` SHALL return min(center, n0, n1, n2, n3) for 4-connected morphological erosion.
  - `test_vis_argb_to_hsv_h_branches`, `test_vis_dilation_step_basic`
  - `test_vis_integral_box_sum_basic`, `test_vis_ssim_contrast_paths`
  - `test_vis_ssim_luminance_divzero`, `test_vis_uf_find_chain`, `test_vis_uf_find_neg_parent_entry`

- `VIS_028` -- `si32_vis_dilation_step_f` SHALL return max(center, n0, n1, n2, n3) for 4-connected morphological dilation.
  - `test_vis_argb_to_hsv_h_branches`, `test_vis_integral_box_sum_basic`
  - `test_vis_integral_image_step_basic`, `test_vis_ssim_contrast_paths`
  - `test_vis_ssim_luminance_divzero`

- `VIS_029` -- `si32_vis_integral_image_step_f` SHALL compute above+left−above_left+current using inclusion-exclusion; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_erosion_dilation`, `test_vis_histogram_increment_basic`
  - `test_vis_histogram_increment_null`, `test_vis_ssim_contrast_paths`
  - `test_vis_ssim_contrast_zero_den`, `test_vis_ssim_lum_zero_den`

- `VIS_030` -- `si32_vis_nms_1d_f` SHALL return `SI32_TRUE` if curr > prev AND curr > next (strict local maximum), `SI32_FALSE` otherwise.
  - `test_vis_argb_to_hsv_h_branches`, `test_vis_lbp_code8_basic`, `test_vis_nms_1d_not_peak`
  - `test_vis_nms_1d_peak`, `test_vis_scharr_y_uniform`, `test_vis_ssim_contrast_neg`
  - `test_vis_ssim_luminance_neg`

- `VIS_031` -- `si32_vis_argb_to_hsv_h_f` SHALL extract the hue angle (0–360 scaled) from an ARGB8888 color using piecewise-linear mapping; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_color_threshold_hsv`, `test_vis_integral_null`, `test_vis_lbp_code8`
  - `test_vis_ncc_step_basic`, `test_vis_ssim_contrast_same`, `test_vis_ssim_contrast_zero_den`

- `VIS_032` -- `si32_vis_adaptive_threshold_step_f` SHALL return 255 if pixel > local_mean − c, 0 otherwise.
  - `test_vis_adaptive_threshold_above`, `test_vis_lbp_code8`, `test_vis_nms_3x3_not_max`
  - `test_vis_nms_3x3_null`

- `VIS_033` -- `si32_vis_nms_3x3_f` SHALL set *result to `SI32_TRUE` if the center element of a 9-sample row-major window is strictly greater than all 8 neighbors, `SI32_FALSE` otherwise; SHALL return `SI32_ERROR_NULL_POINTER` for NULL pointer.
  - `test_vis_argb_green_dominant`, `test_vis_erosion_step_all_uniform`, `test_vis_integral_null`
  - `test_vis_ncc_step_edge_exact_product`, `test_vis_nms_1d_no_peak`, `test_vis_nms_1d_peak`
  - `test_vis_nms_3x3_max`, `test_vis_nms_3x3_not_max`

- `VIS_034` -- `si32_vis_edge_direction_bin_f` SHALL quantize a gradient vector (gx, gy) to a discrete orientation bin using octant classification; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_adaptive_threshold_above`, `test_vis_adaptive_threshold_below`
  - `test_vis_argb_green_dominant`, `test_vis_edge_direction_bin_horiz`, `test_vis_erosion_dilation`
  - `test_vis_integral_image_step`, `test_vis_nms_1d_not_peak`
  - `test_vis_nms_1d_second_condition_false`, `test_vis_nms_not_max`

- `VIS_035` -- `si32_vis_canny_threshold_pair_f` SHALL classify magnitude as 0 (< low), 1 (between), or 2 (≥ high); SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_canny_strong`, `test_vis_canny_weak`, `test_vis_edge_direction_bin_horiz`
  - `test_vis_edge_direction_bin_vert`, `test_vis_edge_vertical`, `test_vis_nms_not_max`

- `VIS_036` -- `si32_vis_hough_rho_q16_f` SHALL compute rho = x·cos(theta)+y·sin(theta) in Q16; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_canny_none`, `test_vis_canny_weak_bv2`, `test_vis_edge_direction_bin`
  - `test_vis_edge_vertical`, `test_vis_integral_image_step`, `test_vis_pyramid_down2_basic`

- `VIS_037` -- `si32_vis_pyramid_down2_step_f` SHALL average four pixels as (a+b+c+d+2)/4; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_canny_none`, `test_vis_canny_weak`, `test_vis_edge_direction_bin`
  - `test_vis_hough_rho`

- `VIS_038` -- `si32_vis_integral_box_sum_f` SHALL compute the inclusion-exclusion box sum br−tr−bl+tl from integral image corners; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_edge_direction_bin`, `test_vis_histogram_increment_null`, `test_vis_hough_rho`
  - `test_vis_integral_image_step_basic`

- `VIS_039` -- `si32_vis_connected_component_bbox_step_f` SHALL expand a bounding box to include point (x, y) by updating min/max x and y pointers; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_bbox_null_max_x`, `test_vis_bbox_null_max_y`, `test_vis_bbox_null_min_y`
  - `test_vis_cc_area_off`, `test_vis_cc_area_on`, `test_vis_harris_null`, `test_vis_hough_rho`
  - `test_vis_pyramid_box_sum`, `test_vis_ssd_step_null_bv2`

- `VIS_040` -- `si32_vis_connected_component_area_step_f` SHALL increment area by 1 if pixel_on is `SI32_TRUE`, otherwise leave area unchanged; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_vis_bbox_step`, `test_vis_cc_area_on`, `test_vis_hough_rho_basic`
  - `test_vis_pyramid_box_sum`, `test_vis_pyramid_down2_basic`

- `VIS_041` -- `si32_vis_color_threshold_hsv_f` SHALL return `SI32_TRUE` if h_min ≤ H ≤ h_max, S ≥ s_min, and V ≥ v_min, `SI32_FALSE` otherwise.
  - `test_vis_area_step`, `test_vis_bbox_step`, `test_vis_uf_find_basic`, `test_vis_uf_union_basic`

- `VIS_042` -- `si32_vis_lbp_code8_f` SHALL compute an 8-bit LBP code from a center pixel and 8 neighbors, setting bit k if neighbor k ≥ center.
  - `test_vis_area_step`, `test_vis_color_threshold_hsv`, `test_vis_scharr_x_uniform`
  - `test_vis_scharr_y_uniform`

### si32_watchdog

**Test file:** `test_si32_watchdog.c` -- **44 tests**

#### Requirement Coverage -- si32_watchdog

- `WDG_001` -- Correct computation for valid inputs
  - `test_wdg_branch_coverage`, `test_wdg_double_service_no`, `test_wdg_double_service_yes`
  - `test_wdg_expiry_margin_basic`, `test_wdg_in_window_no_early`, `test_wdg_in_window_no_late`
  - `test_wdg_in_window_yes`, `test_wdg_jitter_ok_no`, `test_wdg_jitter_ok_yes`
  - `test_wdg_miss_step_basic`, `test_wdg_miss_step_multi`, `test_wdg_missed_service_no`
  - `test_wdg_missed_service_yes`, `test_wdg_prescaler_bad_params`, `test_wdg_prescaler_basic`
  - `test_wdg_recovery_timeout_basic`, `test_wdg_reset_cause_valid_no`
  - `test_wdg_reset_cause_valid_yes`, `test_wdg_service_count_multi`
  - `test_wdg_service_count_step_basic`, `test_wdg_token_roundtrip`, `test_wdg_token_wrong`
  - `test_wdg_window_close_basic`, `test_wdg_window_open_basic`

- `WDG_002` -- NULL pointer rejection
  - `test_wdg_expiry_margin_null`, `test_wdg_miss_step_null`, `test_wdg_null_errors`
  - `test_wdg_prescaler_null`, `test_wdg_prescaler_null_bv2`, `test_wdg_prescaler_null_prescaler`
  - `test_wdg_prescaler_null_reload`, `test_wdg_recovery_timeout_null`
  - `test_wdg_service_count_null`, `test_wdg_token_null`, `test_wdg_window_close_null`
  - `test_wdg_window_open_null`

- `WDG_003` -- Overflow/error detection
  - `test_watchdog_prescaler_neg_timeout`, `test_wdg_prescaler_zero_max_reload`
  - `test_wdg_prescaler_zero_timeout`, `test_wdg_recovery_timeout_neg_reset_count`
  - `test_wdg_reset_cause_valid_zero_cause`

- `WDG_004` -- Boundary value correctness
  - `test_watchdog_incremental_edge_wave`, `test_wdg_edge_paths`
  - `test_wdg_recovery_timeout_max_lt_base`

#### Function-Level Requirement Coverage -- si32_watchdog

- `WDG_005` -- `si32_wdg_missed_service_f` SHALL return `SI32_TRUE` if the window has closed without a service, `SI32_FALSE` otherwise.
  - `test_wdg_in_window_no_early`, `test_wdg_in_window_no_late`, `test_wdg_missed_service_yes`

- `WDG_006` -- `si32_wdg_prescaler_f` SHALL compute a hardware timer reload value and prescaler divider from timing parameters; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer, `SI32_ERROR_INVALID_ARGUMENT` for non-positive inputs, and `SI32_ERROR_OUT_OF_RANGE` when the computed reload exceeds max_reload.
  - `test_watchdog_prescaler_neg_timeout`, `test_wdg_edge_paths`, `test_wdg_prescaler_bad_params`
  - `test_wdg_prescaler_null`, `test_wdg_prescaler_null_bv2`, `test_wdg_prescaler_null_prescaler`
  - `test_wdg_prescaler_null_reload`, `test_wdg_prescaler_zero_timeout`
  - `test_wdg_service_count_multi`, `test_wdg_window_close_basic`, `test_wdg_window_close_null`

- `WDG_007` -- `si32_wdg_token_f` SHALL generate a challenge-response token deterministically from a seed; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_wdg_double_service_no`, `test_wdg_double_service_yes`, `test_wdg_service_count_multi`
  - `test_wdg_token_null`, `test_wdg_token_roundtrip`

- `WDG_008` -- `si32_wdg_token_ok_f` SHALL return `SI32_TRUE` if the supplied token matches the expected response, `SI32_FALSE` otherwise.
  - `test_watchdog_prescaler_neg_timeout`, `test_wdg_double_service_no`, `test_wdg_token_null`
  - `test_wdg_token_roundtrip`

- `WDG_009` -- `si32_wdg_miss_step_f` SHALL advance the missed-service counter by one step; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_wdg_miss_step_basic`, `test_wdg_miss_step_null`, `test_wdg_recovery_timeout_basic`
  - `test_wdg_recovery_timeout_null`, `test_wdg_service_count_multi`, `test_wdg_service_count_null`
  - `test_wdg_service_count_step_basic`

- `WDG_010` -- `si32_wdg_expiry_margin_f` SHALL compute the remaining ticks before watchdog expiry; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_wdg_expiry_margin_null`, `test_wdg_reset_cause_valid_no`, `test_wdg_reset_cause_valid_yes`
  - `test_wdg_service_count_multi`, `test_wdg_service_count_null`

- `WDG_011` -- `si32_wdg_jitter_ok_f` SHALL return `SI32_TRUE` if the service jitter is within the allowed jitter bound, `SI32_FALSE` otherwise.
  - `test_wdg_jitter_ok_yes`, `test_wdg_service_count_multi`, `test_wdg_token_roundtrip`
  - `test_wdg_token_wrong`

- `WDG_012` -- `si32_wdg_reset_cause_valid_f` SHALL return `SI32_TRUE` if all bits in cause_mask are covered by expected_causes, `SI32_FALSE` otherwise.
  - `test_wdg_jitter_ok_no`, `test_wdg_jitter_ok_yes`, `test_wdg_prescaler_zero_max_reload`
  - `test_wdg_prescaler_zero_timeout`, `test_wdg_reset_cause_valid_yes`

- `WDG_013` -- `si32_wdg_service_count_step_f` SHALL increment the service counter by one; SHALL return `SI32_ERROR_NULL_POINTER` for NULL output pointer.
  - `test_wdg_miss_step_basic`, `test_wdg_miss_step_multi`, `test_wdg_miss_step_null`
  - `test_wdg_recovery_timeout_basic`, `test_wdg_service_count_multi`, `test_wdg_service_count_null`

- `WDG_014` -- `si32_wdg_recovery_timeout_f` SHALL compute a back-off timeout from a base timeout and retry count; SHALL return `SI32_ERROR_INVALID_ARGUMENT` when `reset_count < 0`, `base_timeout <= 0`, or `max_timeout < base_timeout`.
  - `test_watchdog_prescaler_neg_timeout`, `test_wdg_prescaler_basic`, `test_wdg_prescaler_null`
  - `test_wdg_recovery_timeout_null`, `test_wdg_service_count_multi`

## MC/DC Coverage Strategy

### Decision Patterns and Required Test Vectors

| Pattern | Conditions | Min Vectors | Example |
| ------- | ---------- | ----------- | ------- |
| `if (ptr == NULL)` | 1 | 2 | ptr=NULL, ptr=valid |
| `if ((a == NULL) \|\| (b == NULL))` | 2 | 3 | a=NULL/b!=NULL, a!=NULL/b=NULL, both!=NULL |
| `if ((wide > MAX) \|\| (wide < MIN))` | 2 | 3 | pos overflow, neg overflow, no overflow |
| `if ((b == 0) \|\| ((a == MIN) && (b == -1)))` | 3 | 4 | b=0, a=MIN&b=-1, a=MIN&b!=-1, a!=MIN |

### MC/DC Verification Method

MC/DC independence is verified via:

1. gcovr `--decisions` flag (measures decision coverage)
2. Manual test vector documentation in test file headers
3. Each compound condition has explicit tests exercising each sub-condition independently

---

**Total:** 75 modules, 6563 test functions traced.
