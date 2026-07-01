// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_power.h
 * @brief Power management: battery SOC estimation, voltage scaling, and load balancing.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Battery and power-supply management arithmetic for embedded energy
 * systems and automotive BMS applications.  This header provides
 * operations to:
 *
 *  - step a coulomb-counting state-of-charge (SOC) estimator;
 *  - compute resistive voltage-divider outputs;
 *  - distribute load current across parallel supplies;
 *  - compute buck and boost converter duty cycles;
 *  - track remaining thermal budget in an overload scenario;
 *  - compute instantaneous power dissipation (I^2 * R);
 *  - estimate Peukert-adjusted remaining capacity;
 *  - accumulate charge in coulomb (A * tick) increments;
 *  - compute efficiency in Q16 from input/output measurements;
 *  - derive temperature-dependent derating factors.
 *
 * All quantities are plain integers in caller-defined units (mV, mA,
 * mAh, ticks); widening prevents intermediate overflow.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_POWER_H
#define SI32_POWER_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup power Power Budget and Battery Management
 *  @brief Integer-safe charge accumulation, state-of-charge estimation,
 *         energy metering, power budget management, and cell monitoring
 *         primitives for space subsystem power budgets, automotive BMS
 *         (ISO 26262), and railway energy metering.
 *
 *  @par Unit conventions
 *  - Charge accumulation: milliampere-hours (muAh) via mA * ms / 3600000.
 *  - Energy accumulation: microjoules (muJ) via mW * ms.
 *  - Voltage: millivolts (mV).
 *  - Power: milliwatts (mW) or microwatts (muW) depending on the function.
 *  - Temperature: milli-degrees Celsius (mdegC).
 *  All arithmetic uses 64-bit intermediates where overflow is possible.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_embedded.h
 *  @see si32_supervision.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                 | Effect                              | Detection                        | Mitigation                       |
 *  |------------------------------|-------------------------------------|----------------------------------|----------------------------------|
 *  | Coulomb counter overflow     | SOC exceeds 100% or goes negative   | Saturation at 0% and 100% bounds | Clamp accumulator at limits      |
 *  | Voltage scaling divisor zero | Division by zero                    | Divisor check at entry           | Return SI32_ERROR_DIVIDE_BY_ZERO |
 *  | NULL pointer passed          | No power result computed            | NULL check at entry              | Return SI32_ERROR_NULL_POINTER   |
 *  | Load-balance rounding error  | One channel slightly over-allocated | Total allocation cross-check     | Sum-of-parts == whole assertion  |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Integer width: CHAR_BIT == 8.
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Accumulate charge from a current sample over a time interval.
 *
 * Computes delta_uah = (current_ma * dt_ms) / 3600 using a 64-bit
 * intermediate and adds it to @p charge_uah with checked addition.
 *
 * @param[in]  charge_uah  Current accumulated charge in muAh.
 * @param[in]  current_ma  Current in milliamperes (signed; negative = discharge).
 * @param[in]  dt_ms       Time interval in milliseconds (must be > 0).
 * @param[out] result      Pointer to store the updated charge in muAh.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_001}
 */
si32_error_t si32_pwr_coulomb_step_f(const si32_t charge_uah, const si32_t current_ma, const si32_t dt_ms,
                                     si32_t* const result);

/**
 * @brief Compute battery state-of-charge in per-mille (0-1000).
 *
 * result = (charge_uah * 1000) / capacity_uah, clamped to [0, 1000].
 *
 * @param[in]  charge_uah    Current charge in muAh.
 * @param[in]  capacity_uah  Nominal full capacity in muAh (must be > 0).
 * @param[out] result        Pointer to store the SOC in per-mille [0, 1000].
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre capacity_uah > 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_002}
 */
si32_error_t si32_pwr_soc_permille_f(const si32_t charge_uah, const si32_t capacity_uah, si32_t* const result);

/**
 * @brief Check whether a cell voltage is within the safe operating window.
 *
 * Returns SI32_TRUE when min_mv <= voltage_mv <= max_mv.
 *
 * @param[in] mv      Cell voltage in millivolts.
 * @param[in] min_mv  Minimum safe voltage in mV (under-voltage threshold).
 * @param[in] max_mv  Maximum safe voltage in mV (over-voltage threshold).
 * @return SI32_TRUE if min_mv <= mv <= max_mv, SI32_FALSE otherwise.
 * @req{PWR_003}
 */
SI32_ATTR_CONST si32_bool_t si32_pwr_cell_voltage_ok_f(const si32_t mv, const si32_t min_mv, const si32_t max_mv);

