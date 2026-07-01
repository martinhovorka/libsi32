// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_schedule.h
 * @brief Task scheduling helpers: rate-monotonic slots, jitter measurement, and deadline checks.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Static cyclic-executive and rate-monotonic scheduling helpers for
 * hard-real-time task dispatch.  This header provides operations to:
 *
 *  - assign time slots based on period and offset;
 *  - measure worst-case jitter from expected activation times;
 *  - check whether a task has met or missed its deadline;
 *  - align task phase to a base period;
 *  - compute effective phase offsets for task groups;
 *  - assign rate-monotonic priorities from periods;
 *  - step hyperperiod counters for table-driven schedulers;
 *  - accumulate per-task execution times;
 *  - detect scheduling overruns;
 *  - compute remaining idle time in a frame.
 *
 * All functions are single-step and stateless; the caller manages
 * tick counters, slot tables, and execution budgets.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_SCHEDULE_H
#define SI32_SCHEDULE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup schedule Scheduling, Jitter, and Budget Helpers
 *  @brief Wrap-safe deadline, period, jitter, freshness, and CPU-budget helpers
 *         for deterministic cyclic and time-triggered systems.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_supervision.h
 *  @see si32_time.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode             | Effect                  | Detection                           | Mitigation                         |
 *  |--------------------------|-------------------------|-------------------------------------|------------------------------------|
 *  | Deadline miss undetected | Late execution accepted | Margin computation returns negative | Overrun counter + trip             |
 *  | Clock wrap-around        | Incorrect elapsed time  | Unsigned subtraction handles wrap   | Document wrap semantics            |
 *  | Hyperperiod overflow     | Cannot compute LCM      | Overflow detection                  | Return SI32_ERROR_OVERFLOW         |
 *  | NULL pointer passed      | No schedule computed    | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER     |
 *  | Invalid argument passed  | Operation not performed | Argument validation at entry        | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | Domain violation         | Operation not performed | Precondition check at entry         | Return SI32_ERROR_DOMAIN           |
 *  | Index out of range       | Operation not performed | Bounds check at entry               | Return SI32_ERROR_OUT_OF_RANGE     |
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
 * @brief Compute the signed deadline margin relative to @p now.
 *
 * Computes the signed difference deadline - now.
 *
 * @param[in]  now       Current tick/time.
 * @param[in]  deadline  Target deadline tick/time.
 * @param[out] result    Pointer to store deadline - now.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_001}
 */
si32_error_t si32_sch_deadline_margin_f(const si32_t now, const si32_t deadline, si32_t* const result);

/**
 * @brief Compute jitter as actual period minus nominal period.
 *
 * Computes the signed jitter as actual_delta - nominal_period.
 *
 * @param[in]  actual_delta    Measured inter-release or inter-arrival time.
 * @param[in]  nominal_period  Expected nominal period.
 * @param[out] result          Pointer to store the signed jitter.
 * @note Positive jitter indicates slower-than-nominal delivery.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_002}
 */
si32_error_t si32_sch_jitter_from_period_f(const si32_t actual_delta, const si32_t nominal_period,
                                           si32_t* const result);

/**
 * @brief Update running minimum and maximum jitter bounds.
 *
 * Updates min_jitter and max_jitter in place with a new jitter sample.
 *
 * @param[in]     jitter      New jitter sample.
 * @param[in,out] min_jitter  Pointer to running minimum jitter.
 * @param[in,out] max_jitter  Pointer to running maximum jitter.
 * @pre Both min_jitter and max_jitter must be pre-initialized.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_003}
 */
si32_error_t si32_sch_jitter_bounds_step_f(const si32_t jitter, si32_t* const min_jitter, si32_t* const max_jitter);

/**
 * @brief Compute the next release time from release, period, and phase.
 *
 * Computes release_time + period + phase with overflow detection.
 *
 * @param[in]  release_time  Previous or base release time.
 * @param[in]  period        Release period (must be > 0).
 * @param[in]  phase         Additional phase offset.
 * @param[out] result        Pointer to store the next release time.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_004}
 */
si32_error_t si32_sch_release_time_next_f(const si32_t release_time, const si32_t period, const si32_t phase,
                                          si32_t* const result);

