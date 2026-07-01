// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_network.c
 * @brief Network protocol utilities: IPv4, TCP, UDP, checksums, hashing, rate limiting.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_network.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_net_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_i32_t si32_net_i32_from_u32_f(const si32_u32_t value)
{
    return (si32_i32_t)value;
}

SI32_ATTR_CONST si32_t si32_net_ipv4_pack_f(const si32_u8_t a, const si32_u8_t b, const si32_u8_t c, const si32_u8_t d)
{
    return si32_net_from_u32_f(((si32_u32_t)a << 24U) | ((si32_u32_t)b << 16U) | ((si32_u32_t)c << 8U) | (si32_u32_t)d);
}

si32_error_t si32_net_ipv4_octet_f(const si32_t addr, const si32_t index, si32_u8_t* const result)
{
    si32_u32_t shift = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((index < (si32_t)0) || (index > (si32_t)3))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    shift = ((si32_u32_t)3U - (si32_u32_t)index) * 8U;
    *result = (si32_u8_t)(((si32_u32_t)addr >> shift) & 0xFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_net_ipv4_prefix_to_mask_f(const si32_t prefix_len, si32_t* const mask)
{
    if(mask == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((prefix_len < (si32_t)0) || (prefix_len > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(prefix_len == (si32_t)0)
    {
        *mask = (si32_t)0;
        return SI32_SUCCESS;
    }

    *mask = si32_net_from_u32_f(0xFFFFFFFFU << (((si32_u32_t)32U) - (si32_u32_t)prefix_len));
    return SI32_SUCCESS;
}

si32_error_t si32_net_ipv4_mask_to_prefix_f(const si32_t mask, si32_t* const prefix_len)
{
    si32_u32_t m = (si32_u32_t)0U;
    si32_t n = (si32_t)0;
    if(prefix_len == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    m = (si32_u32_t)mask;
    n = (si32_t)0;
    while(n < (si32_t)32)
    {
        if((m & 0x80000000U) == 0U)
        {
            break;
        }

        m <<= 1U;
        n++;
    }

    if(m != 0U)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    *prefix_len = n;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_net_ipv4_network_f(const si32_t addr, const si32_t mask)
{
    return si32_net_from_u32_f((si32_u32_t)addr & (si32_u32_t)mask);
}

SI32_ATTR_CONST si32_t si32_net_ipv4_broadcast_f(const si32_t addr, const si32_t mask)
{
    return si32_net_from_u32_f((si32_u32_t)addr | ~(si32_u32_t)mask);
}

SI32_ATTR_CONST si32_bool_t si32_net_ipv4_in_subnet_f(const si32_t addr, const si32_t network, const si32_t prefix)
{
    si32_t mask = (si32_t)0;
    if(si32_net_ipv4_prefix_to_mask_f(prefix, &mask) != SI32_SUCCESS)
    {
        return SI32_FALSE;
    }

    return (si32_net_ipv4_network_f(addr, mask) == si32_net_ipv4_network_f(network, mask)) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_unicast_f(const si32_t addr)
{
    si32_u32_t a = (si32_u32_t)addr;
    if((a >> 24U) == 127U)
    {
        return SI32_FALSE;
    } /* loopback */
    if((a >> 28U) >= 14U)
    {
        return SI32_FALSE;
    } /* multicast (224+) or reserved (240+) */
    return SI32_TRUE;
}

SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_private_f(const si32_t addr)
{
    si32_u32_t a = (si32_u32_t)addr;
    if((a >> 24U) == 10U)
    {
        return SI32_TRUE;
    } /* 10.0.0.0/8 */
    if((a >> 20U) == 0xAC1U)
    {
        return SI32_TRUE;
    } /* 172.16.0.0/12 */
    if((a >> 16U) == 0xC0A8U)
    {
        return SI32_TRUE;
    } /* 192.168.0.0/16 */
    return SI32_FALSE;
}

si32_error_t si32_net_ipv4_ttl_decrement_f(const si32_t ttl, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(ttl <= (si32_t)0)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = ttl - (si32_t)1;
    return SI32_SUCCESS;
}

/* One's complement addition (for Internet checksum) */
SI32_ATTR_CONST si32_t si32_net_ones_complement_add_f(const si32_t acc, const si32_t word)
{
    si32_u32_t a = (si32_u32_t)acc & 0xFFFFU;
    si32_u32_t w = (si32_u32_t)word & 0xFFFFU;
    si32_u32_t s = a + w;
    s = (s & 0xFFFFU) + (s >> 16U);
    return (si32_t)s;
}

SI32_ATTR_CONST si32_t si32_net_ones_complement_fold_f(const si32_t acc)
{
    si32_u32_t a = (si32_u32_t)acc;
    a = (a & 0xFFFFU) + (a >> 16U);
    a = (a & 0xFFFFU) + (a >> 16U);
    return (si32_t)a;
}

SI32_ATTR_CONST si32_t si32_net_inet_checksum_final_f(const si32_t acc)
{
    const si32_u32_t folded = (si32_u32_t)si32_net_ones_complement_fold_f(acc);
    return si32_net_from_u32_f((~folded) & 0xFFFFU);
}

/* CRC-32C step (Castagnoli, same as in si32_error_coding but standalone) */
SI32_ATTR_CONST si32_t si32_net_crc32c_step_f(const si32_t crc, const si32_u8_t byte)
{
    si32_u32_t c = (si32_u32_t)crc;
    si32_u32_t i = (si32_u32_t)0U;
    si32_u32_t b = (si32_u32_t)byte;
    c ^= b;
    for(i = 0U; i < 8U; i++)
    {
        c = ((c & 1U) != 0U) ? ((c >> 1U) ^ 0x82F63B78U) : (c >> 1U);
    }

    return (si32_t)c;
}

/* TCP sequence number comparison (modular arithmetic) */
SI32_ATTR_CONST si32_comparison_t si32_net_tcp_seq_cmp_f(const si32_t a, const si32_t b)
{
    si32_i32_t diff = si32_net_i32_from_u32_f((si32_u32_t)a - (si32_u32_t)b);
    if(diff == 0)
    {
        return SI32_EQUAL;
    }

    if(diff > 0)
    {
        return SI32_GREATER;
    }

    return SI32_LESS;
}

/* TCP in-window check: seq in [start, start+window) */
SI32_ATTR_CONST si32_bool_t si32_net_tcp_in_window_f(const si32_t seq, const si32_t start, const si32_t window)
{
    si32_u32_t s = (si32_u32_t)seq;
    si32_u32_t st = (si32_u32_t)start;
    si32_u32_t d = s - st;
    return (d < (si32_u32_t)window) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_net_port_valid_f(const si32_t port)
{
    return ((port >= (si32_t)1) && (port <= (si32_t)65535)) ? SI32_TRUE : SI32_FALSE;
}

/* Port class: 0=well-known (<1024), 1=registered (1024-49151), 2=dynamic (49152+) */
SI32_ATTR_CONST si32_t si32_net_port_class_f(const si32_t port)
{
    if((port < (si32_t)0) || (port > (si32_t)65535))
    {
        return (si32_t)(-1);
    }

    if(port < (si32_t)1024)
    {
        return (si32_t)0;
    }

    if(port < (si32_t)49152)
    {
        return (si32_t)1;
    }

    return (si32_t)2;
}

/* Extract VLAN VID from 802.1Q tag */
si32_error_t si32_net_vlan_vid_f(const si32_t tag, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_net_from_u32_f((si32_u32_t)tag & 0xFFFU);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_net_vlan_pcp_f(const si32_t tag)
{
    return si32_net_from_u32_f(((si32_u32_t)tag >> 13U) & 0x7U);
}

si32_error_t si32_net_vlan_tag_pack_f(const si32_t vid, const si32_t pcp, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((vid < (si32_t)0) || (vid > (si32_t)4095))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if((pcp < (si32_t)0) || (pcp > (si32_t)7))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = si32_net_from_u32_f(((si32_u32_t)pcp << 13U) | (si32_u32_t)vid);
    return SI32_SUCCESS;
}

/* Toeplitz hash step */
SI32_ATTR_CONST si32_t si32_net_toeplitz_step_f(const si32_t hash, const si32_t key_word, const si32_t input_bit)
{
    si32_u32_t h = (si32_u32_t)hash;
    if(input_bit != (si32_t)0)
    {
        h ^= (si32_u32_t)key_word;
    }

    return (si32_t)h;
}

/* Jenkins one-at-a-time hash step */
SI32_ATTR_CONST si32_t si32_net_joaat_step_f(const si32_t hash, const si32_u8_t byte)
{
    si32_u32_t h = (si32_u32_t)hash;
    h += (si32_u32_t)byte;
    h += h << 10U;
    h ^= h >> 6U;
    return (si32_t)h;
}

/* Bloom filter index: hash modulo filter_bits */
si32_error_t si32_net_bloom_index_f(const si32_t hash, const si32_t filter_bits, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(filter_bits <= (si32_t)0)
    {
        return SI32_ERROR_DIVIDE_BY_ZERO;
    }

    *result = si32_net_from_u32_f((si32_u32_t)hash % (si32_u32_t)filter_bits);
    return SI32_SUCCESS;
}

/* Leaky bucket: consume tokens */
si32_error_t si32_net_leaky_bucket_consume_f(si32_t* const tokens, const si32_t max_tokens, const si32_t refill,
                                             const si32_t cost)
{
    si32_t new_tokens = (si32_t)0;
    if(tokens == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(cost < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    new_tokens = *tokens + refill;
    if(new_tokens > max_tokens)
    {
        new_tokens = max_tokens;
    }

    if(new_tokens < cost)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *tokens = new_tokens - cost;
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_net_token_bucket_refill_f(const si32_t tokens, const si32_t max, const si32_t add)
{
    si32_i64_t r = (si32_i64_t)tokens + (si32_i64_t)add;
    if(r > (si32_i64_t)max)
    {
        return max;
    }
    return (si32_t)r;
}

SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_multicast_f(const si32_t addr)
{
    return (((si32_u32_t)addr >> 28U) == 0xEU) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_loopback_f(const si32_t addr)
{
    return (((si32_u32_t)addr >> 24U) == 127U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_link_local_f(const si32_t addr)
{
    return (((si32_u32_t)addr >> 16U) == 0xA9FEU) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_net_ipv4_host_count_f(const si32_t prefix, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((prefix < (si32_t)0) || (prefix > (si32_t)32))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    if(prefix >= (si32_t)31)
    {
        *result = (prefix == (si32_t)32) ? (si32_t)1 : (si32_t)0;
        return SI32_SUCCESS;
    }

    if(prefix < (si32_t)2)
    {
        return SI32_ERROR_OVERFLOW;
    }

    *result = si32_net_from_u32_f(((si32_u32_t)1U << (((si32_u32_t)32U) - (si32_u32_t)prefix)) - 2U);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_t si32_net_dscp_class_f(const si32_t tos_byte)
{
    return si32_net_from_u32_f(((si32_u32_t)tos_byte >> 2U) & 0x3FU);
}

SI32_ATTR_CONST si32_t si32_net_ecn_field_f(const si32_t tos_byte)
{
    return si32_net_from_u32_f((si32_u32_t)tos_byte & 0x3U);
}

/* EWMA RTT: srtt = srtt * (1 - 1/8) + sample * (1/8) */
SI32_ATTR_CONST si32_t si32_net_rtt_ewma_step_f(const si32_t srtt, const si32_t rtt_sample, const si32_t alpha_shift)
{
    si32_i64_t divisor = (si32_i64_t)0;
    si32_t i = (si32_t)0;
    si32_t shift = (alpha_shift >= (si32_t)0) ? alpha_shift : (si32_t)3;
    if(shift > (si32_t)30)
    {
        shift = (si32_t)30;
    }

    divisor = (si32_i64_t)1;
    for(i = (si32_t)0; i < shift; i++)
    {
        divisor *= (si32_i64_t)2;
    }

    return (si32_t)((si32_i64_t)srtt - ((si32_i64_t)srtt / divisor) + ((si32_i64_t)rtt_sample / divisor));
}

/* TCP window scaling */
SI32_ATTR_CONST si32_t si32_net_tcp_window_scale_f(const si32_t window, const si32_t shift)
{
    if((shift < (si32_t)0) || (shift > (si32_t)14))
    {
        return window;
    }

    return si32_net_from_u32_f((si32_u32_t)window << (si32_u32_t)shift);
}

SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_reserved_f(const si32_t addr)
{
    si32_u32_t a = (si32_u32_t)addr;
    /* Class E: 240.0.0.0/4 (1111xxxx) */
    if((a >> 28U) == 0xFU)
    {
        return SI32_TRUE;
    }

    /* Loopback: 127.0.0.0/8 */
    if(((a >> 24U) & 0xFFU) == 127U)
    {
        return SI32_TRUE;
    }

    /* Link-local: 169.254.0.0/16 */
    if((a >> 16U) == 0xA9FEU)
    {
        return SI32_TRUE;
    }

    /* Private: 10.0.0.0/8 */
    if(((a >> 24U) & 0xFFU) == 10U)
    {
        return SI32_TRUE;
    }

    /* Private: 172.16.0.0/12 */
    if((a >> 20U) == 0xAC1U)
    {
        return SI32_TRUE;
    }

    /* Private: 192.168.0.0/16 */
    if((a >> 16U) == 0xC0A8U)
    {
        return SI32_TRUE;
    }

    /* Multicast: 224.0.0.0/4 (1110xxxx) */
    if((a >> 28U) == 0xEU)
    {
        return SI32_TRUE;
    }

    return SI32_FALSE;
}

/* IPv4 class: A(1), B(2), C(3), D(4=multicast), E(5=reserved) */
SI32_ATTR_CONST si32_t si32_net_ipv4_class_f(const si32_t addr)
{
    si32_u32_t a = (si32_u32_t)addr >> 24U;
    if((a & 0x80U) == 0U)
    {
        return (si32_t)1;
    }

    if((a & 0xC0U) == 0x80U)
    {
        return (si32_t)2;
    }

    if((a & 0xE0U) == 0xC0U)
    {
        return (si32_t)3;
    }

    if((a & 0xF0U) == 0xE0U)
    {
        return (si32_t)4;
    }

    return (si32_t)5;
}

si32_error_t si32_net_ipv4_fragment_offset_f(const si32_t flags_fragment, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_net_from_u32_f((si32_u32_t)flags_fragment & 0x1FFFU);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_net_ipv4_more_fragments_f(const si32_t flags_fragment)
{
    return (((si32_u32_t)flags_fragment & 0x2000U) != 0U) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_net_udp_length_ok_f(const si32_t total_length, const si32_t payload_length)
{
    /* UDP header is 8 bytes; total = header + payload */
    return ((total_length >= (si32_t)8) && (total_length == (payload_length + (si32_t)8))) ? SI32_TRUE : SI32_FALSE;
}

SI32_ATTR_CONST si32_bool_t si32_net_tcp_ack_in_window_f(const si32_t ack, const si32_t snd_una, const si32_t snd_nxt)
{
    return ((si32_net_tcp_seq_cmp_f(ack, snd_una) != SI32_LESS)
            && (si32_net_tcp_seq_cmp_f(ack, snd_nxt) != SI32_GREATER))
               ? SI32_TRUE
               : SI32_FALSE;
}

si32_error_t si32_net_rto_step_f(const si32_t srtt, const si32_t rttvar, const si32_t sample, si32_t* const result)
{
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    /* Simplified Van Jacobson RTO: srtt + 4*rttvar */
    (void)sample;
    *result = (srtt + (4 * rttvar));
    return SI32_SUCCESS;
}

si32_error_t si32_net_rfc1982_serial_cmp_f(const si32_t a, const si32_t b, const si32_t serial_bits,
                                           si32_comparison_t* const result)
{
    si32_u32_t half = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((serial_bits <= (si32_t)0) || (serial_bits > (si32_t)31))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    half = (si32_u32_t)1U << ((si32_u32_t)serial_bits - 1U);
    if((si32_u32_t)a == (si32_u32_t)b)
    {
        *result = SI32_EQUAL;
    }

    else if(((si32_u32_t)a - (si32_u32_t)b) < half)
    {
        *result = SI32_GREATER;
    }

    else
    {
        *result = SI32_LESS;
    }

    return SI32_SUCCESS;
}

/* 5-tuple flow hash step (FNV-inspired) */
SI32_ATTR_CONST si32_t si32_net_flow_hash_5tuple_step_f(const si32_t hash, const si32_t word)
{
    si32_u32_t h = (si32_u32_t)hash;
    h ^= (si32_u32_t)word;
    h += h << 3U;
    h ^= h >> 11U;
    h += h << 15U;
    return (si32_t)h;
}
