// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_fsm.c
 * @brief Finite state machine primitives: transition, dwell, audit, history.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_fsm.h"
#include "si32_types.h"

si32_error_t si32_fsm_transition_f(const si32_fsm_transition_t* const table, const si32_t count, const si32_t current,
                                   const si32_t event, si32_t* const next_state, si32_t* const action_id)
{
    si32_t i = (si32_t)0;
    if((table == SI32_NULL_PTR) || (next_state == SI32_NULL_PTR) || (action_id == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if((table[i].from_state == current) && (table[i].event == event))
        {
            *next_state = table[i].to_state;
            *action_id = table[i].action_id;
            return SI32_SUCCESS;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

SI32_ATTR_PURE si32_bool_t si32_fsm_is_valid_event_f(const si32_fsm_transition_t* const table, const si32_t count,
                                                     const si32_t current, const si32_t event)
{
    si32_t i = (si32_t)0;
    if((table == SI32_NULL_PTR) || (count < (si32_t)0))
    {
        return SI32_FALSE;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if((table[i].from_state == current) && (table[i].event == event))
        {
            return SI32_TRUE;
        }
    }

    return SI32_FALSE;
}

si32_error_t si32_fsm_outgoing_count_f(const si32_fsm_transition_t* const table, const si32_t count, const si32_t state,
                                       si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t n = (si32_t)0;
    if((table == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    n = (si32_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        if(table[i].from_state == state)
        {
            n++;
        }
    }

    *result = n;
    return SI32_SUCCESS;
}

si32_error_t si32_fsm_max_dwell_step_f(const si32_t current_state, const si32_t previous_state, si32_t* const ticks,
                                       const si32_t max_ticks, si32_bool_t* const tripped)
{
    if((ticks == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current_state != previous_state)
    {
        *ticks = (si32_t)0;
    }

    else
    {
        if(*ticks < (si32_t)2147483647)
        {
            (*ticks)++;
        }
    }

    *tripped = (*ticks >= max_ticks) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_fsm_force_safe_state_f(const si32_t current, const si32_t safe_state, const si32_bool_t trigger,
                                         si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = (trigger == SI32_TRUE) ? safe_state : current;
    return SI32_SUCCESS;
}

si32_error_t si32_fsm_audit_step_f(const si32_t hash, const si32_t from_state, const si32_t event,
                                   const si32_t to_state, si32_t* const result)
{
    si32_u32_t h = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    h = (si32_u32_t)hash;
    h ^= (si32_u32_t)from_state * 0x9e3779b9U;
    h ^= (si32_u32_t)event * 0x6c62272eU;
    h ^= (si32_u32_t)to_state * 0x45d9f3bU;
    h ^= h >> 16U;
    *result = (si32_t)h;
    return SI32_SUCCESS;
}

si32_error_t si32_fsm_entry_debounce_step_f(const si32_t current, const si32_t pending, si32_t* const counter,
                                            const si32_t hold_ticks, si32_t* const result)
{
    if((counter == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current == pending)
    {
        *counter = (si32_t)0;
        *result = current;
        return SI32_SUCCESS;
    }

    if(*counter < (si32_t)2147483647)
    {
        (*counter)++;
    }

    if(*counter >= hold_ticks)
    {
        *counter = (si32_t)0;
        *result = pending;
    }

    else
    {
        *result = current;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_fsm_state_timeout_step_f(const si32_t state, const si32_t tracked_state, si32_t* const ticks,
                                           const si32_t max_ticks, si32_bool_t* const tripped)
{
    if((ticks == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(state != tracked_state)
    {
        *ticks = (si32_t)0;
        *tripped = SI32_FALSE;
        return SI32_SUCCESS;
    }

    if(*ticks < (si32_t)2147483647)
    {
        (*ticks)++;
    }

    *tripped = (*ticks >= max_ticks) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

si32_error_t si32_fsm_event_count_step_f(const si32_t event, const si32_t target_event, si32_t* const count,
                                         const si32_t threshold, si32_bool_t* const tripped)
{
    if((count == SI32_NULL_PTR) || (tripped == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(event == target_event)
    {
        if(*count < (si32_t)2147483647)
        {
            (*count)++;
        }
    }

    *tripped = (*count >= threshold) ? SI32_TRUE : SI32_FALSE;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_fsm_safe_entry_allowed_f(const si32_t condition_flags, const si32_t required_mask)
{
    return (((si32_u32_t)condition_flags & (si32_u32_t)required_mask) == (si32_u32_t)required_mask) ? SI32_TRUE
                                                                                                    : SI32_FALSE;
}

SI32_ATTR_CONST si32_t si32_fsm_entry_id_f(const si32_t state, const si32_t entry_count)
{
    return (state * (si32_t)1000) + entry_count;
}

SI32_ATTR_PURE si32_bool_t si32_fsm_reachable_f(const si32_t* const table, const si32_t state_count,
                                                const si32_t from_state, const si32_t to_state)
{
    si32_t i = (si32_t)0;
    if((table == SI32_NULL_PTR) || (state_count < (si32_t)0))
    {
        return SI32_FALSE;
    }

    /* Simple single-hop reachability from the adjacency bitmask table */
    if((from_state < (si32_t)0) || (from_state >= state_count))
    {
        return SI32_FALSE;
    }

    i = to_state & (si32_t)31;
    return ((((si32_u32_t)table[from_state] >> (si32_u32_t)i) & 1U) != 0U) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_fsm_history_save_f(const si32_t new_state, si32_t* const history, const si32_t depth,
                                     si32_t* const head)
{
    if((history == SI32_NULL_PTR) || (head == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(depth < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *head = (*head + (si32_t)1) % depth;
    history[*head] = new_state;
    return SI32_SUCCESS;
}

si32_error_t si32_fsm_history_restore_f(const si32_t* const history, const si32_t depth, const si32_t head,
                                        const si32_t steps_back, si32_t* const result)
{
    si32_t idx = (si32_t)0;
    if((history == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((depth < (si32_t)1) || (steps_back < (si32_t)0) || (steps_back >= depth))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    idx = ((((head - steps_back) % depth) + depth) % depth);
    *result = history[idx];
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_fsm_concurrent_count_f(const si32_t active_mask)
{
    si32_u32_t m = (si32_u32_t)active_mask;
    si32_t n = (si32_t)0;
    while(m != 0U)
    {
        if((m & 1U) != 0U)
        {
            n++;
        }

        m >>= 1U;
    }

    return n;
}

si32_error_t si32_fsm_cyclomatic_bound_f(const si32_t state_count, const si32_t event_count, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((state_count < (si32_t)0) || (event_count < (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    *result = state_count * event_count;
    return SI32_SUCCESS;
}
