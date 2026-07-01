// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_algorithm.c
 * @brief Algorithmic primitives: sorting, searching, sequence operations.
 * @version 1.0.0
 * @date 2026-05-14
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_algorithm.h"
#include "si32_types.h"

/** @cond INTERNAL */


#define ALG_I64_BOUND_MAX ((si32_i64_t)2147483647)
#define ALG_I64_BOUND_MIN (((si32_i64_t) - 2147483647) - (si32_i64_t)1)

/* Internal swap helper */
static void alg_swap(si32_t* const a, si32_t* const b)
{
    const si32_t tmp = *a;
    *a = *b;
    *b = tmp;
}

/** @brief Reverse elements in a sub-range of an array. */
static void alg_reverse_range(si32_t* const arr, const si32_t begin, const si32_t end)
{
    si32_u32_t left = (si32_u32_t)begin;
    si32_u32_t right = (si32_u32_t)end;

    while(left < right)
    {
        right--;
        if(left >= right)
        {
            break;
        }

        alg_swap(&arr[left], &arr[right]);
        left++;
    }
}

/* Sort 3 values in-place using a comparison network */

/** @endcond */

si32_error_t si32_alg_sort3_f(si32_t* const a, si32_t* const b, si32_t* const c)
{
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (c == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(*a > *b)
    {
        alg_swap(a, b);
    }

    if(*b > *c)
    {
        alg_swap(b, c);
    }

    if(*a > *b)
    {
        alg_swap(a, b);
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_u8_t si32_alg_reduce_xor_bytes_f(const si32_t a)
{
    const si32_u32_t u = (si32_u32_t)a;
    return (si32_u8_t)(((u >> 24U) ^ (u >> 16U) ^ (u >> 8U) ^ u) & 0xFFU);
}

SI32_ATTR_CONST si32_t si32_alg_reduce_add_bytes_f(const si32_t a)
{
    const si32_u32_t u = (si32_u32_t)a;
    const si32_u32_t sum = ((u >> 24U) & 0xFFU) + ((u >> 16U) & 0xFFU) + ((u >> 8U) & 0xFFU) + (u & 0xFFU);

    return (si32_t)sum;
}

si32_error_t si32_alg_sequence_arith_f(const si32_t a, const si32_t d, const si32_t n, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    {
        si32_i64_t wide = (si32_i64_t)a + ((si32_i64_t)d * (si32_i64_t)n);
        if((wide > ALG_I64_BOUND_MAX) || (wide < ALG_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }

        *result = (si32_t)wide;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_alg_sequence_geom_f(const si32_t a, const si32_t r, const si32_t n, si32_t* const result)
{
    si32_i64_t acc = (si32_i64_t)0;
    si32_t i = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    acc = (si32_i64_t)a;
    for(i = (si32_t)0; i < n; i++)
    {
        acc = acc * (si32_i64_t)r;
        if((acc > ALG_I64_BOUND_MAX) || (acc < ALG_I64_BOUND_MIN))
        {
            return SI32_ERROR_OVERFLOW;
        }
    }

    *result = (si32_t)acc;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_alg_is_palindrome10_f(const si32_t n)
{
    si32_t tmp = (si32_t)0;
    si32_t rev = (si32_t)0;
    si32_t digit = (si32_t)0;

    if(n < (si32_t)0)
    {
        return SI32_FALSE;
    }

    if((n != (si32_t)0) && (n % (si32_t)10 == (si32_t)0))
    {
        return SI32_FALSE;
    }

    tmp = n;
    rev = (si32_t)0;
    while(tmp > rev)
    {
        digit = tmp % (si32_t)10;
        rev = (rev * (si32_t)10) + digit;
        tmp /= (si32_t)10;
    }

    return ((tmp == rev) || (tmp == (rev / (si32_t)10))) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_alg_reverse_digits10_f(const si32_t n, si32_t* const result)
{
    si32_u32_t magnitude = (si32_u32_t)0U;
    si32_u64_t rev = (si32_u64_t)0U;
    const si32_u64_t limit = (n < (si32_t)0) ? 2147483648ULL : 2147483647ULL;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    magnitude = (n < (si32_t)0) ? ((si32_u32_t)0U - (si32_u32_t)n) : (si32_u32_t)n;
    rev = 0ULL;
    while(magnitude > 0U)
    {
        si32_u32_t digit_u = magnitude % 10U;

        rev = (rev * 10ULL) + (si32_u64_t)digit_u;
        if(rev > limit)
        {
            return SI32_ERROR_OVERFLOW;
        }

        magnitude /= 10U;
    }

    if(n < (si32_t)0)
    {
        *result = (si32_t)(-(si32_i64_t)rev);
    }

    else
    {
        *result = (si32_t)rev;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_alg_count_ones_range_f(const si32_t lo, const si32_t hi, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t count = (si32_t)0;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(lo > hi)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    count = (si32_t)0;
    i = lo;
    for(;;)
    {
        si32_u32_t bits_u = (si32_u32_t)0U;
        si32_u32_t v = (si32_u32_t)i;
        v = v - ((v >> 1U) & 0x55555555U);
        v = (v & 0x33333333U) + ((v >> 2U) & 0x33333333U);
        v = (v + (v >> 4U)) & 0x0F0F0F0FU;
        bits_u = (v * 0x01010101U) >> 24U;
        count += (si32_t)bits_u;
        if(i == hi)
        {
            break;
        }

        i++;
    }

    *result = count;
    return SI32_SUCCESS;
}

si32_error_t si32_alg_choose_min_bits_f(const si32_t n, si32_t* const result)
{
    si32_t bits = (si32_t)0;
    si32_u32_t v = (si32_u32_t)0U;

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)1)
    {
        *result = (si32_t)1;
        return SI32_SUCCESS;
    }

    bits = (si32_t)0;
    v = (si32_u32_t)n - 1U;
    while(v > 0U)
    {
        bits++;
        v >>= 1;
    }

    *result = bits;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_alg_signum_f(const si32_t a)
{
    if(a > (si32_t)0)
    {
        return (si32_t)1;
    }

    if(a < (si32_t)0)
    {
        return (si32_t)-1;
    }

    return (si32_t)0;
}

si32_error_t si32_alg_sort4_f(si32_t* const a, si32_t* const b, si32_t* const c, si32_t* const d)
{
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (c == SI32_NULL_PTR) || (d == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* 5-comparison network */
    if(*a > *b)
    {
        alg_swap(a, b);
    }

    if(*c > *d)
    {
        alg_swap(c, d);
    }

    if(*a > *c)
    {
        alg_swap(a, c);
    }

    if(*b > *d)
    {
        alg_swap(b, d);
    }

    if(*b > *c)
    {
        alg_swap(b, c);
    }

    return SI32_SUCCESS;
}

si32_error_t si32_alg_sort5_f(si32_t* const a, si32_t* const b, si32_t* const c, si32_t* const d, si32_t* const e)
{
    if((a == SI32_NULL_PTR) || (b == SI32_NULL_PTR) || (c == SI32_NULL_PTR) || (d == SI32_NULL_PTR)
       || (e == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* 9-comparison sorting network */
    if(*a > *b)
    {
        alg_swap(a, b);
    }

    if(*d > *e)
    {
        alg_swap(d, e);
    }

    if(*c > *e)
    {
        alg_swap(c, e);
    }

    if(*c > *d)
    {
        alg_swap(c, d);
    }

    if(*a > *d)
    {
        alg_swap(a, d);
    }

    if(*a > *c)
    {
        alg_swap(a, c);
    }

    if(*b > *e)
    {
        alg_swap(b, e);
    }

    if(*b > *d)
    {
        alg_swap(b, d);
    }

    if(*b > *c)
    {
        alg_swap(b, c);
    }

    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_u8_t si32_alg_reduce_min_bytes_f(const si32_t a)
{
    const si32_u32_t u = (si32_u32_t)a;
    si32_u32_t b0 = (u) & 0xFFU;
    const si32_u32_t b1 = (u >> 8U) & 0xFFU;
    const si32_u32_t b2 = (u >> 16U) & 0xFFU;
    const si32_u32_t b3 = (u >> 24U) & 0xFFU;
    if(b1 < b0)
    {
        b0 = b1;
    }

    if(b2 < b0)
    {
        b0 = b2;
    }

    if(b3 < b0)
    {
        b0 = b3;
    }

    return (si32_u8_t)b0;
}

SI32_ATTR_CONST si32_u8_t si32_alg_reduce_max_bytes_f(const si32_t a)
{
    const si32_u32_t u = (si32_u32_t)a;
    si32_u32_t b0 = (u) & 0xFFU;
    const si32_u32_t b1 = (u >> 8U) & 0xFFU;
    const si32_u32_t b2 = (u >> 16U) & 0xFFU;
    const si32_u32_t b3 = (u >> 24U) & 0xFFU;
    if(b1 > b0)
    {
        b0 = b1;
    }

    if(b2 > b0)
    {
        b0 = b2;
    }

    if(b3 > b0)
    {
        b0 = b3;
    }

    return (si32_u8_t)b0;
}

si32_error_t si32_alg_binary_search_step_f(const si32_t lo, const si32_t hi, const si32_t target,
                                           const si32_t mid_value, si32_t* const new_lo, si32_t* const new_hi)
{
    const si32_t mid = lo + ((hi - lo) / (si32_t)2);

    if((new_lo == SI32_NULL_PTR) || (new_hi == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(mid_value == target)
    {
        *new_lo = mid;
        *new_hi = mid;
    }

    else if(mid_value < target)
    {
        *new_lo = mid + (si32_t)1;
        *new_hi = hi;
    }

    else
    {
        *new_lo = lo;
        *new_hi = mid - (si32_t)1;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_alg_count_distinct_sorted_f(const si32_t* const arr, const si32_t n, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t count = (si32_t)0;

    if((arr == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        *result = (si32_t)0;
        return SI32_SUCCESS;
    }

    count = (si32_t)1;
    for(i = (si32_t)1; i < n; i++)
    {
        if(arr[i] != arr[i - (si32_t)1])
        {
            count++;
        }
    }

    *result = count;
    return SI32_SUCCESS;
}

si32_error_t si32_alg_insertion_sort_step_f(si32_t* const arr, const si32_t n, const si32_t pos)
{
    si32_t hole = (si32_t)0;
    si32_t key = (si32_t)0;

    if(arr == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((pos < (si32_t)1) || (pos >= n))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    key = arr[pos];
    hole = pos;
    while(hole > (si32_t)0)
    {
        si32_t prev = hole - (si32_t)1;

        if(arr[prev] <= key)
        {
            break;
        }

        arr[hole] = arr[prev];
        hole = prev;
    }

    arr[hole] = key;
    return SI32_SUCCESS;
}

si32_error_t si32_alg_partition_around_pivot_f(si32_t* const arr, const si32_t n, const si32_t pivot,
                                               si32_t* const split_index)
{
    si32_t i = (si32_t)0;
    si32_t write = (si32_t)0;

    if((arr == SI32_NULL_PTR) || (split_index == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        *split_index = (si32_t)0;
        return SI32_SUCCESS;
    }

    write = (si32_t)0;
    for(i = (si32_t)0; i < n; i++)
    {
        if(arr[i] < pivot)
        {
            alg_swap(&arr[i], &arr[write]);
            write++;
        }
    }

    *split_index = write;
    return SI32_SUCCESS;
}

si32_error_t si32_alg_merge_sorted_step_f(const si32_t* const left, const si32_t left_len, const si32_t* const right,
                                          const si32_t right_len, si32_t* const left_index, si32_t* const right_index,
                                          si32_t* const out_value)
{
    if((left == SI32_NULL_PTR) || (right == SI32_NULL_PTR) || (left_index == SI32_NULL_PTR)
       || (right_index == SI32_NULL_PTR) || (out_value == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(*left_index >= left_len)
    {
        if(*right_index >= right_len)
        {
            return SI32_ERROR_OUT_OF_RANGE;
        }

        *out_value = right[*right_index];
        *right_index = *right_index + (si32_t)1;
    }

    else if((*right_index >= right_len) || (left[*left_index] <= right[*right_index]))
    {
        *out_value = left[*left_index];
        *left_index = *left_index + (si32_t)1;
    }

    else
    {
        *out_value = right[*right_index];
        *right_index = *right_index + (si32_t)1;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_alg_heap_sift_down_f(si32_t* const arr, const si32_t n, const si32_t index)
{
    si32_t i = (si32_t)0;
    si32_t left = (si32_t)0;
    si32_t right = (si32_t)0;
    si32_t largest = (si32_t)0;

    if(arr == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((n <= (si32_t)0) || (index < (si32_t)0) || (index >= n))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    i = index;
    for(;;)
    {
        left = ((si32_t)2 * i) + (si32_t)1;
        right = ((si32_t)2 * i) + (si32_t)2;
        largest = i;

        if((left < n) && (arr[left] > arr[largest]))
        {
            largest = left;
        }

        if((right < n) && (arr[right] > arr[largest]))
        {
            largest = right;
        }

        if(largest == i)
        {
            break;
        }

        alg_swap(&arr[i], &arr[largest]);
        i = largest;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_alg_heap_sift_up_f(si32_t* const arr, const si32_t n, const si32_t index)
{
    si32_t i = (si32_t)0;

    if(arr == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((n <= (si32_t)0) || (index < (si32_t)0) || (index >= n))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    i = index;
    while(i > (si32_t)0)
    {
        const si32_t parent = (i - (si32_t)1) / (si32_t)2;
        if(arr[i] > arr[parent])
        {
            alg_swap(&arr[i], &arr[parent]);
            i = parent;
        }

        else
        {
            break;
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_alg_rotate_left_array_f(si32_t* const arr, const si32_t n, const si32_t amount)
{
    si32_t shift = (si32_t)0;

    if(arr == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(n <= (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    if(amount < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    shift = amount % n;
    if(shift == (si32_t)0)
    {
        return SI32_SUCCESS;
    }

    /* Three-reversal in-place rotation */
    alg_reverse_range(arr, (si32_t)0, shift);
    alg_reverse_range(arr, shift, n);
    alg_reverse_range(arr, (si32_t)0, n);

    return SI32_SUCCESS;
}