/**
 * @brief Consume from a power budget; clamps to zero on underflow.
 *
 * Subtracts @p cost_uw from @p budget_uw and writes the result.
 * If cost_uw exceeds budget_uw, the result is clamped to zero.
 *
 * @param[in]  budget_uw  Current remaining budget in muW.
 * @param[in]  cost_uw    Energy cost to deduct in muW (must be >= 0).
 * @param[out] result     Pointer to store the updated budget in muW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_004}
 */
si32_error_t si32_pwr_budget_consume_f(const si32_t budget_uw, const si32_t cost_uw, si32_t* const result);

/**
 * @brief Replenish a power budget up to a fixed capacity.
 *
 * Adds @p refill_uw to @p budget_uw, clamped to @p cap_uw.
 *
 * @param[in]  budget_uw  Current remaining budget in muW.
 * @param[in]  refill_uw  Amount to add in muW (must be >= 0).
 * @param[in]  cap_uw     Maximum budget capacity in muW (must be > 0).
 * @param[out] result     Pointer to store the updated budget in muW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre cap_uw > 0 AND refill_uw >= 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (refill_uw < 0 or cap_uw <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_005}
 */
si32_error_t si32_pwr_budget_replenish_f(const si32_t budget_uw, const si32_t refill_uw, const si32_t cap_uw,
                                         si32_t* const result);

/**
 * @brief Accumulate energy from a power reading over a time interval.
 *
 * Computes delta_uj = power_mw * dt_ms using a 64-bit intermediate and
 * adds it to @p energy_uj with checked addition.
 *
 * @param[in]  energy_uj   Current accumulated energy in muJ.
 * @param[in]  power_mw    Instantaneous power in milliwatts (must be >= 0).
 * @param[in]  dt_ms       Time interval in milliseconds (must be > 0).
 * @param[out] result      Pointer to store the updated energy in muJ.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_006}
 */
si32_error_t si32_pwr_energy_step_f(const si32_t energy_uj, const si32_t power_mw, const si32_t dt_ms,
                                    si32_t* const result);

/**
 * @brief Compute a temperature-derated capacity.
 *
 * capacity_derated = capacity - |temp_mc - ref_temp_mc| * derate_q16 / 65536
 *
 * Models a linear capacity reduction with temperature deviation.  The result
 * is clamped to [0, capacity].
 *
 * @param[in]  capacity     Nominal full capacity (same units as result).
 * @param[in]  temp_mc      Current temperature in milli-degC.
 * @param[in]  ref_temp_mc  Reference (nominal) temperature in milli-degC.
 * @param[in]  derate_q16   Capacity loss per milli-degC deviation in Q16 (>= 0).
 * @param[out] result       Pointer to store the derated capacity.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_007}
 */
si32_error_t si32_pwr_thermal_derate_f(const si32_t capacity, const si32_t temp_mc, const si32_t ref_temp_mc,
                                       const si32_t derate_q16, si32_t* const result);

/**
 * @brief Check whether an inrush current event is within the allowed duration.
 *
 * An inrush event is acceptable if current_ma <= limit_ma, OR if current_ma
 * exceeds limit_ma but the duration_ms is still within max_ms.
 *
 * @param[in] current_ma   Measured current in milliamperes.
 * @param[in] limit_ma     Continuous current limit in milliamperes.
 * @param[in] duration_ms  How long the overcurrent condition has persisted in ms.
 * @param[in] max_ms       Maximum allowed overcurrent duration in ms.
 * @return SI32_TRUE if current_ma <= limit_ma, or if current_ma > limit_ma but
 *         duration_ms <= max_ms (inrush tolerance); SI32_FALSE if current_ma
 *         exceeds limit_ma AND duration_ms > max_ms (inrush limit violated —
 *         protective action required).
 * @req{PWR_008}
 */
SI32_ATTR_CONST si32_bool_t si32_pwr_inrush_ok_f(const si32_t current_ma, const si32_t limit_ma,
                                                 const si32_t duration_ms, const si32_t max_ms);

/**
 * @brief Compute power in milliwatts from voltage (mV) and current (mA).
 *
 * result = (voltage_mv * current_ma) / 1000, using a 64-bit intermediate.
 *
 * @param[in]  voltage_mv  Voltage in millivolts.
 * @param[in]  current_ma  Current in milliamperes.
 * @param[out] result      Pointer to store the power in milliwatts.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_009}
 */
si32_error_t si32_pwr_vi_to_mw_f(const si32_t voltage_mv, const si32_t current_ma, si32_t* const result);

