// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_buffer.c
 * @brief Buffer safety and ABI-width size helpers.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_buffer.h"
#include "si32_types.h"

/* si32_size_t is unsigned, so overflow = result < either operand */

si32_error_t si32_buf_size_add_checked_f(const si32_size_t left, const si32_size_t right, si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(left > (~right))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = left + right;
    return SI32_SUCCESS;
}

si32_error_t si32_buf_size_sub_checked_f(const si32_size_t left, const si32_size_t right, si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(right > left)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = left - right;
    return SI32_SUCCESS;
}

si32_error_t si32_buf_size_mul_checked_f(const si32_size_t left, const si32_size_t right, si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((left != (si32_size_t)0) && (right > (~(si32_size_t)0) / left))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = left * right;
    return SI32_SUCCESS;
}

si32_error_t si32_buf_size_align_up_f(const si32_size_t value, const si32_size_t alignment, si32_size_t* const result)
{
    si32_size_t rem = (si32_size_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(alignment == (si32_size_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    rem = value % alignment;
    if(rem == (si32_size_t)0)
    {
        *result = value;
        return SI32_SUCCESS;
    }
    {
        const si32_size_t pad = alignment - rem;
        if(pad > (~value))
        {
            return SI32_ERROR_OVERFLOW;
        }

        *result = value + pad;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_buf_size_align_down_f(const si32_size_t value, const si32_size_t alignment, si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(alignment == (si32_size_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *result = value - (value % alignment);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_buf_span_fits_f(const si32_size_t buffer_size, const si32_size_t offset,
                                                 const si32_size_t span)
{
    if(offset > buffer_size)
    {
        return SI32_FALSE;
    }

    if(span > (buffer_size - offset))
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

si32_error_t si32_buf_remaining_f(const si32_size_t buffer_size, const si32_size_t offset, si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(offset > buffer_size)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = buffer_size - offset;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_buf_slice_f(const si32_size_t buffer_size, const si32_size_t offset,
                                             const si32_size_t span, const si32_size_t slice_offset,
                                             const si32_size_t slice_size)
{
    if(offset > buffer_size)
    {
        return SI32_FALSE;
    }

    if(span > (buffer_size - offset))
    {
        return SI32_FALSE;
    }

    if(slice_offset > span)
    {
        return SI32_FALSE;
    }

    if(slice_size > (span - slice_offset))
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

si32_error_t si32_buf_advance_f(const si32_size_t offset, const si32_size_t delta, const si32_size_t buffer_size,
                                si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(delta > (~offset))
    {
        return SI32_ERROR_OVERFLOW;
    }

    if((offset + delta) > buffer_size)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = offset + delta;
    return SI32_SUCCESS;
}

si32_error_t si32_buf_stride_offset_f(const si32_size_t index, const si32_size_t stride, const si32_size_t base_offset,
                                      si32_size_t* const result)
{
    si32_size_t prod = (si32_size_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((stride != (si32_size_t)0) && (index > (~(si32_size_t)0) / stride))
    {
        return SI32_ERROR_OVERFLOW;
    }

    prod = index * stride;
    if(prod > (~base_offset))
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = prod + base_offset;
    return SI32_SUCCESS;
}

si32_error_t si32_buf_ring_index_advance_f(const si32_size_t index, const si32_size_t delta, const si32_size_t capacity,
                                           si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity == (si32_size_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(index >= capacity)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (index + (delta % capacity)) % capacity;
    return SI32_SUCCESS;
}

si32_error_t si32_buf_ring_distance_f(const si32_size_t from_index, const si32_size_t to_index,
                                      const si32_size_t capacity, si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(capacity == (si32_size_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(from_index >= capacity)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(to_index >= capacity)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = (to_index >= from_index) ? (to_index - from_index) : (capacity - from_index + to_index);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_buf_copy_span_fits_f(const si32_size_t dst_size, const si32_size_t dst_offset,
                                                      const si32_size_t src_size, const si32_size_t src_offset,
                                                      const si32_size_t count)
{
    if(dst_offset > dst_size)
    {
        return SI32_FALSE;
    }

    if(count > (dst_size - dst_offset))
    {
        return SI32_FALSE;
    }

    if(src_offset > src_size)
    {
        return SI32_FALSE;
    }

    if(count > (src_size - src_offset))
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

si32_error_t si32_buf_window_count_f(const si32_size_t total_size, const si32_size_t window_size,
                                     const si32_size_t step, si32_size_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((window_size == (si32_size_t)0) || (step == (si32_size_t)0))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    if(total_size < window_size)
    {
        *result = (si32_size_t)0;
        return SI32_SUCCESS;
    }

    *result = ((total_size - window_size) / step) + (si32_size_t)1;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_buf_regions_overlap_f(const si32_size_t base_a, const si32_size_t size_a,
                                                       const si32_size_t base_b, const si32_size_t size_b)
{
    if((size_a == (si32_size_t)0) || (size_b == (si32_size_t)0))
    {
        return SI32_FALSE;
    }

    /* overlap if NOT (a ends before b starts OR b ends before a starts) */
    if((base_a + size_a) <= base_b)
    {
        return SI32_FALSE;
    }

    if((base_b + size_b) <= base_a)
    {
        return SI32_FALSE;
    }

    return SI32_TRUE;
}

si32_error_t si32_buf_2d_offset_f(const si32_t row, const si32_t col, const si32_t rows, const si32_t cols,
                                  si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((rows <= (si32_t)0) || (cols <= (si32_t)0))
    {
        return SI32_ERROR_DOMAIN;
    }

    if((row < (si32_t)0) || (row >= rows))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if((col < (si32_t)0) || (col >= cols))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    {
        si32_i64_t offset = ((si32_i64_t)row * (si32_i64_t)cols) + (si32_i64_t)col;
        if(offset > (si32_i64_t)2147483647)
        {
            return SI32_ERROR_OVERFLOW;
        }

        *result = (si32_t)offset;
    }
    return SI32_SUCCESS;
}

si32_error_t si32_buf_hwm_update_f(si32_t* const hwm, const si32_t current)
{
    if(hwm == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current > *hwm)
    {
        *hwm = current;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_buf_lwm_update_f(si32_t* const lwm, const si32_t current)
{
    if(lwm == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(current < *lwm)
    {
        *lwm = current;
    }

    return SI32_SUCCESS;
}

si32_error_t si32_buf_block_count_f(const si32_size_t byte_count, const si32_size_t block_size, si32_t* const blocks,
                                    si32_t* const remainder)
{
    si32_size_t block_count_size = (si32_size_t)0U;
    si32_size_t remainder_size = (si32_size_t)0U;
    si32_ssize_t block_count_signed = (si32_ssize_t)0;
    si32_ssize_t remainder_signed = (si32_ssize_t)0;

    if(remainder == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }


    if(blocks == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(block_size == (si32_size_t)0)
    {
        return SI32_ERROR_DOMAIN;
    }

    block_count_size = byte_count / block_size;
    remainder_size = byte_count % block_size;

    if((block_count_size > (si32_size_t)2147483647) || (remainder_size > (si32_size_t)2147483647))
    {
        return SI32_ERROR_OVERFLOW;
    }

    block_count_signed = (si32_ssize_t)block_count_size;
    remainder_signed = (si32_ssize_t)remainder_size;

    *blocks = (si32_t)block_count_signed;
    *remainder = (si32_t)remainder_signed;

    return SI32_SUCCESS;
}
