// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_array.c
 * @brief Array algorithms: binary search, prefix sums, sorting helpers, heap ops.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_array.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define ARR_I32_MAX ((si32_t)2147483647)
#define ARR_I32_MIN (((si32_t) - 2147483647) - (si32_t)1)
#define ARR_I64_MAX ((si32_i64_t)2147483647)
#define ARR_I64_MIN (((si32_i64_t) - 2147483647) - (si32_i64_t)1)

/** @brief Reverse elements in a sub-range of an array. */
static void arr_reverse_range(si32_t* const values, const si32_t begin, const si32_t end)
{
    si32_u32_t left = (si32_u32_t)begin;
    si32_u32_t right = (si32_u32_t)end;

    while(left < right)
    {
        si32_t tmp = (si32_t)0;

        right--;
        if(left >= right)
        {
            break;
        }

        tmp = values[left];
        values[left] = values[right];
        values[right] = tmp;
        left++;
    }
}

/* Lower bound: first index >= target */

/** @endcond */

si32_error_t si32_arr_lower_bound_f(const si32_t* const values, const si32_t count, const si32_t target,
                                    si32_t* const result)
{
    si32_t lo = (si32_t)0;
    si32_t hi = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    lo = (si32_t)0;
    hi = count;

    while(lo < hi)
    {
        const si32_t mid = lo + ((hi - lo) / (si32_t)2);
        if(values[mid] < target)
        {
            lo = mid + (si32_t)1;
        }

        else
        {
            hi = mid;
        }
    }

    *result = lo;
    return SI32_SUCCESS;
}

/* Upper bound: first index > target */
si32_error_t si32_arr_upper_bound_f(const si32_t* const values, const si32_t count, const si32_t target,
                                    si32_t* const result)
{
    si32_t lo = (si32_t)0;
    si32_t hi = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    lo = (si32_t)0;
    hi = count;

    while(lo < hi)
    {
        const si32_t mid = lo + ((hi - lo) / (si32_t)2);
        if(values[mid] <= target)
        {
            lo = mid + (si32_t)1;
        }

        else
        {
            hi = mid;
        }
    }

    *result = lo;
    return SI32_SUCCESS;
}