/**
 * @brief Compute the current slot index of a repeating slot table.
 *
 * Computes ((now - epoch) / slot_period) % slot_count.
 *
 * @param[in]  now         Current time.
 * @param[in]  epoch       Slot-table epoch.
 * @param[in]  slot_period Period of one slot (must be > 0).
 * @param[in]  slot_count  Number of slots in the cycle (must be > 0).
 * @param[out] result      Pointer to store the slot index in [0, slot_count).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_005}
 */
si32_error_t si32_sch_slot_index_f(const si32_t now, const si32_t epoch, const si32_t slot_period,
                                   const si32_t slot_count, si32_t* const result);

/**
 * @brief Consume execution budget; clamps to zero on underflow.
 *
 * Subtracts cost from remaining_budget if budget >= cost; otherwise
 * writes 0 to result.  Returns SI32_ERROR_DOMAIN if cost < 0.
 *
 * @param[in]  remaining_budget  Current remaining budget.
 * @param[in]  cost              Execution cost to consume (must be >= 0).
 * @param[out] result            Pointer to store the remaining budget after consume.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_006}
 */
si32_error_t si32_sch_budget_consume_f(const si32_t remaining_budget, const si32_t cost, si32_t* const result);

/**
 * @brief Replenish execution budget up to a fixed capacity.
 *
 * Clamps remaining_budget + refill to capacity.
 *
 * @param[in]  remaining_budget  Current remaining budget.
 * @param[in]  refill            Budget replenishment amount.
 * @param[in]  capacity          Maximum budget capacity.
 * @param[out] result            Pointer to store the replenished budget.
 * @warning Excess over capacity is discarded.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_007}
 */
si32_error_t si32_sch_budget_replenish_f(const si32_t remaining_budget, const si32_t refill, const si32_t capacity,
                                         si32_t* const result);

/**
 * @brief Compute the non-negative age of information as max(0, now - sample_time).
 *
 * If now < sample_time, *result is set to 0; otherwise *result is set to now - sample_time.
 *
 * @param[in]  now         Current timestamp.
 * @param[in]  sample_time Timestamp of the newest available sample.
 * @param[out] result      Pointer to store the age of information.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_008}
 */
si32_error_t si32_sch_age_of_information_f(const si32_t now, const si32_t sample_time, si32_t* const result);

/**
 * @brief Test whether a timestamp is still fresh relative to @p now.
 *
 * Returns SI32_TRUE when (now - sample_time) <= max_age.
 *
 * @param[in] now         Current timestamp.
 * @param[in] sample_time Timestamp of the sample.
 * @param[in] max_age     Maximum acceptable age.
 * @return SI32_TRUE if the sample is fresh, SI32_FALSE otherwise.
 * @req{SCH_009}
 */
SI32_ATTR_CONST si32_bool_t si32_sch_timestamp_fresh_f(const si32_t now, const si32_t sample_time,
                                                       const si32_t max_age);

/**
 * @brief Compute the hyperperiod (LCM) of a period table.
 *
 * Computes the least common multiple using lcm(a,b) = |a*b|/gcd(a,b). Overflow
 * is possible since the LCM can be large even for moderate inputs.
 *
 * @param[in]  periods  Array of positive periods.
 * @param[in]  count    Number of periods.
 * @param[out] result   Pointer to store the hyperperiod.
 * @pre count >= 1 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_OVERFLOW, SI32_ERROR_DOMAIN.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_010}
 */
si32_error_t si32_sch_hyperperiod_lcm_f(const si32_t* const periods, const si32_t count, si32_t* const result);

/**
 * @brief Count how many periodic deadlines have been missed by @p now.
 *
 * Computes (now - last_trigger) / period via integer division.
 *
 * @param[in]  now             Current timestamp.
 * @param[in]  last_trigger    Last time the deadline was triggered.
 * @param[in]  period          Period between deadlines (must be > 0).
 * @param[out] result          Pointer to store the miss count.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @note Returns 0 if now < last_trigger.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_011}
 */
si32_error_t si32_sch_period_miss_count_f(const si32_t now, const si32_t last_trigger, const si32_t period,
                                          si32_t* const result);

/**
 * @brief Compute an exponentially increasing backoff delay capped at @p cap_delay.
 *
 * Computes base_delay * 2^exponent, capped at cap_delay. Used for
 * exponential backoff strategies in retry logic.
 *
 * @param[in]  base_delay  Base delay before exponentiation.
 * @param[in]  exponent    Base-2 exponent (must be non-negative).
 * @param[in]  cap_delay   Maximum allowed delay.
 * @param[out] result      Pointer to store the backoff delay.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_012}
 */