/**
 * @brief Test whether all cell voltages in a pack lie within a balanced range.
 *
 * Checks that the difference between the maximum and minimum cell voltage
 * does not exceed @p max_deviation_mv.  Cells outside this band indicate
 * an imbalanced pack requiring BMS intervention.
 *
 * @param[in] voltages        Array of cell voltages in millivolts (count elements).
 * @param[in] count           Number of cells (must be > 0).
 * @param[in] max_deviation_mv Maximum allowed spread between highest and lowest cell voltage in millivolts (must be >=
 * 0).
 * @return SI32_TRUE if all cells are within balance tolerance, SI32_FALSE otherwise.
 *         Returns SI32_FALSE defensively when voltages is NULL or count <= 0.
 * @note Complexity: O(count) where count is the number of cells.
 * @req{PWR_010}
 */
SI32_ATTR_PURE si32_bool_t si32_pwr_cell_balance_ok_f(const si32_t* const voltages, const si32_t count,
                                                      const si32_t max_deviation_mv);

/**
 * @brief Validate a pack temperature reading within safe operating limits.
 *
 * @param[in] temp_x10  Pack temperature in units of 0.1 degC (e.g. 250 = 25.0 degC).
 * @param[in] min_x10   Minimum safe temperature in 0.1 degC (e.g. -100 = -10.0 degC).
 * @param[in] max_x10   Maximum safe temperature in 0.1 degC (e.g. 600 = 60.0 degC).
 * @return SI32_TRUE if min_x10 <= temp_x10 <= max_x10, SI32_FALSE otherwise.
 * @req{PWR_011}
 */
SI32_ATTR_CONST si32_bool_t si32_pwr_pack_temperature_ok_f(const si32_t temp_x10, const si32_t min_x10,
                                                           const si32_t max_x10);

/**
 * @brief Estimate State of Health (SoH) as permille of rated capacity.
 *
 * Returns 1000 * @p measured_mah / @p rated_mah, clamped to [0, 1000].
 * A value of 1000 indicates full rated capacity; values below 800 typically
 * indicate end-of-life.
 *
 * @param[in]  measured_mah  Measured usable capacity in mAh (must be >= 0).
 * @param[in]  rated_mah     Nominal rated capacity in mAh (must be > 0).
 * @param[out] result        Pointer to store SoH in permille [0, 1000].
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre rated_mah > 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_012}
 */
si32_error_t si32_pwr_soh_estimate_f(const si32_t measured_mah, const si32_t rated_mah, si32_t* const result);

/**
 * @brief Classify State of Charge (SoC) as NORMAL, WARNING, or CRITICAL.
 *
 * Returns:
 *   - 0 (NORMAL)   when soc_permille > warn_threshold
 *   - 1 (WARNING)  when soc_permille > crit_threshold and <= warn_threshold
 *   - 2 (CRITICAL) when soc_permille <= crit_threshold
 *
 * @param[in]  soc_permille    Current SoC in permille [0, 1000].
 * @param[in]  warn_threshold  Permille below which a warning is issued.
 * @param[in]  crit_threshold  Permille below which a critical alert is issued
 *                             (must be < warn_threshold).
 * @param[out] result          Pointer to store the classification (0, 1, or 2).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_013}
 */
si32_error_t si32_pwr_low_soc_warning_f(const si32_t soc_permille, const si32_t warn_threshold,
                                        const si32_t crit_threshold, si32_t* const result);

/**
 * @brief Delayed low-voltage cutoff with hysteresis counter.
 *
 * Increments @p *counter when @p voltage_mv <= @p cutoff_mv, resets to
 * zero when the voltage is above.  Sets @p *tripped to SI32_TRUE when
 * @p *counter reaches @p hysteresis_ticks, implementing a hold-off timer
 * that prevents rapid relay cycling on a battery with high internal resistance.
 *
 * @param[in]     voltage_mv        Current battery voltage in millivolts.
 * @param[in]     cutoff_mv         Low-voltage cutoff threshold in millivolts.
 * @param[in,out] counter           Consecutive below-threshold tick counter.
 * @param[in]     hysteresis_ticks  Ticks required to confirm cutoff (must be > 0).
 * @param[out]    tripped           Set to SI32_TRUE when cutoff condition confirmed.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWR_014}
 */
si32_error_t si32_pwr_cutoff_holdoff_f(const si32_t voltage_mv, const si32_t cutoff_mv, si32_t* const counter,
                                       const si32_t hysteresis_ticks, si32_bool_t* const tripped);

/** @} */

#endif /* SI32_POWER_H */