si32_error_t si32_arr_prefix_sum_f(const si32_t* const values, const si32_t count, si32_t* const output)
{
    si32_t i = (si32_t)0;
    si32_t acc = (si32_t)0;

    if((values == SI32_NULL_PTR) || (output == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    acc = (si32_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        const si32_i64_t sum = (si32_i64_t)acc + (si32_i64_t)values[i];
        if((sum > ARR_I64_MAX) || (sum < ARR_I64_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
        acc = (si32_t)sum;
        output[i] = acc;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_arr_adjacent_difference_f(const si32_t* const values, const si32_t count, si32_t* const output)
{
    si32_t i = (si32_t)0;

    if((values == SI32_NULL_PTR) || (output == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    output[0] = values[0];
    {
        si32_t prev = values[0];
        for(i = (si32_t)1; i < count; i++)
        {
            const si32_t curr = values[i];
            output[i] = curr - prev;
            prev = curr;
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_arr_merge_sorted_f(const si32_t* const left, const si32_t left_count, const si32_t* const right,
                                     const si32_t right_count, si32_t* const output, const si32_t output_count)
{
    si32_t i = (si32_t)0;
    si32_t j = (si32_t)0;
    si32_t k = (si32_t)0;

    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (output == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((left_count < (si32_t)0) || (right_count < (si32_t)0) || (output_count < left_count)
       || ((output_count - left_count) < right_count))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    i = (si32_t)0;
    j = (si32_t)0;
    k = (si32_t)0;

    while(i < left_count)
    {
        if(j >= right_count)
        {
            break;
        }

        if(left[i] <= right[j])
        {
            output[k] = left[i];
            i++;
        }

        else
        {
            output[k] = right[j];
            j++;
        }

        k++;
    }

    while(i < left_count)
    {
        output[k] = left[i];
        i++;
        k++;
    }

    while(j < right_count)
    {
        output[k] = right[j];
        j++;
        k++;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_arr_dedup_sorted_f(si32_t* const values, const si32_t count, si32_t* const unique_count)
{
    si32_t i = (si32_t)0;
    si32_t write = (si32_t)0;

    if((values == SI32_NULL_PTR) || (unique_count == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        *unique_count = (si32_t)0;
        return SI32_SUCCESS;
    }

    write = (si32_t)1;
    for(i = (si32_t)1; i < count; i++)
    {
        if(values[i] != values[write - (si32_t)1])
        {
            values[write] = values[i];
            write++;
        }
    }

    *unique_count = write;
    return SI32_SUCCESS;
}

si32_error_t si32_arr_run_length_step_f(const si32_t current_value, const si32_t next_value, si32_t* const run_length,
                                        si32_bool_t* const run_ended)
{
    if((run_length == SI32_NULL_PTR) || (run_ended == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current_value == next_value)
    {
        *run_length = *run_length + (si32_t)1;
        *run_ended = SI32_FALSE;
    }

    else
    {
        *run_length = (si32_t)1;
        *run_ended = SI32_TRUE;
    }

    return SI32_SUCCESS;
}

/* Min-heap helpers */
static void arr_heap_sift_up(si32_t* const heap, si32_t i)
{
    si32_t pos = i;
    while(pos > (si32_t)0)
    {
        const si32_t parent = (pos - (si32_t)1) / (si32_t)2;
        if(heap[pos] < heap[parent])
        {
            const si32_t tmp = heap[pos];
            heap[pos] = heap[parent];
            heap[parent] = tmp;
            pos = parent;
        }

        else
        {
            break;
        }
    }
}

/** @brief Sift-down operation for binary heap maintenance. */
static void arr_heap_sift_down(si32_t* const heap, const si32_t size)
{
    si32_t i = (si32_t)0;
    for(;;)
    {
        const si32_t left = (i * (si32_t)2) + (si32_t)1;
        const si32_t right = left + (si32_t)1;
        si32_t smallest = i;

        if((left < size) && (heap[left] < heap[smallest]))
        {
            smallest = left;
        }

        if((right < size) && (heap[right] < heap[smallest]))
        {
            smallest = right;
        }

        if(smallest != i)
        {
            const si32_t tmp = heap[i];
            heap[i] = heap[smallest];
            heap[smallest] = tmp;
            i = smallest;
        }

        else
        {
            break;
        }
    }
}

si32_error_t si32_arr_heap_push_min_f(si32_t* const heap, si32_t* const count, const si32_t capacity,
                                      const si32_t value)
{
    if((heap == SI32_NULL_PTR) || (count == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(*count >= capacity)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    heap[*count] = value;
    arr_heap_sift_up(heap, *count);
    *count = *count + (si32_t)1;
    return SI32_SUCCESS;
}

si32_error_t si32_arr_heap_pop_min_f(si32_t* const heap, si32_t* const count, si32_t* const result)
{
    if((heap == SI32_NULL_PTR) || (count == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(*count <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = heap[0];
    *count = *count - (si32_t)1;
    heap[0] = heap[*count];
    arr_heap_sift_down(heap, *count);
    return SI32_SUCCESS;
}

si32_error_t si32_arr_rotate_left_f(si32_t* const values, const si32_t count, const si32_t amount)
{
    si32_t shift = (si32_t)0;

    if(values == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    if(amount < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    shift = amount % count;
    if(shift == (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    /* Reverse rotation algorithm: O(n) time, O(1) space */
    arr_reverse_range(values, (si32_t)0, shift);
    arr_reverse_range(values, shift, count);
    arr_reverse_range(values, (si32_t)0, count);

    return SI32_SUCCESS;
}

si32_error_t si32_arr_argmin_array_f(const si32_t* const values, const si32_t count, si32_t* const result_index)
{
    si32_t i = (si32_t)0;
    si32_t best = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result_index == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    best = (si32_t)0;
    for(i = (si32_t)1; i < count; i++)
    {
        if(values[i] < values[best])
        {
            best = i;
        }
    }

    *result_index = best;
    return SI32_SUCCESS;
}

si32_error_t si32_arr_argmax_array_f(const si32_t* const values, const si32_t count, si32_t* const result_index)
{
    si32_t i = (si32_t)0;
    si32_t best = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result_index == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    best = (si32_t)0;
    for(i = (si32_t)1; i < count; i++)
    {
        if(values[i] > values[best])
        {
            best = i;
        }
    }

    *result_index = best;
    return SI32_SUCCESS;
}

si32_error_t si32_arr_binary_search_f(const si32_t* const values, const si32_t count, const si32_t target,
                                      si32_t* const result_index)
{
    si32_t lo = (si32_t)0;
    si32_t hi = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result_index == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        return SI32_ERROR_NOT_FOUND;
    }

    lo = (si32_t)0;
    hi = count;

    while(lo < hi)
    {
        const si32_t mid = lo + ((hi - lo) / (si32_t)2);
        if(values[mid] == target)
        {
            *result_index = mid;
            return SI32_SUCCESS;
        }

        if(values[mid] < target)
        {
            lo = mid + (si32_t)1;
        }

        else
        {
            hi = mid;
        }
    }

    return SI32_ERROR_NOT_FOUND;
}

SI32_ATTR_PURE si32_bool_t si32_arr_all_in_range_f(const si32_t* const values, const si32_t count, const si32_t minimum,
                                                   const si32_t maximum)
{
    si32_t i = (si32_t)0;

    if(values == SI32_NULL_PTR)
    {
        return SI32_FALSE;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if((values[i] < minimum) || (values[i] > maximum))
        {
            return SI32_FALSE;
        }
    }

    return SI32_TRUE;
}

SI32_ATTR_PURE si32_bool_t si32_arr_any_of_range_f(const si32_t* const values, const si32_t count, const si32_t minimum,
                                                   const si32_t maximum)
{
    si32_t i = (si32_t)0;

    if(values == SI32_NULL_PTR)
    {
        return SI32_FALSE;
    }

    for(i = (si32_t)0; i < count; i++)
    {
        if((values[i] >= minimum) && (values[i] <= maximum))
        {
            return SI32_TRUE;
        }
    }

    return SI32_FALSE;
}

si32_error_t si32_arr_sum_array_sat_f(const si32_t* const values, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t acc = (si32_t)0;

    if((values == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count <= (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    acc = (si32_t)0;
    for(i = (si32_t)0; i < count; i++)
    {
        si32_i64_t next = (si32_i64_t)acc + (si32_i64_t)values[i];

        if(next > ARR_I64_MAX)
        {
            acc = ARR_I32_MAX;
        }

        else if(next < ARR_I64_MIN)
        {
            acc = ARR_I32_MIN;
        }

        else
        {
            acc = (si32_t)next;
        }
    }

    *result = acc;
    return SI32_SUCCESS;
}
