// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_diag.c
 * @brief Diagnostics: DTC lifecycle, OBD readiness, debounce, NRC codes.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_diag.h"
#include "si32_types.h"

si32_error_t si32_diag_dtc_status_pack_f(const si32_bool_t test_failed, const si32_bool_t confirmed,
                                         const si32_bool_t pending, const si32_bool_t warning, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = ((test_failed == SI32_TRUE) ? (si32_t)1 : (si32_t)0) | ((confirmed == SI32_TRUE) ? (si32_t)2 : (si32_t)0)
              | ((pending == SI32_TRUE) ? (si32_t)4 : (si32_t)0) | ((warning == SI32_TRUE) ? (si32_t)8 : (si32_t)0);
    return SI32_SUCCESS;
}

si32_error_t si32_diag_dtc_status_unpack_f(const si32_t status_byte, si32_bool_t* const test_failed,
                                           si32_bool_t* const confirmed, si32_bool_t* const pending,
                                           si32_bool_t* const warning)
{
    if((test_failed == SI32_NULL_PTR) || (confirmed == SI32_NULL_PTR) || (pending == SI32_NULL_PTR)
       || (warning == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *test_failed = ((status_byte & (si32_t)1) != (si32_t)0) ? SI32_TRUE : SI32_FALSE;
    *confirmed = ((status_byte & (si32_t)2) != (si32_t)0) ? SI32_TRUE : SI32_FALSE;
    *pending = ((status_byte & (si32_t)4) != (si32_t)0) ? SI32_TRUE : SI32_FALSE;
    *warning = ((status_byte & (si32_t)8) != (si32_t)0) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_diag_dtc_lifecycle_step_f(const si32_t status_byte, const si32_bool_t test_failed,
                                            const si32_bool_t clear_request, si32_t* const result)
{
    si32_t s = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(clear_request == SI32_TRUE)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    s = status_byte;
    if(test_failed == SI32_TRUE)
    {
        s |= (si32_t)1; /* test_failed */
        if((status_byte & (si32_t)4) != (si32_t)0)
        {
            s |= (si32_t)2; /* confirmed -- pending was already set */
        }
        s |= (si32_t)4; /* pending */
    }

    else
    {
        s &= ~(si32_t)1; /* clear test_failed */
    }

    *result = s;
    return SI32_SUCCESS;
}

si32_error_t si32_diag_readiness_set_f(const si32_t readiness, const si32_t monitor_id, si32_t* const result)
{
    si32_u32_t readiness_word = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((monitor_id < (si32_t)0) || (monitor_id > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    readiness_word = (si32_u32_t)readiness;
    readiness_word |= (si32_u32_t)1U << (si32_u32_t)monitor_id;
    *result = (si32_t)readiness_word;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_diag_readiness_all_f(const si32_t readiness, const si32_t required_mask)
{
    return (((si32_u32_t)readiness & (si32_u32_t)required_mask) == (si32_u32_t)required_mask) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_diag_health_score_step_f(const si32_t score, const si32_bool_t fault, const si32_t incr,
                                           const si32_t decr, const si32_t lo, const si32_t hi, si32_t* const result)
{
    si32_i64_t n = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    n = (si32_i64_t)score;
    if(fault == SI32_TRUE)
    {
        n -= (si32_i64_t)decr;
        if(n < (si32_i64_t)lo)
        {
            n = (si32_i64_t)lo;
        }
    }

    else
    {
        n += (si32_i64_t)incr;
        if(n > (si32_i64_t)hi)
        {
            n = (si32_i64_t)hi;
        }
    }

    *result = (si32_t)n;
    return SI32_SUCCESS;
}

si32_error_t si32_diag_event_debounce_step_f(si32_t* const counter, const si32_bool_t event, const si32_t on_threshold,
                                             si32_bool_t* const state)
{
    if((counter == SI32_NULL_PTR) || (state == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(event == SI32_TRUE)
    {
        if(*counter < (si32_t)2147483647)
        {
            (*counter)++;
        }
    }

    else
    {
        if(*counter > (si32_t)0)
        {
            (*counter)--;
        }
    }

    *state = (*counter >= on_threshold) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_diag_freeze_frame_priority_f(const si32_t status_a, const si32_t status_b)
{
    /* Priority order: confirmedDTC (0x08) > pendingDTC (0x04) > testFailed (0x02). Candidate A wins ties. */
    si32_u32_t sa_u = (si32_u32_t)status_a;
    si32_u32_t sb_u = (si32_u32_t)status_b;
    si32_u32_t a_conf_u = (sa_u >> 3U) & 1U;
    si32_u32_t b_conf_u = (sb_u >> 3U) & 1U;
    si32_u32_t a_pend_u = (sa_u >> 2U) & 1U;
    si32_u32_t b_pend_u = (sb_u >> 2U) & 1U;
    si32_u32_t a_fail_u = (sa_u >> 1U) & 1U;
    si32_u32_t b_fail_u = (sb_u >> 1U) & 1U;
    si32_t a_confirmed = (si32_t)a_conf_u;
    si32_t b_confirmed = (si32_t)b_conf_u;
    si32_t a_pending = (si32_t)a_pend_u;
    si32_t b_pending = (si32_t)b_pend_u;
    si32_t a_test_failed = (si32_t)a_fail_u;
    si32_t b_test_failed = (si32_t)b_fail_u;

    if(a_test_failed != b_test_failed)
    {
        return (a_test_failed > b_test_failed) ? (si32_t)0 : (si32_t)1;
    }

    if(a_pending != b_pending)
    {
        return (a_pending > b_pending) ? (si32_t)0 : (si32_t)1;
    }

    if(a_confirmed != b_confirmed)
    {
        return (a_confirmed > b_confirmed) ? (si32_t)0 : (si32_t)1;
    }

    /* Tie: candidate A wins */
    return (si32_t)0;
}

si32_error_t si32_diag_dtc_aging_step_f(si32_t* const aging_counter, const si32_bool_t test_failed,
                                        const si32_t aging_threshold, si32_bool_t* const healed)
{
    if((aging_counter == SI32_NULL_PTR) || (healed == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(test_failed == SI32_TRUE)
    {
        *aging_counter = (si32_t)0;
    }

    else
    {
        if(*aging_counter < (si32_t)2147483647)
        {
            (*aging_counter)++;
        }
    }

    *healed = (*aging_counter >= aging_threshold) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_diag_nrc_f(const si32_error_t result)
{
    switch(result)
    {
        case SI32_SUCCESS:
            return (si32_t)0x00;
        case SI32_ERROR_NULL_POINTER:
            return (si32_t)0x22;
        case SI32_ERROR_OUT_OF_RANGE:
            return (si32_t)0x31;
        case SI32_ERROR_OVERFLOW:
            return (si32_t)0x14;
        case SI32_ERROR_INVALID_ARGUMENT:
            return (si32_t)0x13;
        case SI32_ERROR_DIVIDE_BY_ZERO:
            return (si32_t)0x22;
        case SI32_ERROR_DOMAIN:
        case SI32_ERROR_NOT_FOUND:
            return (si32_t)0x31;
        case SI32_ERROR_NOT_INVERTIBLE:
            return (si32_t)0x22;
        case SI32_ERROR_INVALID_FORMAT:
            return (si32_t)0x13;
        case SI32_ERROR_TRUNCATED:
            return (si32_t)0x14;
        case SI32_ERROR_CONVERGENCE:
            return (si32_t)0x22;
        default:
            return (si32_t)0x10;
    }
}

si32_error_t si32_diag_obd_pid_scale_q16_f(const si32_t raw, const si32_t a_q16, const si32_t b_q16,
                                           si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (si32_t)(((si32_i64_t)a_q16 * (si32_i64_t)raw / (si32_i64_t)65536) + (si32_i64_t)b_q16);
    return SI32_SUCCESS;
}

si32_error_t si32_diag_snapshot_hash_step_f(const si32_t acc, const si32_t field_value, si32_t* const result)
{
    si32_u32_t h = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    h = (si32_u32_t)acc ^ ((si32_u32_t)field_value * 0x9e3779b9U);
    h ^= h >> 16U;
    *result = (si32_t)h;
    return SI32_SUCCESS;
}
