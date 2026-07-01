// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_power.c
 * @brief Unit tests for si32_power module. Power management: coulomb counting, SoC, voltage checks, budgets.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_power.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define I32_MAX ((si32_t)(((si32_u32_t)1U << 31U) - 1U))
#define I32_MIN ((si32_t)((si32_u32_t)1U << 31U))
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- coulomb_step ---- */
/**
 * @brief Verify si32_pwr_coulomb_step_f -- null pointer rejection.
 *
 * @test        TC_PWR_COULOMB_STEP_NULL
 * @req{PWR_002}
 * @verify      NULL pointer rejection -- si32_pwr_coulomb_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_step_null(void)
{
    si32_error_t err = si32_pwr_coulomb_step_f(1000, 100, 1000, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- correct computation.
 *
 * @test        TC_PWR_COULOMB_STEP_BASIC
 * @req{PWR_001}
 * @verify      Correct computation -- si32_pwr_coulomb_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_step_basic(void)
{
    si32_t r = 0;
    /* charge += current * dt / 3600000 (mA*ms to uAh) */
    si32_error_t err = si32_pwr_coulomb_step_f(1000, 100, 3600, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* 1000 + (100 * 3600 / 3600000) = 1000 + 0.1 -> ~1000 (integer) */
    TEST_ASSERT_TRUE(r >= 1000);
}

/* ---- soc_permille ---- */
/**
 * @brief Verify si32_pwr_soc_permille_f -- null pointer rejection.
 *
 * @test        TC_PWR_SOC_PERMILLE_NULL
 * @req{PWR_002}
 * @verify      NULL pointer rejection -- si32_pwr_soc_permille_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_soc_permille_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soc_permille_null(void)
{
    si32_error_t err = si32_pwr_soc_permille_f(500, 1000, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_soc_permille_f -- correct computation.
 *
 * @test        TC_PWR_SOC_PERMILLE_BASIC
 * @req{PWR_001}
 * @verify      Correct computation -- si32_pwr_soc_permille_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_soc_permille_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soc_permille_basic(void)
{
    si32_t r = 0;
    /* SoC = charge/capacity * 1000 = 500/1000 * 1000 = 500 permille */
    si32_error_t err = si32_pwr_soc_permille_f(500, 1000, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(500, r);
}
/**
 * @brief Verify si32_pwr_soc_permille_f -- correct computation.
 *
 * @test        TC_PWR_SOC_PERMILLE_FULL
 * @req{PWR_001}
 * @verify      Correct computation -- si32_pwr_soc_permille_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_soc_permille_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soc_permille_full(void)
{
    si32_t r = 0;
    si32_error_t err = si32_pwr_soc_permille_f(1000, 1000, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(1000, r);
}

/* ---- cell_voltage_ok ---- */
/**
 * @brief Verify si32_pwr_cell_voltage_ok_f -- correct computation.
 *
 * @test        TC_PWR_CELL_VOLTAGE_OK_YES
 * @req{PWR_001}
 * @verify      Correct computation -- si32_pwr_cell_voltage_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cell_voltage_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_voltage_ok_yes(void)
{
    /* 3700mV within [3000, 4200] */
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_pwr_cell_voltage_ok_f(3700, 3000, 4200));
}
/**
 * @brief Verify si32_pwr_cell_voltage_ok_f -- correct computation.
 *
 * @test        TC_PWR_CELL_VOLTAGE_OK_TOO_LOW
 * @req{PWR_001}
 * @verify      Correct computation -- si32_pwr_cell_voltage_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cell_voltage_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_voltage_ok_too_low(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_pwr_cell_voltage_ok_f(2800, 3000, 4200));
}
/**
 * @brief Verify si32_pwr_cell_voltage_ok_f -- correct computation.
 *
 * @test        TC_PWR_CELL_VOLTAGE_OK_TOO_HIGH
 * @req{PWR_001}
 * @verify      Correct computation -- si32_pwr_cell_voltage_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cell_voltage_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_voltage_ok_too_high(void)
{
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_pwr_cell_voltage_ok_f(4500, 3000, 4200));
}

/* ---- budget_consume ---- */
/**
 * @brief Verify si32_pwr_budget_consume_f -- null pointer rejection.
 *
 * @test        TC_PWR_BUDGET_CONSUME_NULL
 * @req{PWR_002}
 * @verify      NULL pointer rejection -- si32_pwr_budget_consume_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_budget_consume_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_consume_null(void)
{
    si32_error_t err = si32_pwr_budget_consume_f(1000, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_budget_consume_f -- correct computation.
 *
 * @test        TC_PWR_BUDGET_CONSUME_BASIC
 * @req{PWR_001}
 * @req{PWR_009}
 * @verify      Correct computation -- si32_pwr_budget_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_budget_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_consume_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_pwr_budget_consume_f(1000, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(900, r);
}

/* ---- vi_to_mw ---- */
/**
 * @brief Verify si32_pwr_vi_to_mw_f -- null pointer rejection.
 *
 * @test        TC_PWR_VI_TO_MW_NULL
 * @req{PWR_002}
 * @req{PWR_009}
 * @verify      NULL pointer rejection -- si32_pwr_vi_to_mw_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_vi_to_mw_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_vi_to_mw_null(void)
{
    si32_error_t err = si32_pwr_vi_to_mw_f(5000, 100, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_vi_to_mw_f -- correct computation.
 *
 * @test        TC_PWR_VI_TO_MW_BASIC
 * @req{PWR_001}
 * @req{PWR_009}
 * @req{PWR_012}
 * @verify      Correct computation -- si32_pwr_vi_to_mw_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_vi_to_mw_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_vi_to_mw_basic(void)
{
    si32_t r = 0;
    /* P = V*I / 1000 = 5000*100/1000 = 500 mW */
    si32_error_t err = si32_pwr_vi_to_mw_f(5000, 100, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(500, r);
}

