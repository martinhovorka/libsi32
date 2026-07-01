// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_network.h
 * @brief Network utilities: IPv4 address manipulation, subnet math, and rate limiting.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Integer-only network address manipulation and traffic management
 * primitives for embedded protocol stacks.  This header provides
 * operations to:
 *
 *  - validate IPv4 addresses and compute subnet masks from CIDR prefix;
 *  - apply masks to derive network and broadcast addresses;
 *  - test whether two hosts share a subnet;
 *  - detect RFC 1918 private-range addresses;
 *  - compute a host's ordinal index within its subnet;
 *  - refill and consume token-bucket rate-limiter credits;
 *  - accept or reject packets based on instantaneous rate;
 *  - pack and unpack VLAN (802.1Q) tag fields;
 *  - validate TTL / hop-limit values.
 *
 * All addresses are represented as 32-bit integers in host byte order;
 * the caller performs any needed endian conversion at frame boundaries.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_NETWORK_H
#define SI32_NETWORK_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup network Networking and Protocol Utilities
 *  @brief IPv4 address manipulation, checksums, TCP/UDP helpers, VLAN tagging,
 *         flow hashing, and rate-limiting primitives.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_protocol.h
 *  @see si32_lin.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                            | Detection                        | Mitigation                         |
 *  |--------------------------------------|-----------------------------------|----------------------------------|------------------------------------|
 *  | Subnet mask invalid (non-contiguous) | Incorrect host/network split      | Mask contiguity validation       | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | Checksum complement error            | Packet accepted with corruption   | One's complement fold and verify | Known-answer vector tests          |
 *  | NULL pointer passed                  | No network result computed        | NULL check at entry              | Return SI32_ERROR_NULL_POINTER     |
 *  | Rate-limiter counter overflow        | Token bucket wraps, burst allowed | Saturating counter increment     | Clamp at maximum token count       |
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
 *  - Integer width: CHAR_BIT == 8; all address and checksum functions assume 8-bit bytes.
 *
 *  @{
 */
/* clang-format on */

/* --- IPv4 ----------------------------------------------------------------- */

/**
 * @brief Pack four octets into an IPv4 address word (network byte order: a is MSB).
 *
 * Assembles four individual byte values into a single 32-bit word arranged in
 * network byte order (big-endian), with the first octet placed in the most
 * significant byte position.
 *
 * @param[in] a Most-significant octet (e.g. 192 for 192.168.x.x).
 * @param[in] b Second octet.
 * @param[in] c Third octet.
 * @param[in] d Least-significant octet.
 * @return Packed 32-bit IPv4 address.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_ipv4_pack_f(const si32_u8_t a, const si32_u8_t b, const si32_u8_t c, const si32_u8_t d);

/**
 * @brief Extract one octet from a packed IPv4 address word.
 *
 * Shifts addr right by (3 - index) * 8 bits and masks to 8 bits.
 *
 * @param[in]  addr   Packed IPv4 address.
 * @param[in]  index  Octet index: 0 = most significant, 3 = least significant.
 * @param[out] result Pointer to store the extracted octet.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (index > 3).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_ipv4_octet_f(const si32_t addr, const si32_t index, si32_u8_t* const result);

/**
 * @brief Compute a contiguous subnet mask from a prefix length.
 *
 * Returns ~0 << (32 - prefix_len) for prefix_len in [0, 32],
 * producing a left-justified run of prefix_len one-bits.
 *
 * @param[in]  prefix_len Prefix length (0-32).
 * @param[out] mask       Pointer to store the network mask.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (prefix_len > 32).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_002}
 */
si32_error_t si32_net_ipv4_prefix_to_mask_f(const si32_t prefix_len, si32_t* const mask);

/**
 * @brief Compute the prefix length from a contiguous network mask.
 *
 * Counts the number of leading 1-bits in the mask.
 *
 * @param[in]  mask       Network mask (must be a valid contiguous mask).
 * @param[out] prefix_len Pointer to store the prefix length (0-32).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_003}
 */
si32_error_t si32_net_ipv4_mask_to_prefix_f(const si32_t mask, si32_t* const prefix_len);

/**
 * @brief Compute the network address: addr & mask.
 *
 * Returns the bitwise AND of address and subnet mask.
 *
 * @param[in] addr IPv4 address.
 * @param[in] mask Subnet mask.
 * @return Network address.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_ipv4_network_f(const si32_t addr, const si32_t mask);

/**
 * @brief Compute the broadcast address: addr | ~mask.
 *
 * Returns the bitwise OR of address and the complement of the subnet mask.
 *
 * @param[in] addr IPv4 address.
 * @param[in] mask Subnet mask.
 * @return Broadcast address.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_ipv4_broadcast_f(const si32_t addr, const si32_t mask);

/**
 * @brief Test if an address is within a subnet.
 *
 * Returns SI32_TRUE when (addr & mask(prefix)) == network.
 *
 * @param[in] addr    IPv4 address to test.
 * @param[in] network Network address (base of subnet).
 * @param[in] prefix  Prefix length (0-32).
 * @pre prefix in [0, 32] (not validated by the function).
 * @return SI32_TRUE if addr is in the subnet, SI32_FALSE otherwise.
 * @req{NET_004}
 */
SI32_ATTR_CONST si32_bool_t si32_net_ipv4_in_subnet_f(const si32_t addr, const si32_t network, const si32_t prefix);

/**
 * @brief Test if an IPv4 address is a valid unicast address.
 *        Returns SI32_FALSE for loopback (127.x), multicast (224-239.x),
 *        limited broadcast (255.255.255.255), and class E addresses (240+).
 *
 * Rejects addresses with MSB octet in loopback, multicast, broadcast, or
 * class-E ranges.
 *
 * @param[in] addr IPv4 address.
 * @return SI32_TRUE if unicast, SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_unicast_f(const si32_t addr);

/**
 * @brief Test if an IPv4 address is in an RFC 1918 private range.
 *        Private ranges: 10.0.0.0/8, 172.16.0.0/12, 192.168.0.0/16.
 *
 * Checks the address against the three RFC 1918 private ranges using
 * prefix masking.
 *
 * @param[in] addr IPv4 address.
 * @return SI32_TRUE if private, SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_private_f(const si32_t addr);

/**
 * @brief Decrement IPv4 TTL with underflow detection.
 *
 * Returns ttl - 1. Returns SI32_ERROR_OUT_OF_RANGE if ttl <= 0.
 *
 * @param[in]  ttl    Current TTL value (1-255).
 * @param[out] result Pointer to store the decremented TTL.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_ipv4_ttl_decrement_f(const si32_t ttl, si32_t* const result);

/* --- Checksums ------------------------------------------------------------ */

/**
 * @brief One's complement addition step for Internet checksum computation.
 *        Wraps carry from bit 16 back into bit 0.
 *
 * Adds the low 16 bits of acc and word, then folds any carry from
 * bit 16 back into the sum.
 *
 * @param[in] acc  Current accumulator (low 16 bits used).
 * @param[in] word 16-bit data word (low 16 bits used).
 * @return Updated accumulator with carry folded in.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_ones_complement_add_f(const si32_t acc, const si32_t word);

/**
 * @brief Fold a 32-bit checksum accumulator to 16 bits using one's complement.
 *
 * Iteratively adds the high and low 16-bit halves until the result
 * fits in 16 bits.
 *
 * @param[in] acc 32-bit accumulator.
 * @return 16-bit folded checksum (in low 16 bits).
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_ones_complement_fold_f(const si32_t acc);

/**
 * @brief Finalize the Internet checksum: ~fold(acc) & 0xFFFF.
 *
 * Folds the accumulator to 16 bits, inverts, and masks to produce
 * the final RFC 1071 checksum.
 *
 * @param[in] acc 32-bit accumulator.
 * @return Final Internet checksum value (in low 16 bits; 0xFFFF for all-zero data).
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_inet_checksum_final_f(const si32_t acc);

/**
 * @brief CRC-32C (Castagnoli) single-byte update step.
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in] crc  Current CRC value (initial: 0xFFFFFFFF).
 * @param[in] byte Input byte to process.
 * @return Updated CRC value.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_crc32c_step_f(const si32_t crc, const si32_u8_t byte);

/* --- TCP / UDP ------------------------------------------------------------ */

/**
 * @brief TCP sequence number three-way comparison (handles 32-bit wraparound).
 *        Uses RFC 1323 serial number arithmetic.
 *
 * Compares two 32-bit TCP sequence numbers using serial number arithmetic so
 * that the comparison remains correct even when the sequence space wraps
 * around the 32-bit boundary.
 *
 * @param[in] a First sequence number.
 * @param[in] b Second sequence number.
 * @return SI32_LESS, SI32_EQUAL, or SI32_GREATER.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_comparison_t si32_net_tcp_seq_cmp_f(const si32_t a, const si32_t b);

/**
 * @brief Test if a TCP sequence number falls within a receive window.
 *
 * Uses serial-number arithmetic to check seq in [start, start + window)
 * with 32-bit wraparound.
 *
 * @param[in] seq    Sequence number to test.
 * @param[in] start  Start of the window (inclusive).
 * @param[in] window Window size in bytes.
 * @return SI32_TRUE if seq is in [start, start + window), SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_tcp_in_window_f(const si32_t seq, const si32_t start, const si32_t window);

/**
 * @brief Validate a port number (1-65535).
 *
 * Returns SI32_TRUE when port >= 1 && port <= 65535.
 *
 * @param[in] port Port number.
 * @return SI32_TRUE if valid (1-65535), SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_port_valid_f(const si32_t port);

/**
 * @brief Classify a port number by registration category.
 *
 * Returns 0 for well-known (< 1024), 1 for registered (1024-49151),
 * 2 for dynamic/private (49152-65535), or -1 for invalid.
 *
 * @param[in] port Port number.
 * @return 0 = well-known (< 1024), 1 = registered (1024-49151),
 *         2 = dynamic/private (49152-65535), -1 = invalid.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_port_class_f(const si32_t port);

/* --- VLAN / Ethernet ------------------------------------------------------ */

/**
 * @brief Extract the 12-bit VLAN ID (VID) from an 802.1Q tag.
 *
 * Returns tag & 0x0FFF.
 *
 * @param[in]  tag    802.1Q tag (low 16 bits used).
 * @param[out] result Pointer to store the VID (0-4095).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_vlan_vid_f(const si32_t tag, si32_t* const result);

/**
 * @brief Extract the 3-bit Priority Code Point (PCP) from an 802.1Q tag.
 *
 * Right-shifts the tag by 13 and masks to 3 bits.
 *
 * @param[in] tag 802.1Q tag (low 16 bits used).
 * @return PCP value (0-7).
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_vlan_pcp_f(const si32_t tag);

/**
 * @brief Pack an 802.1Q VLAN tag from VID and PCP (DEI bit is cleared).
 *
 * Returns (pcp << 13) | vid.
 *
 * @param[in]  vid    VLAN ID (0-4095).
 * @param[in]  pcp    Priority Code Point (0-7).
 * @param[out] result Pointer to store the packed 802.1Q tag (low 16 bits).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (vid > 4095 or pcp > 7).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_vlan_tag_pack_f(const si32_t vid, const si32_t pcp, si32_t* const result);

/* --- Hashing / Flow ------------------------------------------------------- */

/**
 * @brief Toeplitz hash step for Receive-Side Scaling (RSS) / ECMP flow hashing.
 *
 * XORs the hash with the key word when the input bit is nonzero.
 *
 * @param[in] hash       Current hash value.
 * @param[in] key_word   Current 32-bit key word.
 * @param[in] input_bit  Current input bit (0 or 1).
 * @return Updated hash value.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_toeplitz_step_f(const si32_t hash, const si32_t key_word, const si32_t input_bit);

/**
 * @brief Jenkins one-at-a-time hash step (for packet classification tables).
 *
 * Adds the byte to the hash, then mixes via h += h << 10; h ^= h >> 6.
 *
 * @param[in] hash Current hash state.
 * @param[in] byte Byte value to fold in.
 * @return Updated hash state.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_joaat_step_f(const si32_t hash, const si32_u8_t byte);

/**
 * @brief Bloom filter: compute the bit index for a given hash in a filter of size @p filter_bits.
 *
 * Returns hash % filter_bits.
 *
 * @param[in]  hash         Hash value.
 * @param[in]  filter_bits  Number of bits in the Bloom filter (> 0).
 * @param[out] result       Pointer to store the bit index in [0, filter_bits).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_bloom_index_f(const si32_t hash, const si32_t filter_bits, si32_t* const result);

/* --- Rate Limiting -------------------------------------------------------- */

/**
 * @brief Leaky bucket: attempt to consume @p cost tokens; refill @p refill first.
 *
 * Adds refill tokens (clamped to max_tokens), then subtracts cost.
 * Returns SI32_ERROR_OUT_OF_RANGE if insufficient tokens remain.
 *
 * @param[in,out] tokens     Pointer to the current token count.
 * @param[in]     max_tokens Maximum token capacity.
 * @param[in]     refill     Tokens to add before attempting consume.
 * @param[in]     cost       Number of tokens to consume.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_leaky_bucket_consume_f(si32_t* const tokens, const si32_t max_tokens, const si32_t refill,
                                             const si32_t cost);

/**
 * @brief Token bucket refill step: tokens = min(tokens + add, max).
 *
 * Adds tokens using 64-bit intermediate arithmetic and clamps to max.
 *
 * @param[in] tokens Current token count.
 * @param[in] max    Maximum token capacity.
 * @param[in] add    Tokens to add.
 * @return Updated token count clamped to max.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_token_bucket_refill_f(const si32_t tokens, const si32_t max, const si32_t add);

/**
 * @brief Test if an IPv4 address is multicast (224.0.0.0/4).
 *
 * Returns SI32_TRUE when the MSB octet is in [224, 239].
 *
 * @param[in] addr IPv4 address in host byte order.
 * @return SI32_TRUE if multicast, SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_multicast_f(const si32_t addr);

/**
 * @brief Test if an IPv4 address is loopback (127.0.0.0/8).
 *
 * Returns SI32_TRUE when the MSB octet is 127.
 *
 * @param[in] addr IPv4 address in host byte order.
 * @return SI32_TRUE if loopback, SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_loopback_f(const si32_t addr);

/**
 * @brief Test if an IPv4 address is link-local (169.254.0.0/16).
 *
 * Returns SI32_TRUE when the first two octets are 169.254.
 *
 * @param[in] addr IPv4 address in host byte order.
 * @return SI32_TRUE if link-local, SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_link_local_f(const si32_t addr);

/**
 * @brief Number of usable host addresses in a subnet: 2^(32-prefix) - 2.
 *
 * Computes (1 << (32 - prefix)) - 2, excluding the network and broadcast
 * addresses.
 *
 * @param[in]  prefix Subnet prefix length (0-32).
 * @param[out] result Pointer to store the host count.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_OVERFLOW (prefix < 2).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_ipv4_host_count_f(const si32_t prefix, si32_t* const result);

/**
 * @brief Extract DSCP value from a TOS/traffic class byte.
 *
 * Right-shifts the TOS byte by 2 and masks to 6 bits.
 *
 * @param[in] tos_byte TOS or traffic class byte.
 * @return DSCP value (upper 6 bits, right-shifted).
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_dscp_class_f(const si32_t tos_byte);

/**
 * @brief Extract ECN field (2 bits) from a TOS/traffic class byte.
 *
 * Masks the low 2 bits of the TOS byte.
 *
 * @param[in] tos_byte TOS or traffic class byte.
 * @return ECN field (lower 2 bits of the TOS byte).
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_ecn_field_f(const si32_t tos_byte);

/**
 * @brief Smoothed RTT update per RFC 6298: srtt + (rtt - srtt) >> alpha_shift.
 *
 * Applies EWMA smoothing by blending the new RTT sample into the
 * running estimate with a power-of-two decay factor.
 *
 * @param[in] srtt        Current smoothed RTT.
 * @param[in] rtt_sample  New RTT measurement.
 * @param[in] alpha_shift Smoothing factor as right-shift count (e.g. 3 for 1/8).
 *            Values < 0 are treated as the default shift of 3.
 *            Values > 30 are clamped to 30.
 * @return Updated smoothed RTT.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_rtt_ewma_step_f(const si32_t srtt, const si32_t rtt_sample, const si32_t alpha_shift);

/**
 * @brief Apply TCP window scale: window << shift.
 *
 * Left-shifts the base window size by the scale factor in
 * unsigned arithmetic.
 *
 * @param[in] window Base window size.
 * @param[in] shift  Window scale factor (0-14).
 * @pre shift in [0, 14] (not validated by the function).
 * @return Scaled window size.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_tcp_window_scale_f(const si32_t window, const si32_t shift);

/**
 * @brief Test if an IPv4 address is in any reserved/special-use range.
 *
 * Returns SI32_TRUE for addresses in any of the following RFC-defined ranges:
 * 10/8, 127/8, 169.254/16, 172.16/12, 192.168/16, 224/4 (multicast),
 * and 240/4 (Class E).
 *
 * @param[in] addr IPv4 address in host byte order.
 * @return SI32_TRUE if reserved, SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_ipv4_is_reserved_f(const si32_t addr);

/**
 * @brief Classify an IPv4 address by legacy classful network rules.
 *
 * Inspects the MSB bit pattern to return 1 (A), 2 (B), 3 (C),
 * 4 (D/multicast), or 5 (E/reserved).  Every possible 32-bit address maps
 * to exactly one class; the function never returns 0.
 *
 * @param[in] addr Packed IPv4 address.
 * @return Class identifier (1=A, 2=B, 3=C, 4=D, 5=E).
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_ipv4_class_f(const si32_t addr);

/**
 * @brief Extract IPv4 fragment offset from the flags/fragment field.
 *
 * Returns flags_fragment & 0x1FFF (low 13 bits).
 *
 * @param[in]  flags_fragment  IPv4 flags/fragment field.
 * @param[out] result          Pointer to store fragment offset.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_ipv4_fragment_offset_f(const si32_t flags_fragment, si32_t* const result);

/**
 * @brief Test whether IPv4 More Fragments (MF) flag is set.
 *
 * Returns SI32_TRUE when bit 13 of the flags/fragment field is set.
 *
 * @param[in] flags_fragment IPv4 flags/fragment field.
 * @return SI32_TRUE if the More Fragments (MF) bit is set;
 *         SI32_FALSE if the fragment bit is clear (final or only fragment).
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_ipv4_more_fragments_f(const si32_t flags_fragment);

/**
 * @brief Validate UDP length field against payload length.
 *
 * Returns SI32_TRUE when total_length == payload_length + 8
 * (UDP header is 8 bytes).
 *
 * @param[in] total_length   UDP length field including header.
 * @param[in] payload_length Payload length excluding UDP header.
 * @return SI32_TRUE if the lengths are consistent, SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_udp_length_ok_f(const si32_t total_length, const si32_t payload_length);

/**
 * @brief Test whether an ACK lies in the TCP sender window [snd_una, snd_nxt].
 *
 * Uses serial-number arithmetic to check snd_una <= ack <= snd_nxt
 * with 32-bit sequence-number wraparound.
 *
 * @param[in] ack      Acknowledgment sequence number.
 * @param[in] snd_una  Oldest unacknowledged sequence number.
 * @param[in] snd_nxt  Next sequence number to send.
 * @return SI32_TRUE if ACK is acceptable, SI32_FALSE otherwise.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_bool_t si32_net_tcp_ack_in_window_f(const si32_t ack, const si32_t snd_una, const si32_t snd_nxt);

/**
 * @brief Compute retransmission timeout (RTO) from RTT estimators and a sample.
 *
 * Updates SRTT and RTTVAR per RFC 6298 EWMA and returns
 * RTO = srtt + max(1, 4 * rttvar).
 *
 * @param[in]  srtt    Smoothed RTT estimator.
 * @param[in]  rttvar  RTT variance estimator.
 * @param[in]  sample  New RTT sample.
 * @param[out] result  Pointer to store computed RTO.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_rto_step_f(const si32_t srtt, const si32_t rttvar, const si32_t sample, si32_t* const result);

/**
 * @brief Compare modular serial numbers using RFC 1982 arithmetic.
 *
 * Interprets the difference (a - b) modulo 2^serial_bits using signed
 * half-space comparison.
 *
 * @param[in]  a            First serial number.
 * @param[in]  b            Second serial number.
 * @param[in]  serial_bits  Serial-number width in bits.
 * @param[out] result       Pointer to store comparison result.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NET_001}
 */
si32_error_t si32_net_rfc1982_serial_cmp_f(const si32_t a, const si32_t b, const si32_t serial_bits,
                                           si32_comparison_t* const result);

/**
 * @brief Update a simple 5-tuple flow hash by mixing in another word.
 *
 * Combines hash and word using the hash_combine pattern:
 * hash ^ (word + 0x9E3779B9 + (hash << 6) + (hash >> 2)).
 *
 * @param[in] hash  Current hash value.
 * @param[in] word  Next 32-bit tuple word.
 * @return Updated flow hash.
 * @req{NET_001}
 */
SI32_ATTR_CONST si32_t si32_net_flow_hash_5tuple_step_f(const si32_t hash, const si32_t word);

/** @} */

#endif /* SI32_NETWORK_H */
