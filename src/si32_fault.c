// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_fault.c
 * @brief Fault classification and recovery helpers.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_fault.h"
#include "si32_types.h"

si32_error_t si32_flt_severity_f(const si32_error_t error, si32_fault_severity_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(error == SI32_SUCCESS)
    {
        *result = SI32_FAULT_SEVERITY_INFO;
    }

    else if((error == SI32_ERROR_OVERFLOW) || (error == SI32_ERROR_DIVIDE_BY_ZERO) || (error == SI32_ERROR_DOMAIN))
    {
        *result = SI32_FAULT_SEVERITY_FATAL;
    }

    else if((error == SI32_ERROR_NULL_POINTER) || (error == SI32_ERROR_INVALID_ARGUMENT))
    {
        *result = SI32_FAULT_SEVERITY_ERROR;
    }

    else
    {
        *result = SI32_FAULT_SEVERITY_WARNING;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_flt_is_retryable_f(const si32_error_t error)
{
    switch(error)
    {
        case SI32_ERROR_NOT_FOUND:
        case SI32_ERROR_CONVERGENCE:
        case SI32_ERROR_OUT_OF_RANGE:
        case SI32_ERROR_TRUNCATED:
            return SI32_TRUE;
        case SI32_SUCCESS:
        case SI32_ERROR_NULL_POINTER:
        case SI32_ERROR_OVERFLOW:
        case SI32_ERROR_INVALID_ARGUMENT:
        case SI32_ERROR_DIVIDE_BY_ZERO:
        case SI32_ERROR_DOMAIN:
        case SI32_ERROR_NOT_INVERTIBLE:
        case SI32_ERROR_INVALID_FORMAT:
        default:
            return SI32_FALSE;
    }
}

SI32_ATTR_CONST si32_bool_t si32_flt_is_fatal_f(const si32_error_t error)
{
    switch(error)
    {
        case SI32_ERROR_NULL_POINTER:
        case SI32_ERROR_OVERFLOW:
        case SI32_ERROR_DIVIDE_BY_ZERO:
        case SI32_ERROR_DOMAIN:
            return SI32_TRUE;
        case SI32_SUCCESS:
        case SI32_ERROR_OUT_OF_RANGE:
        case SI32_ERROR_INVALID_ARGUMENT:
        case SI32_ERROR_NOT_FOUND:
        case SI32_ERROR_NOT_INVERTIBLE:
        case SI32_ERROR_INVALID_FORMAT:
        case SI32_ERROR_TRUNCATED:
        case SI32_ERROR_CONVERGENCE:
        default:
            return SI32_FALSE;
    }
}

si32_error_t si32_flt_counter_step_f(const si32_t counter, const si32_bool_t asserted, const si32_t increment,
                                     const si32_t decrement, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((increment < (si32_t)0) || (decrement < (si32_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(asserted == SI32_TRUE)
    {
        if(counter > (si32_t)2147483647 - increment)
        {
            *result = (si32_t)2147483647;
        }

        else
        {
            *result = counter + increment;
        }
    }

    else
    {
        if(counter < decrement)
        {
            *result = (si32_t)0;
        }

        else
        {
            *result = counter - decrement;
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_flt_latch_step_f(const si32_bool_t latched, const si32_bool_t asserted,
                                   const si32_bool_t clear_request, si32_bool_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(asserted == SI32_TRUE)
    {
        *result = SI32_TRUE;
    }

    else if(clear_request == SI32_TRUE)
    {
        *result = SI32_FALSE;
    }

    else
    {
        *result = latched;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_flt_trip_step_f(const si32_t counter, const si32_t threshold, const si32_bool_t asserted,
                                  si32_bool_t* const tripped)
{
    if(tripped == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(threshold < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *tripped = ((asserted == SI32_TRUE) && (counter >= threshold)) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_flt_backoff_step_f(const si32_t retries, const si32_t base_delay, const si32_t cap_delay,
                                     si32_t* const result)
{
    si32_t delay = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((base_delay < (si32_t)0) || (cap_delay < base_delay))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    /* delay = base * 2^retries, clamped to cap */
    delay = base_delay;
    {
        si32_t i = (si32_t)0;
        for(i = (si32_t)0; i < retries; i++)
        {
            if(delay > (cap_delay / 2))
            {
                delay = cap_delay;
                break;
            }

            delay *= 2;
        }
    }

    *result = delay;
    return SI32_SUCCESS;
}

si32_error_t si32_flt_code_pack_f(const si32_t domain, const si32_t code, const si32_fault_severity_t severity,
                                  si32_t* const result)
{
    si32_u32_t packed = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((domain < (si32_t)0) || (domain > (si32_t)0xFF))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if((code < (si32_t)0) || (code > (si32_t)0xFFFF))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    /* word = [severity(4)|domain(8)|code(16)] */
    packed = ((si32_u32_t)severity << 24U) | ((si32_u32_t)domain << 16U);
    packed |= (si32_u32_t)code;
    *result = (si32_t)packed;
    return SI32_SUCCESS;
}

si32_error_t si32_flt_code_unpack_f(const si32_t word, si32_t* const domain, si32_t* const code,
                                    si32_fault_severity_t* const severity)
{
    si32_u32_t word_u = (si32_u32_t)0U;
    si32_u32_t severity_u = (si32_u32_t)0U;
    si32_u32_t domain_u = (si32_u32_t)0U;
    si32_u32_t code_u = (si32_u32_t)0U;

    if((domain == SI32_NULL_PTR) || (code == SI32_NULL_PTR) || (severity == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    word_u = (si32_u32_t)word;
    severity_u = (word_u >> 24U) & 0xFU;
    domain_u = (word_u >> 16U) & 0xFFU;
    code_u = word_u & 0xFFFFU;

    *severity = (si32_fault_severity_t)((si32_t)severity_u);
    *domain = (si32_t)domain_u;
    *code = (si32_t)code_u;
    return SI32_SUCCESS;
}

si32_error_t si32_flt_escalate_f(const si32_fault_severity_t current_severity, const si32_t repeat_count,
                                 const si32_t limit, si32_fault_severity_t* const result)
{
    si32_t escalated = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(limit <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if((repeat_count >= limit) && (current_severity < SI32_FAULT_SEVERITY_FATAL))
    {
        escalated = (si32_t)current_severity;
        escalated += (si32_t)1;
        *result = (si32_fault_severity_t)escalated;
    }

    else
    {
        *result = current_severity;
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_flt_recovery_window_ok_f(const si32_t since_fault, const si32_t minimum_quiet_time)
{
    return (since_fault >= minimum_quiet_time) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_flt_domain_classify_f(const si32_t fault_code, const si32_t context, si32_t* const result)
{
    si32_t domain = (si32_t)0;
    si32_u32_t fault_code_u = (si32_u32_t)0U;
    si32_u32_t domain_u = (si32_u32_t)0U;
    (void)context;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Simple classification by upper nibble of fault_code */
    fault_code_u = (si32_u32_t)fault_code;
    domain_u = (fault_code_u >> 28U) & 0xFU;
    domain = (si32_t)domain_u;
    if(domain > (si32_t)4)
    {
        domain = (si32_t)0;
    }

    *result = domain;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_flt_inhibit_guard_f(const si32_bool_t fault_is_real,
                                                     const si32_bool_t test_mode_active)
{
    return ((fault_is_real == SI32_TRUE) && (test_mode_active == SI32_FALSE)) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_flt_freeze_frame_priority_f(const si32_t severity, const si32_t age, const si32_t max_age,
                                              const si32_t max_priority, si32_t* const result)
{
    si32_t recency = (si32_t)0;
    si32_i64_t remaining_age = (si32_i64_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((severity < (si32_t)0) || (age < (si32_t)0) || (max_age <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    recency = (si32_t)0;
    if(age < max_age)
    {
        remaining_age = (si32_i64_t)max_age - (si32_i64_t)age;
        recency = (si32_t)(((si32_i64_t)max_priority * remaining_age) / (si32_i64_t)max_age);
    }

    *result = severity + recency;
    return SI32_SUCCESS;
}

si32_error_t si32_flt_age_step_f(si32_t* const age, si32_bool_t* const expired)
{
    if((age == SI32_NULL_PTR) || (expired == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(*age > (si32_t)0)
    {
        *age -= (si32_t)1;
    }

    *expired = (*age == (si32_t)0) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_flt_isolation_mask_f(const si32_t failed_mask, const si32_t dep_mask)
{
    si32_u32_t masked = (si32_u32_t)dep_mask & (si32_u32_t)failed_mask;

    return (si32_t)masked;
}