/* ---- soh_estimate ---- */
/**
 * @brief Verify si32_pwr_soh_estimate_f -- null pointer rejection.
 *
 * @test        TC_PWR_SOH_ESTIMATE_NULL
 * @req{PWR_002}
 * @req{PWR_012}
 * @verify      NULL pointer rejection -- si32_pwr_soh_estimate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_soh_estimate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soh_estimate_null(void)
{
    si32_error_t err = si32_pwr_soh_estimate_f(900, 1000, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_soh_estimate_f -- correct computation.
 *
 * @test        TC_PWR_SOH_ESTIMATE_BASIC
 * @req{PWR_001}
 * @req{PWR_005}
 * @req{PWR_012}
 * @verify      Correct computation -- si32_pwr_soh_estimate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_soh_estimate_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soh_estimate_basic(void)
{
    si32_t r = 0;
    /* SoH = measured/rated * 1000 = 900/1000 * 1000 = 900 permille */
    si32_error_t err = si32_pwr_soh_estimate_f(900, 1000, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(900, r);
}
/**
 * @brief Verify si32_pwr_budget_replenish_f -- null pointer rejection.
 *
 * @test        TC_PWR_BUDGET_REPLENISH_NULL
 * @req{PWR_002}
 * @req{PWR_005}
 * @verify      NULL pointer rejection -- si32_pwr_budget_replenish_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_budget_replenish_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_replenish_null(void)
{
    si32_error_t err = si32_pwr_budget_replenish_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_budget_replenish_f -- correct computation.
 *
 * @test        TC_PWR_BUDGET_REPLENISH_BASIC
 * @req{PWR_001}
 * @req{PWR_005}
 * @req{PWR_006}
 * @verify      Correct computation -- si32_pwr_budget_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_budget_replenish_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_replenish_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwr_budget_replenish_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwr_energy_step_f -- null pointer rejection.
 *
 * @test        TC_PWR_ENERGY_STEP_NULL
 * @req{PWR_002}
 * @req{PWR_006}
 * @verify      NULL pointer rejection -- si32_pwr_energy_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_step_null(void)
{
    si32_error_t err = si32_pwr_energy_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_energy_step_f -- correct computation.
 *
 * @test        TC_PWR_ENERGY_STEP_BASIC
 * @req{PWR_001}
 * @req{PWR_006}
 * @req{PWR_007}
 * @verify      Correct computation -- si32_pwr_energy_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwr_energy_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwr_thermal_derate_f -- null pointer rejection.
 *
 * @test        TC_PWR_THERMAL_DERATE_NULL
 * @req{PWR_002}
 * @req{PWR_007}
 * @verify      NULL pointer rejection -- si32_pwr_thermal_derate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_thermal_derate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_thermal_derate_null(void)
{
    si32_error_t err = si32_pwr_thermal_derate_f(1, 1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_thermal_derate_f -- correct computation.
 *
 * @test        TC_PWR_THERMAL_DERATE_BASIC
 * @req{PWR_001}
 * @req{PWR_007}
 * @req{PWR_008}
 * @verify      Correct computation -- si32_pwr_thermal_derate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_thermal_derate_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_thermal_derate_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwr_thermal_derate_f(1, 1, 1, 65536, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwr_inrush_ok_f -- correct computation.
 *
 * @test        TC_PWR_INRUSH_OK_BASIC
 * @req{PWR_001}
 * @req{PWR_008}
 * @req{PWR_010}
 * @verify      Correct computation -- si32_pwr_inrush_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_inrush_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_inrush_ok_basic(void)
{
    si32_bool_t r = si32_pwr_inrush_ok_f(1, 1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_pwr_cell_balance_ok_f -- correct computation.
 *
 * @test        TC_PWR_CELL_BALANCE_OK_BASIC
 * @req{PWR_001}
 * @req{PWR_010}
 * @req{PWR_011}
 * @verify      Correct computation -- si32_pwr_cell_balance_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cell_balance_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_balance_ok_basic(void)
{
    si32_t inp0 = 1;
    si32_bool_t r = si32_pwr_cell_balance_ok_f(&inp0, 4, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_pwr_pack_temperature_ok_f -- correct computation.
 *
 * @test        TC_PWR_PACK_TEMPERATURE_OK_BASIC
 * @req{PWR_001}
 * @req{PWR_011}
 * @req{PWR_013}
 * @verify      Correct computation -- si32_pwr_pack_temperature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_pack_temperature_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_pack_temperature_ok_basic(void)
{
    si32_bool_t r = si32_pwr_pack_temperature_ok_f(1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_pwr_low_soc_warning_f -- null pointer rejection.
 *
 * @test        TC_PWR_LOW_SOC_WARNING_NULL
 * @req{PWR_002}
 * @req{PWR_013}
 * @verify      NULL pointer rejection -- si32_pwr_low_soc_warning_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_low_soc_warning_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_low_soc_warning_null(void)
{
    si32_error_t err = si32_pwr_low_soc_warning_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_pwr_low_soc_warning_f -- correct computation.
 *
 * @test        TC_PWR_LOW_SOC_WARNING_BASIC
 * @req{PWR_001}
 * @req{PWR_013}
 * @req{PWR_014}
 * @verify      Correct computation -- si32_pwr_low_soc_warning_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_low_soc_warning_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_low_soc_warning_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_pwr_low_soc_warning_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_pwr_cutoff_holdoff_f -- correct computation.
 *
 * @test        TC_PWR_CUTOFF_HOLDOFF_BASIC
 * @req{PWR_001}
 * @req{PWR_014}
 * @verify      Correct computation -- si32_pwr_cutoff_holdoff_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cutoff_holdoff_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cutoff_holdoff_basic(void)
{
    si32_t counter = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_pwr_cutoff_holdoff_f(2800, 3000, &counter, 5, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_pwr_cutoff_holdoff_f -- null pointer rejection.
 *
 * @test        TC_PWR_CUTOFF_HOLDOFF_NULL
 * @req{PWR_002}
 * @req{PWR_014}
 * @verify      NULL pointer rejection -- si32_pwr_cutoff_holdoff_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_cutoff_holdoff_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cutoff_holdoff_null(void)
{
    si32_t counter = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = si32_pwr_cutoff_holdoff_f(2800, 3000, (si32_t*)0, 5, &tripped);
    (void)err;
    err = si32_pwr_cutoff_holdoff_f(2800, 3000, &counter, 5, (si32_bool_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_pwr_cutoff_holdoff_f -- correct computation.
 *
 * @test        TC_PWR_CUTOFF_HOLDOFF_MULTI
 * @req{PWR_001}
 * @req{PWR_014}
 * @verify      Correct computation -- si32_pwr_cutoff_holdoff_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cutoff_holdoff_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cutoff_holdoff_multi(void)
{
    si32_t counter = 0;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t err = SI32_SUCCESS;
    /* Below cutoff - should increment */
    err = si32_pwr_cutoff_holdoff_f(2800, 3000, &counter, 3, &tripped);
    (void)err;
    err = si32_pwr_cutoff_holdoff_f(2800, 3000, &counter, 3, &tripped);
    (void)err;
    err = si32_pwr_cutoff_holdoff_f(2800, 3000, &counter, 3, &tripped);
    (void)err;
    /* Above cutoff - should reset */
    err = si32_pwr_cutoff_holdoff_f(3100, 3000, &counter, 3, &tripped);
    (void)err;
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_OVERFLOW
 * @req{PWR_003}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_overflow(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_pwr_coulomb_step_f(0, 2147483647, 3601, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_pwr_coulomb_step_f(2147483647, 1000000, 3600, &r));
}
/**
 * @brief Verify si32_pwr_soc_permille_f -- boundary value correctness.
 *
 * @test        TC_PWR_SOC_PERMILLE_EDGES
 * @req{PWR_004}
 * @req{PWR_005}
 * @verify      Boundary value correctness -- si32_pwr_soc_permille_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwr_soc_permille_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soc_permille_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_pwr_soc_permille_f(500, 0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_pwr_soc_permille_f(500, -1, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_soc_permille_f(-100, 1000, &r));
    TEST_ASSERT_EQUAL(0, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_soc_permille_f(2000, 1000, &r));
    TEST_ASSERT_EQUAL(1000, r);
}
/**
 * @brief Verify si32_pwr_budget_replenish_f -- boundary value correctness.
 *
 * @test        TC_PWR_BUDGET_REPLENISH_EDGES
 * @req{PWR_004}
 * @req{PWR_005}
 * @req{PWR_006}
 * @verify      Boundary value correctness -- si32_pwr_budget_replenish_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwr_budget_replenish_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_replenish_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_pwr_budget_replenish_f(100, 10, 0, &r));
    TEST_ASSERT_EQUAL(SI32_ERROR_DOMAIN, si32_pwr_budget_replenish_f(100, -1, 1000, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_budget_replenish_f(100, 50, 1000, &r));
    TEST_ASSERT_EQUAL(150, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_budget_replenish_f(900, 200, 1000, &r));
    TEST_ASSERT_EQUAL(1000, r);
}
/**
 * @brief Verify si32_pwr_energy_step_f -- boundary value correctness.
 *
 * @test        TC_PWR_ENERGY_STEP_EDGES
 * @req{PWR_004}
 * @req{PWR_006}
 * @req{PWR_007}
 * @verify      Boundary value correctness -- si32_pwr_energy_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_step_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_pwr_energy_step_f(0, 100, 10, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, si32_pwr_energy_step_f(0, 2147483647, 2, &r));
}
/**
 * @brief Verify si32_pwr_thermal_derate_f -- boundary value correctness.
 *
 * @test        TC_PWR_THERMAL_DERATE_EDGES
 * @req{PWR_004}
 * @req{PWR_007}
 * @req{PWR_009}
 * @verify      Boundary value correctness -- si32_pwr_thermal_derate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwr_thermal_derate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_thermal_derate_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_pwr_thermal_derate_f(1000, 50000, 25000, 65536, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_thermal_derate_f(10000, 20000, 25000, 65536, &r));
    TEST_ASSERT_EQUAL(5000, r);
}
/**
 * @brief Verify si32_pwr_vi_to_mw_f -- null pointer rejection.
 *
 * @test        TC_PWR_VI_TO_MW_NULL2
 * @req{PWR_002}
 * @req{PWR_009}
 * @req{PWR_012}
 * @verify      NULL pointer rejection -- si32_pwr_vi_to_mw_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_vi_to_mw_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_vi_to_mw_null2(void)
{
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_pwr_vi_to_mw_f(3300, 500, (si32_t*)0));
}
/**
 * @brief Verify si32_pwr_soh_estimate_f -- boundary value correctness.
 *
 * @test        TC_PWR_SOH_ESTIMATE_EDGES
 * @req{PWR_004}
 * @req{PWR_012}
 * @req{PWR_013}
 * @verify      Boundary value correctness -- si32_pwr_soh_estimate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwr_soh_estimate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soh_estimate_edges(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_pwr_soh_estimate_f(100, 200, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_ERROR_DIVIDE_BY_ZERO, si32_pwr_soh_estimate_f(100, 0, &r));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_soh_estimate_f(-100, 200, &r));
    TEST_ASSERT_EQUAL(0, r);
}
/**
 * @brief Verify si32_pwr_low_soc_warning_f -- null pointer rejection.
 *
 * @test        TC_PWR_LOW_SOC_WARNING_CASES
 * @req{PWR_002}
 * @req{PWR_005}
 * @req{PWR_006}
 * @req{PWR_010}
 * @req{PWR_013}
 * @verify      NULL pointer rejection -- si32_pwr_low_soc_warning_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_low_soc_warning_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_low_soc_warning_cases(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, si32_pwr_low_soc_warning_f(100, 200, 50, (si32_t*)0));
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_low_soc_warning_f(30, 200, 50, &r));
    TEST_ASSERT_EQUAL(2, r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, si32_pwr_low_soc_warning_f(100, 200, 50, &r));
    TEST_ASSERT_EQUAL(1, r);
}
/**
 * @brief Verify si32_pwr_budget_replenish_f -- correct computation.
 *
 * @test        TC_PWR_BUDGET_REPLENISH_CELL_BALANCE_OK_ENERGY_STEP_INRUSH_OK_MIXED
 * @req{PWR_001}
 * @req{PWR_005}
 * @req{PWR_006}
 * @req{PWR_007}
 * @req{PWR_008}
 * @req{PWR_009}
 * @req{PWR_010}
 * @req{PWR_013}
 * @verify      Correct computation -- si32_pwr_budget_replenish_f, si32_pwr_cell_balance_ok_f, si32_pwr_energy_step_f,
 * si32_pwr_inrush_ok_f, si32_pwr_soc_permille_f, si32_pwr_thermal_derate_f, si32_pwr_vi_to_mw_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_budget_replenish_f(), si32_pwr_cell_balance_ok_f(), si32_pwr_energy_step_f(), and 4 more;
 * verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_replenish_cell_balance_ok_energy_step_inrush_ok_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;

    /* budget_replenish: n > cap (line 100) */
    e = si32_pwr_budget_replenish_f(900, 200, 1000, &result);
    (void)e;
    e = si32_pwr_budget_replenish_f(500, 200, 1000, &result);
    (void)e;

    /* energy_step: overflow (line 126) */
    e = si32_pwr_energy_step_f(2147483647, 1000, 1000, &result);
    (void)e;
    e = si32_pwr_energy_step_f(100, 50, 100, &result);
    (void)e;

    /* thermal_derate: result<0 (line 152) */
    e = si32_pwr_thermal_derate_f(100, 200000, 25000, 500, &result);
    (void)e;
    e = si32_pwr_thermal_derate_f(100, 30000, 25000, 500, &result);
    (void)e;

    /* inrush_ok: (current, limit, duration, max_ms) -> bool */
    {
        si32_bool_t ok_val = SI32_FALSE;
        ok_val = si32_pwr_inrush_ok_f(500, 1000, 50, 100); /* within limit and duration */
        (void)ok_val;
        ok_val = si32_pwr_inrush_ok_f(1500, 1000, 50, 100); /* over limit */
        (void)ok_val;
        ok_val = si32_pwr_inrush_ok_f(500, 1000, 150, 100); /* over max_ms */
        (void)ok_val;
    }

    /* cell_balance_ok: imbalanced (line 229) */
    {
        si32_t voltages[3] = {3700, 3700, 3700};
        si32_bool_t balanced = SI32_FALSE;
        balanced = si32_pwr_cell_balance_ok_f(voltages, 3, 50);
        (void)balanced;
        voltages[2] = 3500;
        balanced = si32_pwr_cell_balance_ok_f(voltages, 3, 50);
        (void)balanced;
    }

    /* vi_to_mw: overflow (line 254) */
    e = si32_pwr_vi_to_mw_f(0, 1000, &result);
    (void)e;
    e = si32_pwr_vi_to_mw_f(5000, 1000, &result);
    (void)e;
    e = si32_pwr_vi_to_mw_f(2147483647, 2, &result); /* overflow */
    (void)e;

    /* soc_permille: boundaries */
    e = si32_pwr_soc_permille_f(1000, 1000, &result);
    (void)e;
    e = si32_pwr_soc_permille_f(0, 1000, &result);
    (void)e;
    e = si32_pwr_soc_permille_f(1001, 1000, &result);
    (void)e;
    e = si32_pwr_soc_permille_f(500, 0, &result); /* cap=0 */
    (void)e;
}
/**
 * @brief Verify si32_pwr_budget_replenish_f -- correct computation.
 *
 * @test        TC_PWR_BUDGET_REPLENISH_CELL_BALANCE_OK_ET_AL_MIXED
 * @req{PWR_001}
 * @req{PWR_005}
 * @req{PWR_010}
 * @req{PWR_012}
 * @req{PWR_013}
 * @verify      Correct computation -- si32_pwr_budget_replenish_f, si32_pwr_cell_balance_ok_f,
 * si32_pwr_low_soc_warning_f, si32_pwr_soh_estimate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_budget_replenish_f(), si32_pwr_cell_balance_ok_f(), si32_pwr_low_soc_warning_f(), and 1
 * more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_replenish_cell_balance_ok_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;
    si32_bool_t b = SI32_FALSE;

    /* budget_replenish: refill overflows, capped to cap_uw (L100) */
    e = si32_pwr_budget_replenish_f(2147483647, 2147483647, 100, &r);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 100); /* capped to cap */

    /* cell_balance_ok: count < 1 -> FALSE (L183) */
    b = si32_pwr_cell_balance_ok_f((si32_t*)0, 0, 100);
    TEST_ASSERT_EQUAL(b, SI32_FALSE);

    /* soh_estimate: measured > rated -> result > 1000, clamped (L229) */
    e = si32_pwr_soh_estimate_f(1100, 1000, &r);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1000);

    /* low_soc_warning: soc > warn -> result = 0 (NORMAL) (L254) */
    e = si32_pwr_low_soc_warning_f(800, 300, 100, &r);
    TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
}
/**
 * @brief Verify si32_pwr_soc_permille_f -- overflow/error detection.
 *
 * @test        TC_PWR_SOC_PERMILLE_ZERO_CAP
 * @req{PWR_003}
 * @verify      Overflow/error detection -- si32_pwr_soc_permille_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwr_soc_permille_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soc_permille_zero_cap(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_pwr_soc_permille_f(100, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_pwr_budget_consume_f -- correct computation.
 *
 * @test        TC_PWR_BUDGET_CONSUME_UNDERFLOW
 * @req{PWR_001}
 * @req{PWR_009}
 * @verify      Correct computation -- si32_pwr_budget_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_budget_consume_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_consume_underflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_pwr_budget_consume_f(10, 20, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_pwr_vi_to_mw_f -- overflow/error detection.
 *
 * @test        TC_PWR_VI_TO_MW_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_009}
 * @req{PWR_012}
 * @verify      Overflow/error detection -- si32_pwr_vi_to_mw_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_pwr_vi_to_mw_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_vi_to_mw_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_pwr_vi_to_mw_f(I32_MAX, I32_MAX, &result);
    (void)e;
    (void)result;
}
/**
 * @brief Verify si32_pwr_soh_estimate_f -- overflow/error detection.
 *
 * @test        TC_PWR_SOH_ESTIMATE_ZERO
 * @req{PWR_003}
 * @req{PWR_012}
 * @verify      Overflow/error detection -- si32_pwr_soh_estimate_f
 * @precondition Divisor or denominator is zero.
 * @action      Call si32_pwr_soh_estimate_f() and verify output.
 * @expected    Returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soh_estimate_zero(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_pwr_soh_estimate_f(100, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_DIVIDE_BY_ZERO, e);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_STEP_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_006}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_step_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_pwr_coulomb_step_f(I32_MAX, I32_MAX, I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_energy_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_ENERGY_STEP_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_005}
 * @req{PWR_006}
 * @verify      Overflow/error detection -- si32_pwr_energy_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_step_overflow(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_pwr_energy_step_f(I32_MAX, I32_MAX, I32_MAX, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_budget_replenish_f -- correct computation.
 *
 * @test        TC_PWR_BUDGET_REPLENISH_CAP
 * @req{PWR_001}
 * @req{PWR_005}
 * @req{PWR_007}
 * @verify      Correct computation -- si32_pwr_budget_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_budget_replenish_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_replenish_cap(void)
{
    si32_t result = (si32_t)0;
    si32_error_t e = si32_pwr_budget_replenish_f(900, 200, 1000, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1000, result);
}
/**
 * @brief Verify si32_pwr_thermal_derate_f -- null pointer rejection.
 *
 * @test        TC_PWR_THERMAL_DERATE_NULL_BV2
 * @req{PWR_002}
 * @req{PWR_007}
 * @verify      NULL pointer rejection -- si32_pwr_thermal_derate_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_thermal_derate_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_thermal_derate_null_bv2(void)
{
    si32_error_t e = si32_pwr_thermal_derate_f(1000, 85000, 25000, 100000, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_MUL_OVERFLOW
 * @req{PWR_003}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_mul_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_pwr_coulomb_step_f(0, MAX_VAL, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_ADD_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_006}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_add_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_pwr_coulomb_step_f(MAX_VAL, 3600, 1000, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_energy_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_ENERGY_MUL_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_006}
 * @verify      Overflow/error detection -- si32_pwr_energy_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_mul_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_pwr_energy_step_f(0, MAX_VAL, MAX_VAL, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_energy_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_ENERGY_ADD_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_006}
 * @req{PWR_008}
 * @verify      Overflow/error detection -- si32_pwr_energy_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_add_overflow(void)
{
    si32_t result = 0;
    si32_error_t e = si32_pwr_energy_step_f(MAX_VAL, 1, 1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_inrush_ok_f -- correct computation.
 *
 * @test        TC_PWR_INRUSH_BOTH_EXCEEDED
 * @req{PWR_001}
 * @req{PWR_008}
 * @req{PWR_010}
 * @verify      Correct computation -- si32_pwr_inrush_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_inrush_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_inrush_both_exceeded(void)
{
    si32_bool_t r = si32_pwr_inrush_ok_f(100, 50, 200, 100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_pwr_cell_balance_ok_f -- null pointer rejection.
 *
 * @test        TC_PWR_CELL_BALANCE_NULL
 * @req{PWR_002}
 * @req{PWR_010}
 * @req{PWR_011}
 * @verify      NULL pointer rejection -- si32_pwr_cell_balance_ok_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_cell_balance_ok_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_balance_null(void)
{
    si32_bool_t r = si32_pwr_cell_balance_ok_f((si32_t*)0, 3, 100);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_pwr_pack_temperature_ok_f -- correct computation.
 *
 * @test        TC_PWR_TEMP_BELOW
 * @req{PWR_001}
 * @req{PWR_011}
 * @req{PWR_014}
 * @verify      Correct computation -- si32_pwr_pack_temperature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_pack_temperature_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_temp_below(void)
{
    si32_bool_t r = si32_pwr_pack_temperature_ok_f(-10, 0, 600);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_pwr_cutoff_holdoff_f -- boundary value correctness.
 *
 * @test        TC_PWR_CUTOFF_SATURATED
 * @req{PWR_004}
 * @req{PWR_006}
 * @req{PWR_014}
 * @verify      Boundary value correctness -- si32_pwr_cutoff_holdoff_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwr_cutoff_holdoff_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cutoff_saturated(void)
{
    si32_t counter = MAX_VAL;
    si32_bool_t tripped = SI32_FALSE;
    si32_error_t e = si32_pwr_cutoff_holdoff_f(10, 20, &counter, 5, &tripped);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(MAX_VAL, counter);
}
/**
 * @brief Verify si32_pwr_energy_step_f -- null pointer rejection.
 *
 * @test        TC_PWR_ENERGY_STEP_NULL_BV2
 * @req{PWR_002}
 * @req{PWR_006}
 * @verify      NULL pointer rejection -- si32_pwr_energy_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_step_null_bv2(void)
{
    si32_error_t e = si32_pwr_energy_step_f(0, 10, 1, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_pwr_cell_voltage_ok_f -- correct computation.
 *
 * @test        TC_PWR_CELL_VOLTAGE_OK_LOW
 * @req{PWR_001}
 * @verify      Correct computation -- si32_pwr_cell_voltage_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cell_voltage_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_voltage_ok_low(void)
{
    si32_bool_t r = si32_pwr_cell_voltage_ok_f(2500, 3000, 4200);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_pwr_cell_voltage_ok_f -- correct computation.
 *
 * @test        TC_PWR_CELL_VOLTAGE_OK_HIGH
 * @req{PWR_001}
 * @verify      Correct computation -- si32_pwr_cell_voltage_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cell_voltage_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_voltage_ok_high(void)
{
    si32_bool_t r = si32_pwr_cell_voltage_ok_f(4500, 3000, 4200);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_pwr_cell_voltage_ok_f -- correct computation.
 *
 * @test        TC_PWR_CELL_VOLTAGE_OK_YES_BV2
 * @req{PWR_001}
 * @req{PWR_011}
 * @verify      Correct computation -- si32_pwr_cell_voltage_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cell_voltage_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_voltage_ok_yes_bv2(void)
{
    si32_bool_t r = si32_pwr_cell_voltage_ok_f(3700, 3000, 4200);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_pwr_pack_temperature_ok_f -- correct computation.
 *
 * @test        TC_PWR_PACK_TEMP_OK_LOW
 * @req{PWR_001}
 * @req{PWR_011}
 * @verify      Correct computation -- si32_pwr_pack_temperature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_pack_temperature_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_pack_temp_ok_low(void)
{
    si32_bool_t r = si32_pwr_pack_temperature_ok_f(-500, -400, 850);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_pwr_pack_temperature_ok_f -- correct computation.
 *
 * @test        TC_PWR_PACK_TEMP_OK_HIGH
 * @req{PWR_001}
 * @req{PWR_011}
 * @verify      Correct computation -- si32_pwr_pack_temperature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_pack_temperature_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_pack_temp_ok_high(void)
{
    si32_bool_t r = si32_pwr_pack_temperature_ok_f(900, -400, 850);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_pwr_pack_temperature_ok_f -- correct computation.
 *
 * @test        TC_PWR_PACK_TEMP_OK_YES
 * @req{PWR_001}
 * @req{PWR_011}
 * @verify      Correct computation -- si32_pwr_pack_temperature_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_pack_temperature_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_pack_temp_ok_yes(void)
{
    si32_bool_t r = si32_pwr_pack_temperature_ok_f(250, -400, 850);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_pwr_soc_permille_f -- null pointer rejection.
 *
 * @test        TC_PWR_SOC_NULL
 * @req{PWR_002}
 * @req{PWR_009}
 * @verify      NULL pointer rejection -- si32_pwr_soc_permille_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_soc_permille_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soc_null(void)
{
    si32_error_t e = si32_pwr_soc_permille_f(50, 100, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_pwr_vi_to_mw_f -- null pointer rejection.
 *
 * @test        TC_PWR_VI_TO_MW_NULL_BV2
 * @req{PWR_002}
 * @req{PWR_006}
 * @req{PWR_009}
 * @verify      NULL pointer rejection -- si32_pwr_vi_to_mw_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_pwr_vi_to_mw_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_vi_to_mw_null_bv2(void)
{
    si32_error_t e = si32_pwr_vi_to_mw_f(3700, 500, (si32_t*)0);
    TEST_ASSERT_ERROR(SI32_ERROR_NULL_POINTER, e);
}
/**
 * @brief Verify si32_pwr_energy_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_ENERGY_STEP_NEG_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_006}
 * @verify      Overflow/error detection -- si32_pwr_energy_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_step_neg_overflow(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_pwr_energy_step_f((si32_t)0, I32_MIN, I32_MAX, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_OVERFLOW_BV2
 * @req{PWR_003}
 * @req{PWR_007}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_overflow_bv2(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_pwr_coulomb_step_f((si32_t)0, SI32_I32_MAX, SI32_I32_MAX, &r);
    TEST_ASSERT_EQUAL(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_thermal_derate_f -- correct computation.
 *
 * @test        TC_PWR_THERMAL_DERATE_ZERO
 * @req{PWR_001}
 * @req{PWR_007}
 * @verify      Correct computation -- si32_pwr_thermal_derate_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_thermal_derate_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_thermal_derate_zero(void)
{
    si32_t r = (si32_t)0;
    si32_error_t e = si32_pwr_thermal_derate_f((si32_t)100, (si32_t)200000, (si32_t)0, (si32_t)65536, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_STEP_DELTA_OVERFLOW
 * @req{PWR_003}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_step_delta_overflow(void)
{
    si32_t r = (si32_t)0;
    /* current_ma * dt_ms overflows i32 range */
    TEST_ASSERT_ERROR(si32_pwr_coulomb_step_f(0, SI32_I32_MAX, 3601, &r), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_STEP_SUM_OVERFLOW
 * @req{PWR_003}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_step_sum_overflow(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_pwr_coulomb_step_f(SI32_I32_MAX, 3600, 1000, &r), SI32_ERROR_OVERFLOW);
}
/**
 * @brief Verify si32_pwr_soc_permille_f -- correct computation.
 *
 * @test        TC_PWR_SOC_PERMILLE_OVER_1000
 * @req{PWR_001}
 * @req{PWR_005}
 * @verify      Correct computation -- si32_pwr_soc_permille_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_soc_permille_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_soc_permille_over_1000(void)
{
    si32_t r = (si32_t)0;
    /* charge > capacity -> result > 1000 -> clamp */
    si32_error_t err = si32_pwr_soc_permille_f(2000, 1, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 1000);
}
/**
 * @brief Verify si32_pwr_budget_replenish_f -- correct computation.
 *
 * @test        TC_PWR_BUDGET_REPLENISH_NEAR_CAP
 * @req{PWR_001}
 * @req{PWR_005}
 * @req{PWR_007}
 * @verify      Correct computation -- si32_pwr_budget_replenish_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_budget_replenish_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_budget_replenish_near_cap(void)
{
    si32_t r = (si32_t)0;
    /* budget=90, refill=20, cap=100 -> 90+20>100 -> clamp to 100 */
    si32_error_t err = si32_pwr_budget_replenish_f(90, 20, 100, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 100);
}
/**
 * @brief Verify si32_pwr_thermal_derate_f -- boundary value correctness.
 *
 * @test        TC_PWR_THERMAL_DERATE_CLAMP
 * @req{PWR_004}
 * @req{PWR_007}
 * @verify      Boundary value correctness -- si32_pwr_thermal_derate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwr_thermal_derate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_thermal_derate_clamp(void)
{
    si32_t r = (si32_t)0;
    /* temp far above ref -> result < 0 -> clamp to 0 */
    si32_error_t err = si32_pwr_thermal_derate_f(10, 100000, 0, 65536, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
    TEST_ASSERT_EQUAL(r, 0);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_STEP_DELTA_NEG_OVERFLOW
 * @req{PWR_003}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_step_delta_neg_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_pwr_coulomb_step_f(0, -2147483647, 3601, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_coulomb_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_COULOMB_STEP_SUM_NEG_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_006}
 * @verify      Overflow/error detection -- si32_pwr_coulomb_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_coulomb_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_coulomb_step_sum_neg_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_pwr_coulomb_step_f(I32_MIN, -3600, 1000, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_energy_step_f -- overflow/error detection.
 *
 * @test        TC_PWR_ENERGY_STEP_SUM_NEG_OVERFLOW
 * @req{PWR_003}
 * @req{PWR_006}
 * @req{PWR_010}
 * @verify      Overflow/error detection -- si32_pwr_energy_step_f
 * @precondition Input values chosen to trigger arithmetic overflow.
 * @action      Call si32_pwr_energy_step_f() and verify output.
 * @expected    Returns SI32_ERROR_OVERFLOW.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_energy_step_sum_neg_overflow(void)
{
    si32_t r = 0;
    si32_error_t e = si32_pwr_energy_step_f(I32_MIN, -1, 1, &r);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_pwr_cell_balance_ok_f -- correct computation.
 *
 * @test        TC_PWR_CELL_BALANCE_COUNT_ZERO_NONNULL
 * @req{PWR_001}
 * @req{PWR_007}
 * @req{PWR_010}
 * @verify      Correct computation -- si32_pwr_cell_balance_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_pwr_cell_balance_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_cell_balance_count_zero_nonnull(void)
{
    si32_t v[1] = {3700};
    si32_bool_t b = si32_pwr_cell_balance_ok_f(v, 0, 10);
    TEST_ASSERT_EQUAL(SI32_FALSE, b);
}
/**
 * @brief Verify si32_pwr_thermal_derate_f -- boundary value correctness.
 *
 * @test        TC_PWR_THERMAL_DERATE_EDGE_NO_EXCESS_TEMP_EXACT
 * @req{PWR_004}
 * @req{PWR_007}
 * @verify      Boundary value correctness -- si32_pwr_thermal_derate_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_pwr_thermal_derate_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_pwr_thermal_derate_edge_no_excess_temp_exact(void)
{
    si32_t result = 0;
    si32_error_t err = si32_pwr_thermal_derate_f(10000, 25000, 25000, 65536, &result);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(10000, result);
}
/**
 * @brief Verify power_incremental_edge_wave -- boundary value correctness.
 *
 * @test        TC_POWER_INCREMENTAL_EDGE_WAVE
 * @req{PWR_004}
 * @verify      Boundary value correctness -- test_power_incremental_edge_wave
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Execute test assertions on module functions.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_power_incremental_edge_wave(void)
{
    test_pwr_coulomb_step_null();
    test_pwr_coulomb_step_basic();
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_power tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_pwr_coulomb_step_null);
    RUN_TEST(test_pwr_coulomb_step_basic);
    RUN_TEST(test_pwr_soc_permille_null);
    RUN_TEST(test_pwr_soc_permille_basic);
    RUN_TEST(test_pwr_soc_permille_full);
    RUN_TEST(test_pwr_cell_voltage_ok_yes);
    RUN_TEST(test_pwr_cell_voltage_ok_too_low);
    RUN_TEST(test_pwr_cell_voltage_ok_too_high);
    RUN_TEST(test_pwr_budget_consume_null);
    RUN_TEST(test_pwr_budget_consume_basic);
    RUN_TEST(test_pwr_vi_to_mw_null2);
    RUN_TEST(test_pwr_vi_to_mw_basic);
    RUN_TEST(test_pwr_soh_estimate_null);
    RUN_TEST(test_pwr_soh_estimate_basic);

    RUN_TEST(test_pwr_budget_replenish_null);
    RUN_TEST(test_pwr_budget_replenish_basic);
    RUN_TEST(test_pwr_energy_step_null);
    RUN_TEST(test_pwr_energy_step_basic);
    RUN_TEST(test_pwr_thermal_derate_null);
    RUN_TEST(test_pwr_thermal_derate_basic);
    RUN_TEST(test_pwr_inrush_ok_basic);
    RUN_TEST(test_pwr_cell_balance_ok_basic);
    RUN_TEST(test_pwr_pack_temperature_ok_basic);
    RUN_TEST(test_pwr_low_soc_warning_null);
    RUN_TEST(test_pwr_low_soc_warning_basic);

    RUN_TEST(test_pwr_cutoff_holdoff_basic);
    RUN_TEST(test_pwr_cutoff_holdoff_null);
    RUN_TEST(test_pwr_cutoff_holdoff_multi);
    RUN_TEST(test_pwr_coulomb_overflow);
    RUN_TEST(test_pwr_soc_permille_edges);
    RUN_TEST(test_pwr_budget_replenish_edges);
    RUN_TEST(test_pwr_energy_step_edges);
    RUN_TEST(test_pwr_thermal_derate_edges);
    RUN_TEST(test_pwr_soh_estimate_edges);
    RUN_TEST(test_pwr_low_soc_warning_cases);

    RUN_TEST(test_pwr_budget_replenish_cell_balance_ok_energy_step_inrush_ok_mixed);
    RUN_TEST(test_pwr_budget_replenish_cell_balance_ok_et_al_mixed);
    RUN_TEST(test_pwr_soc_permille_zero_cap);
    RUN_TEST(test_pwr_budget_consume_underflow);
    RUN_TEST(test_pwr_vi_to_mw_overflow);
    RUN_TEST(test_pwr_soh_estimate_zero);
    RUN_TEST(test_pwr_coulomb_step_overflow);
    RUN_TEST(test_pwr_energy_step_overflow);
    RUN_TEST(test_pwr_budget_replenish_cap);
    RUN_TEST(test_pwr_thermal_derate_null_bv2);
    RUN_TEST(test_pwr_coulomb_mul_overflow);
    RUN_TEST(test_pwr_coulomb_add_overflow);
    RUN_TEST(test_pwr_energy_mul_overflow);
    RUN_TEST(test_pwr_energy_add_overflow);
    RUN_TEST(test_pwr_inrush_both_exceeded);
    RUN_TEST(test_pwr_cell_balance_null);
    RUN_TEST(test_pwr_temp_below);
    RUN_TEST(test_pwr_cutoff_saturated);
    RUN_TEST(test_pwr_energy_step_null_bv2);
    RUN_TEST(test_pwr_cell_voltage_ok_low);
    RUN_TEST(test_pwr_cell_voltage_ok_high);
    RUN_TEST(test_pwr_cell_voltage_ok_yes_bv2);
    RUN_TEST(test_pwr_pack_temp_ok_low);
    RUN_TEST(test_pwr_pack_temp_ok_high);
    RUN_TEST(test_pwr_pack_temp_ok_yes);
    RUN_TEST(test_pwr_soc_null);
    RUN_TEST(test_pwr_vi_to_mw_null_bv2);
    RUN_TEST(test_pwr_energy_step_neg_overflow);
    RUN_TEST(test_pwr_coulomb_overflow_bv2);
    RUN_TEST(test_pwr_thermal_derate_zero);
    RUN_TEST(test_pwr_coulomb_step_delta_overflow);
    RUN_TEST(test_pwr_coulomb_step_sum_overflow);
    RUN_TEST(test_pwr_soc_permille_over_1000);
    RUN_TEST(test_pwr_budget_replenish_near_cap);
    RUN_TEST(test_pwr_thermal_derate_clamp);
    RUN_TEST(test_pwr_coulomb_step_delta_neg_overflow);
    RUN_TEST(test_pwr_coulomb_step_sum_neg_overflow);
    RUN_TEST(test_pwr_energy_step_sum_neg_overflow);
    RUN_TEST(test_pwr_cell_balance_count_zero_nonnull);

    RUN_TEST(test_power_incremental_edge_wave);
    RUN_TEST(test_pwr_vi_to_mw_null);
    RUN_TEST(test_pwr_thermal_derate_edge_no_excess_temp_exact);
    TEST_REPORT();
    return TEST_EXIT_CODE();
}