si32_error_t si32_sch_backoff_exp2_f(const si32_t base_delay, const si32_t exponent, const si32_t cap_delay,
                                     si32_t* const result);

/**
 * @brief Compute signed phase error on a modular period.
 *
 * Computes (now % period) - phase.
 *
 * @param[in]  now      Current timestamp.
 * @param[in]  phase    Reference phase inside the period.
 * @param[in]  period   Period modulus (must be > 0).
 * @param[out] result   Pointer to store the signed phase error.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_013}
 */
si32_error_t si32_sch_phase_error_mod_f(const si32_t now, const si32_t phase, const si32_t period,
                                        si32_t* const result);

/**
 * @brief Compute scheduling slack as finish_by - now - worst_case_cost.
 *
 * Computes finish_by - now - worst_case_cost.
 *
 * @param[in]  now              Current timestamp.
 * @param[in]  finish_by        Required completion deadline.
 * @param[in]  worst_case_cost  Worst-case remaining cost.
 * @param[out] result           Pointer to store slack (can be negative).
 * @note Result can be negative, indicating insufficient slack.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_014}
 */
si32_error_t si32_sch_schedule_slack_f(const si32_t now, const si32_t finish_by, const si32_t worst_case_cost,
                                       si32_t* const result);

/**
 * @brief Map a real-time tick to a Time-Division Multiplexing (TDM) slot.
 *
 * Computes the slot index for a given tick in a TDM frame:
 *   slot = (tick / slot_duration) mod num_slots
 *
 * @param[in]  tick           Current tick counter.
 * @param[in]  num_slots      Number of slots per frame (must be > 0).
 * @param[in]  slot_duration  Duration of one slot in ticks (must be > 0).
 * @param[out] result         Pointer to store the slot index in [0, num_slots).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (num_slots or slot_duration <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_015}
 */
si32_error_t si32_sch_tdm_slot_f(const si32_t tick, const si32_t num_slots, const si32_t slot_duration,
                                 si32_t* const result);

/**
 * @brief Sum N task utilizations in Q16 with overflow detection.
 *
 * Accumulates @p count utilization fractions (each in Q16, 65536 = 100%)
 * and returns the total.  Returns SI32_ERROR_OVERFLOW when the total
 * utilization exceeds 100% (65536 Q16), or when the running sum underflows
 * INT32_MIN.
 *
 * @param[in]  util_q16  Array of Q16 utilization fractions.
 * @param[in]  count     Number of tasks (must be > 0).
 * @param[out] result    Pointer to store the total utilization in Q16.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_OVERFLOW.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_016}
 */
si32_error_t si32_sch_utilization_sum_q16_f(const si32_t* const util_q16, const si32_t count, si32_t* const result);

/**
 * @brief Count consecutive deadline overruns and assert a flag at threshold.
 *
 * Increments @p overrun_count when @p overran is SI32_TRUE; resets to 0
 * otherwise.  Sets @p tripped to SI32_TRUE when the counter reaches
 * @p threshold.  Supports both burst-overrun detection and cumulative
 * monitoring depending on reset policy.
 *
 * @param[in,out] overrun_count  Pointer to the consecutive overrun counter.
 * @param[in]     overran        SI32_TRUE if the last invocation overran its deadline.
 * @param[in]     threshold      Consecutive overruns required to trip (must be > 0).
 * @param[out]    tripped        Pointer to set SI32_TRUE when threshold is reached.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (threshold <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_017}
 */
si32_error_t si32_sch_overrun_step_f(si32_t* const overrun_count, const si32_bool_t overran, const si32_t threshold,
                                     si32_bool_t* const tripped);

/**
 * @brief Select the index of the task with the earliest absolute deadline.
 *
 * Implements the comparison kernel of the Earliest-Deadline-First (EDF)
 * scheduling algorithm over an array of absolute deadlines.  Ties are broken
 * in favour of the lower index.
 *
 * @param[in]  deadlines  Array of absolute deadline ticks.
 * @param[in]  count      Number of tasks (must be > 0).
 * @param[out] result     Pointer to store the index of the earliest deadline.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SCH_018}
 */
si32_error_t si32_sch_earliest_deadline_f(const si32_t* const deadlines, const si32_t count, si32_t* const result);

/** @} */

#endif /* SI32_SCHEDULE_H */
