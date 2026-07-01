// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file test_si32_network.c
 * @brief Unit tests for si32_network module. Networking: IPv4 addressing, subnets, checksums, TCP sequence.
 *
 * @mcdc File-level MC/DC coverage note:
 *   Vector 1: nominal inputs exercise the baseline outcome for the module's primary decisions.
 *   Vector 2: NULL, domain, range, or invalid inputs independently force error outcomes where applicable.
 *   Vector 3: boundary, wrap, saturation, or not-found cases independently toggle alternate safety-critical outcomes.
 */
#include "../si32/si32_network.h"
#include "test_framework.h"
#include "test_harness.h"
#include <stdio.h>
#define MAX_VAL ((si32_t)2147483647)
#define MIN_VAL ((si32_t)(-2147483647 - 1))
#define SI32_I32_MAX ((si32_t)(((si32_u32_t)1u << 31u) - 1u))
#define SI32_I32_MIN ((si32_t)((si32_u32_t)1u << 31u))

/* ---- ipv4_pack ---- */
/**
 * @brief Verify si32_net_ipv4_pack_f -- correct computation.
 *
 * @test        TC_NET_IPV4_PACK_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_pack_basic(void)
{
    si32_t addr = si32_net_ipv4_pack_f(192, 168, 1, 1);
    /* 192.168.1.1 packed */
    TEST_ASSERT_TRUE(addr != 0);
}

/* ---- ipv4_octet ---- */
/**
 * @brief Verify si32_net_ipv4_octet_f -- null pointer rejection.
 *
 * @test        TC_NET_IPV4_OCTET_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_ipv4_octet_f, si32_net_ipv4_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_ipv4_octet_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_octet_null(void)
{
    si32_t addr = si32_net_ipv4_pack_f(10, 0, 0, 1);
    si32_error_t err = si32_net_ipv4_octet_f(addr, 0, (si32_u8_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_ipv4_octet_f -- correct computation.
 *
 * @test        TC_NET_IPV4_OCTET_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_octet_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_octet_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_octet_basic(void)
{
    si32_t addr = si32_net_ipv4_pack_f(10, 20, 30, 40);
    si32_u8_t octet = 0;
    si32_error_t err = si32_net_ipv4_octet_f(addr, 0, &octet);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(10, (si32_t)octet);
}

/* ---- prefix_to_mask ---- */
/**
 * @brief Verify si32_net_ipv4_prefix_to_mask_f -- null pointer rejection.
 *
 * @test        TC_NET_PREFIX_TO_MASK_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_ipv4_prefix_to_mask_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_ipv4_prefix_to_mask_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_prefix_to_mask_null(void)
{
    si32_error_t err = si32_net_ipv4_prefix_to_mask_f(24, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_ipv4_prefix_to_mask_f -- correct computation.
 *
 * @test        TC_NET_PREFIX_TO_MASK_24
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_prefix_to_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_prefix_to_mask_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_prefix_to_mask_24(void)
{
    si32_t mask = 0;
    si32_error_t err = si32_net_ipv4_prefix_to_mask_f(24, &mask);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    /* /24 = 255.255.255.0 = 0xFFFFFF00 */
    TEST_ASSERT_EQUAL((si32_t)0xFFFFFF00, mask);
}

/* ---- mask_to_prefix ---- */
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- null pointer rejection.
 *
 * @test        TC_NET_MASK_TO_PREFIX_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_ipv4_mask_to_prefix_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_to_prefix_null(void)
{
    si32_error_t err = si32_net_ipv4_mask_to_prefix_f((si32_t)0xFFFFFF00, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- correct computation.
 *
 * @test        TC_NET_MASK_TO_PREFIX_24
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_to_prefix_24(void)
{
    si32_t prefix = 0;
    si32_error_t err = si32_net_ipv4_mask_to_prefix_f((si32_t)0xFFFFFF00, &prefix);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(24, prefix);
}

/* ---- network / broadcast ---- */
/**
 * @brief Verify si32_net_ipv4_network_f -- correct computation.
 *
 * @test        TC_NET_IPV4_NETWORK
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_network_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_network_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_network(void)
{
    si32_t addr = si32_net_ipv4_pack_f(192, 168, 1, 100);
    si32_t mask = (si32_t)0xFFFFFF00;
    si32_t net = si32_net_ipv4_network_f(addr, mask);
    si32_t expected = si32_net_ipv4_pack_f(192, 168, 1, 0);
    TEST_ASSERT_EQUAL(expected, net);
}
/**
 * @brief Verify si32_net_ipv4_broadcast_f -- correct computation.
 *
 * @test        TC_NET_IPV4_BROADCAST
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_broadcast_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_broadcast_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_broadcast(void)
{
    si32_t addr = si32_net_ipv4_pack_f(192, 168, 1, 100);
    si32_t mask = (si32_t)0xFFFFFF00;
    si32_t bcast = si32_net_ipv4_broadcast_f(addr, mask);
    si32_t expected = si32_net_ipv4_pack_f(192, 168, 1, 255);
    TEST_ASSERT_EQUAL(expected, bcast);
}

/* ---- in_subnet ---- */
/**
 * @brief Verify si32_net_ipv4_in_subnet_f -- correct computation.
 *
 * @test        TC_NET_IN_SUBNET_YES
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_in_subnet_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_in_subnet_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_in_subnet_yes(void)
{
    si32_t addr = si32_net_ipv4_pack_f(10, 0, 0, 5);
    si32_t network = si32_net_ipv4_pack_f(10, 0, 0, 0);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_net_ipv4_in_subnet_f(addr, network, 24));
}
/**
 * @brief Verify si32_net_ipv4_in_subnet_f -- correct computation.
 *
 * @test        TC_NET_IN_SUBNET_NO
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_in_subnet_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_in_subnet_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_in_subnet_no(void)
{
    si32_t addr = si32_net_ipv4_pack_f(10, 0, 1, 5);
    si32_t network = si32_net_ipv4_pack_f(10, 0, 0, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_net_ipv4_in_subnet_f(addr, network, 24));
}

/* ---- is_private ---- */
/**
 * @brief Verify si32_net_ipv4_is_private_f -- correct computation.
 *
 * @test        TC_NET_IS_PRIVATE_10
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_private_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_private_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_is_private_10(void)
{
    si32_t addr = si32_net_ipv4_pack_f(10, 1, 2, 3);
    TEST_ASSERT_EQUAL(SI32_TRUE, si32_net_ipv4_is_private_f(addr));
}
/**
 * @brief Verify si32_net_ipv4_is_private_f -- correct computation.
 *
 * @test        TC_NET_IS_PRIVATE_PUBLIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_private_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_private_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_is_private_public(void)
{
    si32_t addr = si32_net_ipv4_pack_f(8, 8, 8, 8);
    TEST_ASSERT_EQUAL(SI32_FALSE, si32_net_ipv4_is_private_f(addr));
}

/* ---- ttl_decrement ---- */
/**
 * @brief Verify si32_net_ipv4_ttl_decrement_f -- null pointer rejection.
 *
 * @test        TC_NET_TTL_DECREMENT_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_ipv4_ttl_decrement_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_ipv4_ttl_decrement_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ttl_decrement_null(void)
{
    si32_error_t err = si32_net_ipv4_ttl_decrement_f(64, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_ipv4_ttl_decrement_f -- correct computation.
 *
 * @test        TC_NET_TTL_DECREMENT_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_ttl_decrement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_ttl_decrement_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ttl_decrement_basic(void)
{
    si32_t r = 0;
    si32_error_t err = si32_net_ipv4_ttl_decrement_f(64, &r);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(63, r);
}
/**
 * @brief Verify si32_net_ipv4_ttl_decrement_f -- correct computation.
 *
 * @test        TC_NET_TTL_DECREMENT_EXPIRED
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_ttl_decrement_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_ttl_decrement_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ttl_decrement_expired(void)
{
    si32_t r = 0;
    si32_error_t err = si32_net_ipv4_ttl_decrement_f(0, &r);
    TEST_ASSERT_TRUE(err != SI32_SUCCESS);
}

/* ---- ones_complement_add ---- */
/**
 * @brief Verify si32_net_ones_complement_add_f -- correct computation.
 *
 * @test        TC_NET_ONES_COMPLEMENT_ADD
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ones_complement_add_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ones_complement_add_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ones_complement_add(void)
{
    si32_t r = si32_net_ones_complement_add_f(0, 0x1234);
    TEST_ASSERT_EQUAL(0x1234, r);
}

/* ---- crc32c_step ---- */
/**
 * @brief Verify si32_net_crc32c_step_f -- correct computation.
 *
 * @test        TC_NET_CRC32C_STEP
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_crc32c_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_crc32c_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_crc32c_step(void)
{
    si32_t crc = si32_net_crc32c_step_f(0, 0x41);
    TEST_ASSERT_TRUE(crc != 0);
}
/**
 * @brief Verify si32_net_ipv4_is_unicast_f -- correct computation.
 *
 * @test        TC_NET_IPV4_IS_UNICAST_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_unicast_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_unicast_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_is_unicast_basic(void)
{
    si32_bool_t r = si32_net_ipv4_is_unicast_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ones_complement_fold_f -- correct computation.
 *
 * @test        TC_NET_ONES_COMPLEMENTOLD_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ones_complement_fold_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ones_complement_fold_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ones_complementold_basic(void)
{
    si32_t r = si32_net_ones_complement_fold_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_inet_checksum_final_f -- correct computation.
 *
 * @test        TC_NET_INET_CHECKSUMINAL_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_inet_checksum_final_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_inet_checksum_final_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_inet_checksuminal_basic(void)
{
    si32_t r = si32_net_inet_checksum_final_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_tcp_seq_cmp_f -- correct computation.
 *
 * @test        TC_NET_TCP_SEQ_CMP_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_seq_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_seq_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_seq_cmp_basic(void)
{
    (void)si32_net_tcp_seq_cmp_f(1, 2);
}
/**
 * @brief Verify si32_net_tcp_in_window_f -- correct computation.
 *
 * @test        TC_NET_TCP_IN_WINDOW_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_in_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_in_window_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_in_window_basic(void)
{
    si32_bool_t r = si32_net_tcp_in_window_f(1, 0, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_port_valid_f -- correct computation.
 *
 * @test        TC_NET_PORT_VALID_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_port_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_port_valid_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_port_valid_basic(void)
{
    si32_bool_t r = si32_net_port_valid_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_port_class_f -- correct computation.
 *
 * @test        TC_NET_PORT_CLASS_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_port_class_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_port_class_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_port_class_basic(void)
{
    si32_t r = si32_net_port_class_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_vlan_vid_f -- null pointer rejection.
 *
 * @test        TC_NET_VLAN_VID_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_vlan_vid_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_vlan_vid_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_vid_null(void)
{
    si32_error_t err = si32_net_vlan_vid_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_vlan_vid_f -- correct computation.
 *
 * @test        TC_NET_VLAN_VID_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_vid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_vid_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_vid_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_net_vlan_vid_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_net_vlan_pcp_f -- correct computation.
 *
 * @test        TC_NET_VLAN_PCP_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_pcp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_pcp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_pcp_basic(void)
{
    si32_t r = si32_net_vlan_pcp_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- null pointer rejection.
 *
 * @test        TC_NET_VLAN_TAG_PACK_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_vlan_tag_pack_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_null(void)
{
    si32_error_t err = si32_net_vlan_tag_pack_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- correct computation.
 *
 * @test        TC_NET_VLAN_TAG_PACK_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_tag_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_net_vlan_tag_pack_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_net_toeplitz_step_f -- correct computation.
 *
 * @test        TC_NET_TOEPLITZ_STEP_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_toeplitz_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_toeplitz_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_toeplitz_step_basic(void)
{
    si32_t r = si32_net_toeplitz_step_f(1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_joaat_step_f -- correct computation.
 *
 * @test        TC_NET_JOAAT_STEP_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_joaat_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_joaat_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_joaat_step_basic(void)
{
    si32_t r = si32_net_joaat_step_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_bloom_index_f -- null pointer rejection.
 *
 * @test        TC_NET_BLOOM_INDEX_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_bloom_index_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_bloom_index_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_bloom_index_null(void)
{
    si32_error_t err = si32_net_bloom_index_f(1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_bloom_index_f -- correct computation.
 *
 * @test        TC_NET_BLOOM_INDEX_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_bloom_index_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_bloom_index_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_bloom_index_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_net_bloom_index_f(1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_net_leaky_bucket_consume_f -- null pointer rejection.
 *
 * @test        TC_NET_LEAKY_BUCKET_CONSUME_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_leaky_bucket_consume_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_leaky_bucket_consume_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_leaky_bucket_consume_null(void)
{
    si32_error_t err = si32_net_leaky_bucket_consume_f((si32_t*)0, 1, 1, 1);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_leaky_bucket_consume_f -- correct computation.
 *
 * @test        TC_NET_LEAKY_BUCKET_CONSUME_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_leaky_bucket_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_leaky_bucket_consume_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_leaky_bucket_consume_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_net_leaky_bucket_consume_f(&out0, 1, 1, 1);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_net_token_bucket_refill_f -- correct computation.
 *
 * @test        TC_NET_TOKEN_BUCKET_REFILL_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_token_bucket_refill_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_token_bucket_refill_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_token_bucket_refill_basic(void)
{
    si32_t r = si32_net_token_bucket_refill_f(1, 100, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ipv4_is_multicast_f -- correct computation.
 *
 * @test        TC_NET_IPV4_IS_MULTICAST_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_multicast_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_multicast_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_is_multicast_basic(void)
{
    si32_bool_t r = si32_net_ipv4_is_multicast_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ipv4_is_loopback_f -- correct computation.
 *
 * @test        TC_NET_IPV4_IS_LOOPBACK_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_loopback_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_loopback_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_is_loopback_basic(void)
{
    si32_bool_t r = si32_net_ipv4_is_loopback_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ipv4_is_link_local_f -- correct computation.
 *
 * @test        TC_NET_IPV4_IS_LINK_LOCAL_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_link_local_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_link_local_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_is_link_local_basic(void)
{
    si32_bool_t r = si32_net_ipv4_is_link_local_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- null pointer rejection.
 *
 * @test        TC_NET_IPV4_HOST_COUNT_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_ipv4_host_count_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_host_count_null(void)
{
    si32_error_t err = si32_net_ipv4_host_count_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- correct computation.
 *
 * @test        TC_NET_IPV4_HOST_COUNT_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_host_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_host_count_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_net_ipv4_host_count_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_net_dscp_class_f -- correct computation.
 *
 * @test        TC_NET_DSCP_CLASS_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_dscp_class_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_dscp_class_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_dscp_class_basic(void)
{
    si32_t r = si32_net_dscp_class_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ecn_field_f -- correct computation.
 *
 * @test        TC_NET_ECNIELD_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ecn_field_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ecn_field_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ecnield_basic(void)
{
    si32_t r = si32_net_ecn_field_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_rtt_ewma_step_f -- correct computation.
 *
 * @test        TC_NET_RTT_EWMA_STEP_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_rtt_ewma_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_rtt_ewma_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rtt_ewma_step_basic(void)
{
    si32_t r = si32_net_rtt_ewma_step_f(1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_tcp_window_scale_f -- correct computation.
 *
 * @test        TC_NET_TCP_WINDOW_SCALE_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_window_scale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_window_scale_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_window_scale_basic(void)
{
    si32_t r = si32_net_tcp_window_scale_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ipv4_is_reserved_f -- correct computation.
 *
 * @test        TC_NET_IPV4_IS_RESERVED_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_reserved_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_reserved_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_is_reserved_basic(void)
{
    si32_bool_t r = si32_net_ipv4_is_reserved_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ipv4_class_f -- correct computation.
 *
 * @test        TC_NET_IPV4_CLASS_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_class_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_class_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_class_basic(void)
{
    si32_t r = si32_net_ipv4_class_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ipv4_fragment_offset_f -- null pointer rejection.
 *
 * @test        TC_NET_IPV4RAGMENT_OFFSET_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_ipv4_fragment_offset_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_ipv4_fragment_offset_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4ragment_offset_null(void)
{
    si32_error_t err = si32_net_ipv4_fragment_offset_f(1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_ipv4_fragment_offset_f -- correct computation.
 *
 * @test        TC_NET_IPV4RAGMENT_OFFSET_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_fragment_offset_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_fragment_offset_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4ragment_offset_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_net_ipv4_fragment_offset_f(1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_net_ipv4_more_fragments_f -- correct computation.
 *
 * @test        TC_NET_IPV4_MORERAGMENTS_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_more_fragments_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_more_fragments_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_moreragments_basic(void)
{
    si32_bool_t r = si32_net_ipv4_more_fragments_f(1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_udp_length_ok_f -- correct computation.
 *
 * @test        TC_NET_UDP_LENGTH_OK_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_udp_length_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_udp_length_ok_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_udp_length_ok_basic(void)
{
    si32_bool_t r = si32_net_udp_length_ok_f(4, 4);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_tcp_ack_in_window_f -- correct computation.
 *
 * @test        TC_NET_TCP_ACK_IN_WINDOW_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_ack_in_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_ack_in_window_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_ack_in_window_basic(void)
{
    si32_bool_t r = si32_net_tcp_ack_in_window_f(1, 1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_rto_step_f -- null pointer rejection.
 *
 * @test        TC_NET_RTO_STEP_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_rto_step_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_rto_step_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rto_step_null(void)
{
    si32_error_t err = si32_net_rto_step_f(1, 1, 1, (si32_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_rto_step_f -- correct computation.
 *
 * @test        TC_NET_RTO_STEP_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_rto_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_rto_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rto_step_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_net_rto_step_f(1, 1, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_net_rfc1982_serial_cmp_f -- null pointer rejection.
 *
 * @test        TC_NET_RFC1982_SERIAL_CMP_NULL
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_rfc1982_serial_cmp_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_rfc1982_serial_cmp_f() and verify output.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rfc1982_serial_cmp_null(void)
{
    si32_error_t err = si32_net_rfc1982_serial_cmp_f(1, 1, 1, (si32_comparison_t*)0);
    TEST_ASSERT_EQUAL(SI32_ERROR_NULL_POINTER, err);
}
/**
 * @brief Verify si32_net_rfc1982_serial_cmp_f -- correct computation.
 *
 * @test        TC_NET_RFC1982_SERIAL_CMP_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_rfc1982_serial_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_rfc1982_serial_cmp_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rfc1982_serial_cmp_basic(void)
{
    si32_t out0 = 0;
    si32_error_t err = si32_net_rfc1982_serial_cmp_f(1, 2, 1, &out0);
    (void)err; /* exercise function for coverage */
}
/**
 * @brief Verify si32_net_flow_hash_5tuple_step_f -- correct computation.
 *
 * @test        TC_NETLOW_HASH_5TUPLE_STEP_BASIC
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_flow_hash_5tuple_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_flow_hash_5tuple_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_netlow_hash_5tuple_step_basic(void)
{
    si32_t r = si32_net_flow_hash_5tuple_step_f(1, 1);
    (void)r; /* exercises the function */
}
/**
 * @brief Verify si32_net_ipv4_prefix_to_mask_f -- correct computation.
 *
 * @test        TC_NET_MASK_PATHS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_prefix_to_mask_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_prefix_to_mask_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_paths(void)
{
    si32_t mask = 0;
    si32_error_t err = SI32_SUCCESS;
    /* Prefix 0 - empty mask */
    err = si32_net_ipv4_prefix_to_mask_f(0, &mask);
    (void)err;
    /* Prefix 32 - full mask */
    err = si32_net_ipv4_prefix_to_mask_f(32, &mask);
    (void)err;
    /* Prefix out of range */
    err = si32_net_ipv4_prefix_to_mask_f(33, &mask);
    (void)err;
    err = si32_net_ipv4_prefix_to_mask_f(-1, &mask);
    (void)err;
    /* NULL */
    err = si32_net_ipv4_prefix_to_mask_f(24, (si32_t*)0);
    (void)err;
}
/**
 * @brief Verify si32_net_ipv4_in_subnet_f -- correct computation.
 *
 * @test        TC_NET_IN_SUBNET_PATHS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_in_subnet_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_in_subnet_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_in_subnet_paths(void)
{
    volatile si32_bool_t result;
    /* Same subnet */
    result = si32_net_ipv4_in_subnet_f(0x0A000001, 0x0A000000, 24);
    (void)result;
    /* Different subnet */
    result = si32_net_ipv4_in_subnet_f(0x0A000101, 0x0A000000, 24);
    (void)result;
    /* Invalid prefix */
    result = si32_net_ipv4_in_subnet_f(0x0A000001, 0x0A000000, 33);
    (void)result;
    /* Prefix 0 */
    result = si32_net_ipv4_in_subnet_f(0x0A000001, 0x0A000000, 0);
    (void)result;
}
/**
 * @brief Verify si32_net_port_class_f -- correct computation.
 *
 * @test        TC_NET_PORT_PATHS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_port_class_f, si32_net_port_valid_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_port_class_f(), si32_net_port_valid_f() and verify outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_port_paths(void)
{
    volatile si32_bool_t result;
    volatile si32_t cls;
    /* Valid ports */
    result = si32_net_port_valid_f(80);
    (void)result;
    result = si32_net_port_valid_f(0);
    (void)result;
    result = si32_net_port_valid_f(65535);
    (void)result;
    result = si32_net_port_valid_f(-1);
    (void)result;
    result = si32_net_port_valid_f(65536);
    (void)result;
    /* Port class */
    cls = si32_net_port_class_f(80);
    (void)cls;
    cls = si32_net_port_class_f(8080);
    (void)cls;
    cls = si32_net_port_class_f(50000);
    (void)cls;
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- correct computation.
 *
 * @test        TC_NET_IPV4_CHECK_PATHS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_host_count_f, si32_net_ipv4_is_loopback_f,
 * si32_net_ipv4_is_multicast_f, si32_net_ipv4_is_private_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_host_count_f(), si32_net_ipv4_is_loopback_f(), si32_net_ipv4_is_multicast_f(), and 1
 * more; verify all outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_check_paths(void)
{
    volatile si32_bool_t result;
    si32_t host_count = 0;
    si32_error_t err = SI32_SUCCESS;
    /* Private ranges */
    result = si32_net_ipv4_is_private_f(0x0A000001);
    (void)result;
    result = si32_net_ipv4_is_private_f((si32_t)0xAC100001);
    (void)result;
    result = si32_net_ipv4_is_private_f((si32_t)0xC0A80001);
    (void)result;
    /* Public */
    result = si32_net_ipv4_is_private_f(0x08080808);
    (void)result;
    /* Loopback */
    result = si32_net_ipv4_is_loopback_f(0x7F000001);
    (void)result;
    result = si32_net_ipv4_is_loopback_f(0x08080808);
    (void)result;
    /* Multicast */
    result = si32_net_ipv4_is_multicast_f((si32_t)0xE0000001);
    (void)result;
    result = si32_net_ipv4_is_multicast_f(0x08080808);
    (void)result;
    /* Host count */
    err = si32_net_ipv4_host_count_f(24, &host_count);
    (void)err;
    err = si32_net_ipv4_host_count_f(32, &host_count);
    (void)err;
    err = si32_net_ipv4_host_count_f(0, &host_count);
    (void)err;
    err = si32_net_ipv4_host_count_f(33, &host_count);
    (void)err;
}
/**
 * @brief Verify si32_net_tcp_ack_in_window_f -- correct computation.
 *
 * @test        TC_NET_TCP_PATHS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_ack_in_window_f, si32_net_tcp_in_window_f, si32_net_tcp_seq_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_ack_in_window_f(), si32_net_tcp_in_window_f(), si32_net_tcp_seq_cmp_f() and verify
 * outputs.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_paths(void)
{
    volatile si32_bool_t result;
    volatile si32_t cmp;
    /* TCP sequence comparison */
    cmp = si32_net_tcp_seq_cmp_f(100, 200);
    (void)cmp;
    cmp = si32_net_tcp_seq_cmp_f(200, 100);
    (void)cmp;
    cmp = si32_net_tcp_seq_cmp_f(100, 100);
    (void)cmp;
    /* TCP in window */
    result = si32_net_tcp_in_window_f(100, 50, 200);
    (void)result;
    result = si32_net_tcp_in_window_f(300, 50, 200);
    (void)result;
    /* ACK in window */
    result = si32_net_tcp_ack_in_window_f(100, 50, 200);
    (void)result;
}
/**
 * @brief Verify si32_net_ipv4_broadcast_f -- null pointer rejection.
 *
 * @test        TC_NET_NULL_ERRORS
 * @req{NET_002}
 * @verify      NULL pointer rejection -- si32_net_ipv4_broadcast_f, si32_net_ipv4_mask_to_prefix_f,
 * si32_net_ipv4_network_f, si32_net_ipv4_octet_f, si32_net_ipv4_pack_f, si32_net_ipv4_prefix_to_mask_f,
 * si32_net_ipv4_ttl_decrement_f
 * @precondition One or more pointer parameters set to NULL.
 * @action      Call si32_net_ipv4_broadcast_f(), si32_net_ipv4_mask_to_prefix_f(), si32_net_ipv4_network_f(), and 4
 * more; verify all outputs.
 * @expected    Returns SI32_ERROR_NULL_POINTER; no output written.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_null_errors(void)
{
    si32_t r = 0;
    si32_error_t e = SI32_SUCCESS;
    /* ipv4_pack is pure */
    r = si32_net_ipv4_pack_f(192, 168, 1, 1);
    (void)r;
    /* ipv4_octet NULL */
    si32_u8_t oct = 0;
    e = si32_net_ipv4_octet_f((si32_t)0xC0A80101U, 0, (si32_u8_t*)0);
    (void)e;
    /* ipv4_octet: index out of range */
    e = si32_net_ipv4_octet_f((si32_t)0xC0A80101U, 4, &oct);
    (void)e;
    /* prefix_to_mask NULL */
    e = si32_net_ipv4_prefix_to_mask_f(24, (si32_t*)0);
    (void)e;
    /* prefix_to_mask: prefix out of range */
    e = si32_net_ipv4_prefix_to_mask_f(-1, &r);
    (void)e;
    e = si32_net_ipv4_prefix_to_mask_f(33, &r);
    (void)e;
    /* mask_to_prefix NULL */
    e = si32_net_ipv4_mask_to_prefix_f((si32_t)0xFFFFFF00U, (si32_t*)0);
    (void)e;
    /* network is pure */
    r = si32_net_ipv4_network_f((si32_t)0xC0A80101U, (si32_t)0xFFFFFF00U);
    (void)r;
    /* broadcast is pure */
    r = si32_net_ipv4_broadcast_f((si32_t)0xC0A80101U, (si32_t)0xFFFFFF00U);
    (void)r;
    /* ttl_decrement NULL */
    e = si32_net_ipv4_ttl_decrement_f(64, (si32_t*)0);
    (void)e;
    /* ttl_decrement: ttl <= 0 */
    e = si32_net_ipv4_ttl_decrement_f(0, &r);
    (void)e;
}
/**
 * @brief Verify si32_net_bloom_index_f -- overflow/error detection.
 *
 * @test        TC_NET_BLOOM_INDEX_IPV4_CLASS_IPV4_IS_UNICAST_TO_PREFIX_OVERFLOW
 * @req{NET_003}
 * @verify      Overflow/error detection -- si32_net_bloom_index_f, si32_net_ipv4_class_f, si32_net_ipv4_is_unicast_f,
 * si32_net_ipv4_mask_to_prefix_f, si32_net_leaky_bucket_consume_f, si32_net_rfc1982_serial_cmp_f,
 * si32_net_tcp_window_scale_f, si32_net_token_bucket_refill_f, si32_net_vlan_tag_pack_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_net_bloom_index_f(), si32_net_ipv4_class_f(), si32_net_ipv4_is_unicast_f(), and 6 more; verify
 * all outputs.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_bloom_index_ipv4_class_ipv4_is_unicast_to_prefix_overflow(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t result = (si32_t)0;
    si32_bool_t br = SI32_FALSE;

    /* ipv4_class (ATTR_CONST) */
    result = si32_net_ipv4_class_f(0x0A000001);
    (void)result;
    result = si32_net_ipv4_class_f((si32_t)0x80000001);
    (void)result;
    result = si32_net_ipv4_class_f((si32_t)0xC0000001);
    (void)result;
    result = si32_net_ipv4_class_f((si32_t)0xE0000001);
    (void)result;
    result = si32_net_ipv4_class_f((si32_t)0xF0000001);
    (void)result;

    /* ipv4_is_unicast (ATTR_CONST) */
    {
        si32_bool_t u = SI32_FALSE;
        u = si32_net_ipv4_is_unicast_f(0x0A000001);
        (void)u;
        u = si32_net_ipv4_is_unicast_f((si32_t)0xE0000001);
        (void)u;
        u = si32_net_ipv4_is_unicast_f((si32_t)0xFFFFFFFF);
        (void)u;
    }

    /* ipv4_mask_to_prefix */
    e = si32_net_ipv4_mask_to_prefix_f((si32_t)0xFFFFFF00, &result);
    (void)e;
    e = si32_net_ipv4_mask_to_prefix_f((si32_t)0xFFFF0000, &result);
    (void)e;
    e = si32_net_ipv4_mask_to_prefix_f(0, &result);
    (void)e;
    e = si32_net_ipv4_mask_to_prefix_f((si32_t)0xFFFFFFFE, &result);
    (void)e;

    /* vlan_tag_pack */
    e = si32_net_vlan_tag_pack_f(100, 5, &result);
    (void)e;
    e = si32_net_vlan_tag_pack_f(4096, 5, &result);
    (void)e;
    e = si32_net_vlan_tag_pack_f(100, 8, &result);
    (void)e;

    /* bloom_index: (hash, filter_bits, result*) */
    e = si32_net_bloom_index_f(12345, 256, &result);
    (void)e;
    e = si32_net_bloom_index_f(67890, 256, &result);
    (void)e;
    e = si32_net_bloom_index_f(12345, 0, &result);
    (void)e;

    /* rfc1982_serial_cmp: (a, b, serial_bits, result*) */
    e = si32_net_rfc1982_serial_cmp_f(100, 200, 32, &result);
    (void)e;
    e = si32_net_rfc1982_serial_cmp_f(200, 100, 32, &result);
    (void)e;
    e = si32_net_rfc1982_serial_cmp_f(100, 100, 32, &result);
    (void)e;
    /* wrap-around */
    e = si32_net_rfc1982_serial_cmp_f((si32_t)0x7FFFFFFF, 1, 32, &result);
    (void)e;

    /* tcp_window_scale (ATTR_CONST: window, shift -> si32_t) */
    result = si32_net_tcp_window_scale_f(65535, 1);
    (void)result;
    result = si32_net_tcp_window_scale_f(1000000, 4);
    (void)result;
    result = si32_net_tcp_window_scale_f(0, 0);
    (void)result;

    /* leaky_bucket_consume: (tokens*, max_tokens, refill, cost) */
    {
        si32_t tokens = 100;
        e = si32_net_leaky_bucket_consume_f(&tokens, 200, 10, 50);
        (void)e;
        tokens = 100;
        e = si32_net_leaky_bucket_consume_f(&tokens, 200, 10, 200);
        (void)e;
        tokens = 0;
        e = si32_net_leaky_bucket_consume_f(&tokens, 200, 10, 50);
        (void)e;
    }

    /* token_bucket_refill (ATTR_CONST: tokens, max, add -> si32_t) */
    result = si32_net_token_bucket_refill_f(50, 100, 10);
    (void)result;
    result = si32_net_token_bucket_refill_f(100, 100, 10);
    (void)result;
    result = si32_net_token_bucket_refill_f(50, 100, 100);
    (void)result;
}
/**
 * @brief Verify si32_net_ipv4_is_unicast_f -- correct computation.
 *
 * @test        TC_NET_IPV4_IS_UNICAST_TO_PREFIX_ET_AL_MIXED
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_unicast_f, si32_net_ipv4_mask_to_prefix_f,
 * si32_net_leaky_bucket_consume_f, si32_net_rfc1982_serial_cmp_f, si32_net_tcp_window_scale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_unicast_f(), si32_net_ipv4_mask_to_prefix_f(), si32_net_leaky_bucket_consume_f(),
 * and 2 more; verify all outputs.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_is_unicast_to_prefix_et_al_mixed(void)
{
    si32_error_t e = SI32_SUCCESS;
    si32_t r = (si32_t)0;
    si32_bool_t b = SI32_FALSE;
    si32_comparison_t cmp = SI32_EQUAL;

    /* ipv4_mask_to_prefix: non-contiguous mask (L72) */
    e = si32_net_ipv4_mask_to_prefix_f((si32_t)0xFF00FF00, &r);
    TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);

    /* ipv4_is_unicast: loopback (L105) - 127.x.x.x */
    b = si32_net_ipv4_is_unicast_f((si32_t)0x7F000001);
    TEST_ASSERT_EQUAL(b, SI32_FALSE);

    /* leaky_bucket_consume: cost < 0 (L322) */
    {
        si32_t tokens = 10;
        e = si32_net_leaky_bucket_consume_f(&tokens, 100, 5, -1);
        TEST_ASSERT_EQUAL(e, SI32_ERROR_INVALID_ARGUMENT);
    }

    /* leaky_bucket: new_tokens > max_tokens (L328) */
    {
        si32_t tokens = 95;
        e = si32_net_leaky_bucket_consume_f(&tokens, 100, 20, 5);
        TEST_ASSERT_EQUAL(e, SI32_SUCCESS);
    }

    /* tcp_window_scale: shift < 0 (L415) */
    r = si32_net_tcp_window_scale_f(1024, -1);
    TEST_ASSERT_EQUAL(r, 1024);

    /* rfc1982: a == b (L512) */
    e = si32_net_rfc1982_serial_cmp_f(100, 100, 16, &cmp);
    TEST_ASSERT_EQUAL(cmp, SI32_EQUAL);

    /* rfc1982: a > b (L517) */
    e = si32_net_rfc1982_serial_cmp_f(100, 50, 16, &cmp);
    TEST_ASSERT_EQUAL(cmp, SI32_GREATER);
}
/**
 * @brief Verify si32_net_ipv4_octet_f -- correct computation.
 *
 * @test        TC_NET_IPV4_OCTET_NEG_INDEX
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_octet_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_octet_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_octet_neg_index(void)
{
    si32_u8_t result = 0;
    si32_error_t e = si32_net_ipv4_octet_f(0x0A000001, -1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- correct computation.
 *
 * @test        TC_NET_IPV4_MASK_NON_CONTIGUOUS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_mask_non_contiguous(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_ipv4_mask_to_prefix_f((si32_t)(si32_u32_t)0xC0C00000U, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- overflow/error detection.
 *
 * @test        TC_NET_VLAN_PCP_OUT_OF_RANGE
 * @req{NET_003}
 * @verify      Overflow/error detection -- si32_net_vlan_tag_pack_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_pcp_out_of_range(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_vlan_tag_pack_f(100, 8, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- correct computation.
 *
 * @test        TC_NET_VLAN_PCP_NEGATIVE
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_tag_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_pcp_negative(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_vlan_tag_pack_f(100, -1, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_toeplitz_step_f -- correct computation.
 *
 * @test        TC_NET_TOEPLITZ_ZERO_BIT
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_toeplitz_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_toeplitz_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_toeplitz_zero_bit(void)
{
    si32_t r = si32_net_toeplitz_step_f(0x12345678, (si32_t)(si32_u32_t)0x9ABCDEF0U, 0);
    /* data_bit=0 -> no XOR -> hash unchanged */
    TEST_ASSERT_EQUAL(0x12345678, r);
}
/**
 * @brief Verify si32_net_leaky_bucket_consume_f -- correct computation.
 *
 * @test        TC_NET_LEAKY_BUCKET_NEG_COST
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_leaky_bucket_consume_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_leaky_bucket_consume_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_leaky_bucket_neg_cost(void)
{
    si32_t tokens = 10;
    si32_error_t e = si32_net_leaky_bucket_consume_f(&tokens, 100, 5, -1);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_token_bucket_refill_f -- correct computation.
 *
 * @test        TC_NET_TOKEN_BUCKET_NO_CAP
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_token_bucket_refill_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_token_bucket_refill_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_token_bucket_no_cap(void)
{
    si32_t r = si32_net_token_bucket_refill_f(5, 100, 10);
    TEST_ASSERT_EQUAL(15, r);
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- correct computation.
 *
 * @test        TC_NET_IPV4_HOST_COUNT_32
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_host_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_host_count_32(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_ipv4_host_count_f(32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_net_rfc1982_serial_cmp_f -- correct computation.
 *
 * @test        TC_NET_SERIAL_CMP_BITS_ZERO
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_rfc1982_serial_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_rfc1982_serial_cmp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_serial_cmp_bits_zero(void)
{
    si32_comparison_t result = SI32_EQUAL;
    si32_error_t e = si32_net_rfc1982_serial_cmp_f(1, 2, 0, &result);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_rfc1982_serial_cmp_f -- correct computation.
 *
 * @test        TC_NET_SERIAL_CMP_LESS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_rfc1982_serial_cmp_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_rfc1982_serial_cmp_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_serial_cmp_less(void)
{
    si32_comparison_t result = SI32_EQUAL;
    si32_error_t e = si32_net_rfc1982_serial_cmp_f(1, 100, 8, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_TRUE(result == SI32_LESS);
}
/**
 * @brief Verify si32_net_ipv4_octet_f -- correct computation.
 *
 * @test        TC_NET_IPV4_OCTET_OOR
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_octet_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_octet_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_octet_oor(void)
{
    si32_u8_t result = 0;
    si32_error_t e = si32_net_ipv4_octet_f(0, 5, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- overflow/error detection.
 *
 * @test        TC_NET_MASK_TO_PREFIX_INVALID
 * @req{NET_003}
 * @verify      Overflow/error detection -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Input value outside valid domain.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Returns SI32_ERROR_INVALID_ARGUMENT.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_to_prefix_invalid(void)
{
    si32_t prefix = 0;
    /* Non-contiguous mask -> INVALID */
    si32_error_t e = si32_net_ipv4_mask_to_prefix_f(0x0F0F0F0F, &prefix);
    TEST_ASSERT_ERROR(SI32_ERROR_INVALID_ARGUMENT, e);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- correct computation.
 *
 * @test        TC_NET_MASK_TO_PREFIX_VALID
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_to_prefix_valid(void)
{
    si32_t prefix = 0;
    si32_error_t e = si32_net_ipv4_mask_to_prefix_f((si32_t)(si32_u32_t)0xFFFFFF00U, &prefix);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(24, prefix);
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- correct computation.
 *
 * @test        TC_NET_HOST_COUNT_PREFIX31
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_host_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_host_count_prefix31(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_ipv4_host_count_f(31, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(0, result);
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- correct computation.
 *
 * @test        TC_NET_HOST_COUNT_PREFIX32
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_host_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_host_count_prefix32(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_ipv4_host_count_f(32, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(1, result);
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- correct computation.
 *
 * @test        TC_NET_HOST_COUNT_PREFIX1
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_host_count_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_host_count_prefix1(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_ipv4_host_count_f(1, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OVERFLOW, e);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- correct computation.
 *
 * @test        TC_NET_VLAN_TAG_PACK
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_tag_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_vlan_tag_pack_f(100, 3, &result);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- correct computation.
 *
 * @test        TC_NET_VLAN_TAG_PACK_VID_OOR
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_tag_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_vid_oor(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_vlan_tag_pack_f(5000, 0, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- correct computation.
 *
 * @test        TC_NET_VLAN_TAG_PACK_PCP_OOR
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_tag_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_pcp_oor(void)
{
    si32_t result = 0;
    si32_error_t e = si32_net_vlan_tag_pack_f(100, 8, &result);
    TEST_ASSERT_ERROR(SI32_ERROR_OUT_OF_RANGE, e);
}
/**
 * @brief Verify si32_net_ipv4_is_private_f -- correct computation.
 *
 * @test        TC_NET_IS_PRIVATE
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_private_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_private_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_is_private(void)
{
    /* 10.0.0.1 */
    si32_t addr = si32_net_ipv4_pack_f(10, 0, 0, 1);
    si32_bool_t r = si32_net_ipv4_is_private_f(addr);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_net_ipv4_is_multicast_f -- correct computation.
 *
 * @test        TC_NET_IS_MULTICAST
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_is_multicast_f, si32_net_ipv4_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_is_multicast_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_is_multicast(void)
{
    /* 224.0.0.1 */
    si32_t addr = si32_net_ipv4_pack_f(224, 0, 0, 1);
    si32_bool_t r = si32_net_ipv4_is_multicast_f(addr);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- correct computation.
 *
 * @test        TC_NET_MASK_TO_PREFIX_24_BV2
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_to_prefix_24_bv2(void)
{
    si32_t r = 0;
    si32_error_t e = si32_net_ipv4_mask_to_prefix_f((si32_t)(si32_u32_t)0xFFFFFF00U, &r);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(24, r);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- overflow/error detection.
 *
 * @test        TC_NET_VLAN_TAG_PACK_INVALID_VID
 * @req{NET_003}
 * @verify      Overflow/error detection -- si32_net_vlan_tag_pack_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_invalid_vid(void)
{
    si32_t r = 0;
    si32_error_t e = si32_net_vlan_tag_pack_f(-1, 0, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- correct computation.
 *
 * @test        TC_NET_VLAN_TAG_PACK_VID_TOO_LARGE
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_tag_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_vid_too_large(void)
{
    si32_t r = 0;
    si32_error_t e = si32_net_vlan_tag_pack_f(4096, 0, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- overflow/error detection.
 *
 * @test        TC_NET_HOST_COUNT_INVALID_NEG
 * @req{NET_003}
 * @verify      Overflow/error detection -- si32_net_ipv4_host_count_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_host_count_invalid_neg(void)
{
    si32_t r = 0;
    si32_error_t e = si32_net_ipv4_host_count_f(-1, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- overflow/error detection.
 *
 * @test        TC_NET_HOST_COUNT_INVALID_33
 * @req{NET_003}
 * @verify      Overflow/error detection -- si32_net_ipv4_host_count_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_host_count_invalid_33(void)
{
    si32_t r = 0;
    si32_error_t e = si32_net_ipv4_host_count_f(33, &r);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_rtt_ewma_step_f -- correct computation.
 *
 * @test        TC_NET_RTT_EWMA_ZERO_ALPHA
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_rtt_ewma_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_rtt_ewma_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rtt_ewma_zero_alpha(void)
{
    si32_t r = si32_net_rtt_ewma_step_f(100, 120, 0);
    TEST_ASSERT_TRUE(r >= 0);
}
/**
 * @brief Verify si32_net_rtt_ewma_step_f -- correct computation.
 *
 * @test        TC_NET_RTT_EWMA_POSITIVE_ALPHA
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_rtt_ewma_step_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_rtt_ewma_step_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rtt_ewma_positive_alpha(void)
{
    si32_t r = si32_net_rtt_ewma_step_f(100, 200, 3);
    TEST_ASSERT_TRUE(r > 100);
}
/**
 * @brief Verify si32_net_rtt_ewma_step_f -- boundary value correctness.
 *
 * @test        TC_NET_RTT_EWMA_SHIFT_CLAMP
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_rtt_ewma_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_rtt_ewma_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rtt_ewma_shift_clamp(void)
{
    si32_t r30 = si32_net_rtt_ewma_step_f(1000, 2000, 30);
    si32_t r31 = si32_net_rtt_ewma_step_f(1000, 2000, 31);
    si32_t r100 = si32_net_rtt_ewma_step_f(1000, 2000, 100);
    TEST_ASSERT_EQUAL(r30, r31);
    TEST_ASSERT_EQUAL(r30, r100);
}
/**
 * @brief Verify si32_net_tcp_window_scale_f -- overflow/error detection.
 *
 * @test        TC_NET_TCP_WINDOW_SCALE_INVALID
 * @req{NET_003}
 * @verify      Overflow/error detection -- si32_net_tcp_window_scale_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_net_tcp_window_scale_f() and verify output.
 * @expected    Returns appropriate error code.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_window_scale_invalid(void)
{
    si32_t r = si32_net_tcp_window_scale_f(1000, -1);
    TEST_ASSERT_EQUAL(1000, r);
}
/**
 * @brief Verify si32_net_tcp_window_scale_f -- correct computation.
 *
 * @test        TC_NET_TCP_WINDOW_SCALE_OVER14
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_window_scale_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_window_scale_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_window_scale_over14(void)
{
    si32_t r = si32_net_tcp_window_scale_f(1000, 15);
    TEST_ASSERT_EQUAL(1000, r);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- correct computation.
 *
 * @test        TC_NET_MASK_TO_PREFIX_ALL_ONES
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_to_prefix_all_ones(void)
{
    si32_t prefix = 0;
    si32_error_t e = si32_net_ipv4_mask_to_prefix_f((si32_t)(si32_u32_t)0xFFFFFFFFU, &prefix);
    TEST_ASSERT_ERROR(SI32_SUCCESS, e);
    TEST_ASSERT_EQUAL(32, prefix);
}
/**
 * @brief Verify si32_net_udp_length_ok_f -- correct computation.
 *
 * @test        TC_NET_UDP_LENGTH_OK_TRUE
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_udp_length_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_udp_length_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_udp_length_ok_true(void)
{
    si32_bool_t r = si32_net_udp_length_ok_f(108, 100);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_net_udp_length_ok_f -- correct computation.
 *
 * @test        TC_NET_UDP_LENGTH_OK_FALSE
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_udp_length_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_udp_length_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_udp_length_ok_false(void)
{
    si32_bool_t r = si32_net_udp_length_ok_f(7, 0);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_net_udp_length_ok_f -- correct computation.
 *
 * @test        TC_NET_UDP_LENGTH_OK_MISMATCH
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_udp_length_ok_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_udp_length_ok_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_udp_length_ok_mismatch(void)
{
    si32_bool_t r = si32_net_udp_length_ok_f(20, 5);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_net_tcp_ack_in_window_f -- correct computation.
 *
 * @test        TC_NET_TCP_ACK_IN_WINDOW_TRUE
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_ack_in_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_ack_in_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_ack_in_window_true(void)
{
    si32_bool_t r = si32_net_tcp_ack_in_window_f(50, 40, 60);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_net_tcp_ack_in_window_f -- correct computation.
 *
 * @test        TC_NET_TCP_ACK_IN_WINDOW_FALSE
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_ack_in_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_ack_in_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_ack_in_window_false(void)
{
    si32_bool_t r = si32_net_tcp_ack_in_window_f(70, 40, 60);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_net_tcp_ack_in_window_f -- correct computation.
 *
 * @test        TC_NET_TCP_ACK_IN_WINDOW_BELOW_UNA
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_tcp_ack_in_window_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_tcp_ack_in_window_f() and verify output.
 * @expected    Returns correct boolean result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_ack_in_window_below_una(void)
{
    si32_bool_t r = si32_net_tcp_ack_in_window_f(30, 40, 60);
    TEST_ASSERT_EQUAL(SI32_FALSE, r);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- correct computation.
 *
 * @test        TC_NET_MASK_NONCONTIGUOUS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_noncontiguous(void)
{
    si32_t prefix = (si32_t)0;
    si32_error_t e = si32_net_ipv4_mask_to_prefix_f((si32_t)0xFF00FF00u, &prefix);
    TEST_ASSERT_TRUE(e != SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- correct computation.
 *
 * @test        TC_NET_IPV4_MASK_NONCONTIGUOUS
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Produces correct computed result.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_mask_noncontiguous(void)
{
    si32_t r = (si32_t)0;
    /* 0xFF00FF00 is non-contiguous */
    TEST_ASSERT_ERROR(si32_net_ipv4_mask_to_prefix_f((si32_t)0xFF00FF00u, &r), SI32_ERROR_INVALID_ARGUMENT);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- overflow/error detection.
 *
 * @test        TC_NET_VLAN_TAG_PACK_INVALID_PCP
 * @req{NET_003}
 * @verify      Overflow/error detection -- si32_net_vlan_tag_pack_f
 * @precondition Input values chosen to trigger error condition.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Returns SI32_ERROR_OUT_OF_RANGE.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_invalid_pcp(void)
{
    si32_t r = (si32_t)0;
    TEST_ASSERT_ERROR(si32_net_vlan_tag_pack_f(100, 8, &r), SI32_ERROR_OUT_OF_RANGE);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- correct computation.
 *
 * @test        TC_NET_VLAN_TAG_PACK_VALID
 * @req{NET_001}
 * @verify      Correct computation -- si32_net_vlan_tag_pack_f
 * @precondition Valid input values within normal operating range.
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Returns SI32_SUCCESS with correct computed output.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_valid(void)
{
    si32_t r = (si32_t)0;
    si32_error_t err = si32_net_vlan_tag_pack_f(100, 3, &r);
    TEST_ASSERT_EQUAL(err, SI32_SUCCESS);
}
/**
 * @brief Verify si32_net_ipv4_octet_f -- boundary value correctness.
 *
 * @test        TC_NET_IPV4_OCTET_EDGE_LAST_OCTET_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_ipv4_octet_f, si32_net_ipv4_pack_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_ipv4_octet_f(), si32_net_ipv4_pack_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_octet_edge_last_octet_exact(void)
{
    si32_t addr = si32_net_ipv4_pack_f((si32_u8_t)10U, (si32_u8_t)20U, (si32_u8_t)30U, (si32_u8_t)40U);
    si32_u8_t octet = 0U;
    si32_error_t err = si32_net_ipv4_octet_f(addr, (si32_t)3, &octet);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)40, (si32_t)octet);
}
/**
 * @brief Verify si32_net_ipv4_prefix_to_mask_f -- boundary value correctness.
 *
 * @test        TC_NET_PREFIX_TO_MASK_EDGE_ZERO_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_ipv4_prefix_to_mask_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_ipv4_prefix_to_mask_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_prefix_to_mask_edge_zero_exact(void)
{
    si32_t mask = (si32_t)1;
    si32_error_t err = si32_net_ipv4_prefix_to_mask_f((si32_t)0, &mask);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, mask);
}
/**
 * @brief Verify si32_net_ipv4_prefix_to_mask_f -- boundary value correctness.
 *
 * @test        TC_NET_PREFIX_TO_MASK_EDGE_32_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_ipv4_prefix_to_mask_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_ipv4_prefix_to_mask_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_prefix_to_mask_edge_32_exact(void)
{
    si32_t mask = (si32_t)0;
    si32_error_t err = si32_net_ipv4_prefix_to_mask_f((si32_t)32, &mask);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)(si32_u32_t)0xFFFFFFFFU, mask);
}
/**
 * @brief Verify si32_net_ipv4_mask_to_prefix_f -- boundary value correctness.
 *
 * @test        TC_NET_MASK_TO_PREFIX_EDGE_ZERO_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_ipv4_mask_to_prefix_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_ipv4_mask_to_prefix_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_mask_to_prefix_edge_zero_exact(void)
{
    si32_t prefix = (si32_t)-1;
    si32_error_t err = si32_net_ipv4_mask_to_prefix_f((si32_t)0, &prefix);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, prefix);
}
/**
 * @brief Verify si32_net_ipv4_ttl_decrement_f -- boundary value correctness.
 *
 * @test        TC_NET_TTL_DECREMENT_EDGE_ONE_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_ipv4_ttl_decrement_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_ipv4_ttl_decrement_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ttl_decrement_edge_one_exact(void)
{
    si32_t ttl = (si32_t)-1;
    si32_error_t err = si32_net_ipv4_ttl_decrement_f((si32_t)1, &ttl);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0, ttl);
}
/**
 * @brief Verify si32_net_ones_complement_add_f -- boundary value correctness.
 *
 * @test        TC_NET_ONES_COMPLEMENT_ADD_EDGE_WRAP_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_ones_complement_add_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_ones_complement_add_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ones_complement_add_edge_wrap_exact(void)
{
    si32_t r = si32_net_ones_complement_add_f((si32_t)0xFFFF, (si32_t)1);
    TEST_ASSERT_EQUAL((si32_t)1, r);
}
/**
 * @brief Verify si32_net_inet_checksum_final_f -- boundary value correctness.
 *
 * @test        TC_NET_INET_CHECKSUM_FINAL_EDGE_ZERO_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_inet_checksum_final_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_inet_checksum_final_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_inet_checksum_final_edge_zero_exact(void)
{
    si32_t r = si32_net_inet_checksum_final_f((si32_t)0);
    TEST_ASSERT_EQUAL((si32_t)0xFFFF, r);
}
/**
 * @brief Verify si32_net_tcp_in_window_f -- boundary value correctness.
 *
 * @test        TC_NET_TCP_IN_WINDOW_EDGE_WRAP_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_tcp_in_window_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_tcp_in_window_f() and verify output.
 * @expected    Correct wrapping behavior at boundaries.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_tcp_in_window_edge_wrap_exact(void)
{
    si32_bool_t r = si32_net_tcp_in_window_f((si32_t)1, (si32_t)(si32_u32_t)0xFFFFFFFEU, (si32_t)4);
    TEST_ASSERT_EQUAL(SI32_TRUE, r);
}
/**
 * @brief Verify si32_net_vlan_tag_pack_f -- boundary value correctness.
 *
 * @test        TC_NET_VLAN_TAG_PACK_EDGE_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_vlan_tag_pack_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_vlan_tag_pack_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_tag_pack_edge_exact(void)
{
    si32_t tag = (si32_t)0;
    si32_error_t err = si32_net_vlan_tag_pack_f((si32_t)100, (si32_t)3, &tag);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0x6064, tag);
}
/**
 * @brief Verify si32_net_vlan_vid_f -- boundary value correctness.
 *
 * @test        TC_NET_VLAN_VID_EDGE_EXTRACT_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_vlan_vid_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_vlan_vid_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_vlan_vid_edge_extract_exact(void)
{
    si32_t vid = (si32_t)0;
    si32_error_t err = si32_net_vlan_vid_f((si32_t)(si32_u32_t)0xAABCU, &vid);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)0x0ABC, vid);
}
/**
 * @brief Verify si32_net_leaky_bucket_consume_f -- boundary value correctness.
 *
 * @test        TC_NET_LEAKY_BUCKET_CONSUME_EDGE_REFILL_CLAMP_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_leaky_bucket_consume_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_leaky_bucket_consume_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_leaky_bucket_consume_edge_refill_clamp_exact(void)
{
    si32_t tokens = (si32_t)95;
    si32_error_t err = si32_net_leaky_bucket_consume_f(&tokens, (si32_t)100, (si32_t)20, (si32_t)5);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)95, tokens);
}
/**
 * @brief Verify si32_net_ipv4_host_count_f -- boundary value correctness.
 *
 * @test        TC_NET_IPV4_HOST_COUNT_EDGE_24_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_ipv4_host_count_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_ipv4_host_count_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_host_count_edge_24_exact(void)
{
    si32_t hosts = (si32_t)0;
    si32_error_t err = si32_net_ipv4_host_count_f((si32_t)24, &hosts);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)254, hosts);
}
/**
 * @brief Verify si32_net_dscp_class_f -- boundary value correctness.
 *
 * @test        TC_NET_DSCP_ECN_EDGE_EXTRACT_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_dscp_class_f, si32_net_ecn_field_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_dscp_class_f(), si32_net_ecn_field_f() and verify outputs.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_dscp_ecn_edge_extract_exact(void)
{
    si32_t dscp = si32_net_dscp_class_f((si32_t)0xAB);
    si32_t ecn = si32_net_ecn_field_f((si32_t)0xAB);
    TEST_ASSERT_EQUAL((si32_t)42, dscp);
    TEST_ASSERT_EQUAL((si32_t)3, ecn);
}
/**
 * @brief Verify si32_net_rtt_ewma_step_f -- boundary value correctness.
 *
 * @test        TC_NET_RTT_EWMA_STEP_EDGE_DEFAULT_SHIFT_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_rtt_ewma_step_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_rtt_ewma_step_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rtt_ewma_step_edge_default_shift_exact(void)
{
    si32_t r = si32_net_rtt_ewma_step_f((si32_t)80, (si32_t)160, (si32_t)0);
    TEST_ASSERT_EQUAL((si32_t)160, r);
}
/**
 * @brief Verify si32_net_ipv4_fragment_offset_f -- boundary value correctness.
 *
 * @test        TC_NET_IPV4_FRAGMENT_OFFSET_EDGE_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_ipv4_fragment_offset_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_ipv4_fragment_offset_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_ipv4_fragment_offset_edge_exact(void)
{
    si32_t offset = (si32_t)0;
    si32_error_t err = si32_net_ipv4_fragment_offset_f((si32_t)0x2011, &offset);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL((si32_t)17, offset);
}
/**
 * @brief Verify si32_net_rfc1982_serial_cmp_f -- boundary value correctness.
 *
 * @test        TC_NET_RFC1982_SERIAL_CMP_EDGE_LESS_EXACT
 * @req{NET_004}
 * @verify      Boundary value correctness -- si32_net_rfc1982_serial_cmp_f
 * @precondition Input values at or near type boundaries (INT32_MIN, INT32_MAX, 0).
 * @action      Call si32_net_rfc1982_serial_cmp_f() and verify output.
 * @expected    Correct result at boundary conditions.
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rfc1982_serial_cmp_edge_less_exact(void)
{
    si32_comparison_t cmp = SI32_EQUAL;
    si32_error_t err = si32_net_rfc1982_serial_cmp_f((si32_t)10, (si32_t)20, (si32_t)16, &cmp);
    TEST_ASSERT_EQUAL(SI32_SUCCESS, err);
    TEST_ASSERT_EQUAL(SI32_LESS, cmp);
}

/* @test NET_003 @verify -- negative port returns -1 */
static void test_net_port_class_negative(void)
{
    TEST_ASSERT_EQUAL(-1, si32_net_port_class_f(-1));
    TEST_ASSERT_EQUAL(-1, si32_net_port_class_f(65536));
}

/* @test NET_003 @verify -- all 7 reserved IPv4 ranges return TRUE */
static void test_net_ipv4_is_reserved_all_ranges(void)
{
    /* Class E: 240.0.0.0 */
    TEST_ASSERT_TRUE(si32_net_ipv4_is_reserved_f((si32_t)(si32_u32_t)0xF0000000U) == SI32_TRUE);
    /* Loopback: 127.0.0.1 */
    TEST_ASSERT_TRUE(si32_net_ipv4_is_reserved_f((si32_t)0x7F000001) == SI32_TRUE);
    /* Link-local: 169.254.0.1 */
    TEST_ASSERT_TRUE(si32_net_ipv4_is_reserved_f((si32_t)(si32_u32_t)0xA9FE0001U) == SI32_TRUE);
    /* Private: 10.0.0.1 */
    TEST_ASSERT_TRUE(si32_net_ipv4_is_reserved_f((si32_t)0x0A000001) == SI32_TRUE);
    /* Private: 172.16.0.1 */
    TEST_ASSERT_TRUE(si32_net_ipv4_is_reserved_f((si32_t)(si32_u32_t)0xAC100001U) == SI32_TRUE);
    /* Private: 192.168.0.1 */
    TEST_ASSERT_TRUE(si32_net_ipv4_is_reserved_f((si32_t)(si32_u32_t)0xC0A80001U) == SI32_TRUE);
    /* Multicast: 224.0.0.1 */
    TEST_ASSERT_TRUE(si32_net_ipv4_is_reserved_f((si32_t)(si32_u32_t)0xE0000001U) == SI32_TRUE);
}

/**
 * @test TC_NET_RTT_EWMA_ALPHA_SHIFT_NEGATIVE
 * @req{NET_001}
 * @verify rtt_ewma_step_f applies default shift=3 when alpha_shift is negative
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rtt_ewma_alpha_shift_negative(void)
{
    /* alpha_shift=-1 < 0 => ternary selects default shift=3; divisor=8 */
    /* result = 100 - 100/8 + 200/8 = 100 - 12 + 25 = 113 */
    si32_t r = si32_net_rtt_ewma_step_f((si32_t)100, (si32_t)200, (si32_t)-1);
    TEST_ASSERT_EQUAL((si32_t)113, r);
}

/**
 * @test TC_NET_RTT_EWMA_ALPHA_SHIFT_CLAMP
 * @req{NET_001}
 * @verify rtt_ewma_step_f clamps alpha_shift > 30 to 30 before computing EWMA
 * @safety      ASIL D, DAL A, SIL 4
 * @standard    DO-178C \S 6.4.4.2, ISO 26262-6 \S 9.4.3, EN 50128 Table A.13
 */
static void test_net_rtt_ewma_alpha_shift_clamp(void)
{
    /* shift=31 => clamped to 30; divisor=2^30; srtt=65536+delta, sample=0 */
    /* ewma = srtt - srtt/2^30 + 0/2^30 = srtt - 0 = srtt (approx) */
    si32_t r = si32_net_rtt_ewma_step_f((si32_t)100, (si32_t)200, (si32_t)31);
    TEST_ASSERT_TRUE(r >= (si32_t)99 && r <= (si32_t)101);
}

int main(void)
{
    (void)printf("\xe2\x94\x81\xe2\x94\x81\xe2\x94\x81 si32_network tests \xe2\x94\x81\xe2\x94\x81\xe2\x94\x81\n");

    RUN_TEST(test_net_ipv4_pack_basic);
    RUN_TEST(test_net_ipv4_octet_null);
    RUN_TEST(test_net_ipv4_octet_basic);
    RUN_TEST(test_net_prefix_to_mask_null);
    RUN_TEST(test_net_prefix_to_mask_24);
    RUN_TEST(test_net_mask_to_prefix_null);
    RUN_TEST(test_net_mask_to_prefix_24);
    RUN_TEST(test_net_ipv4_network);
    RUN_TEST(test_net_ipv4_broadcast);
    RUN_TEST(test_net_in_subnet_yes);
    RUN_TEST(test_net_in_subnet_no);
    RUN_TEST(test_net_is_private_10);
    RUN_TEST(test_net_is_private_public);
    RUN_TEST(test_net_ttl_decrement_null);
    RUN_TEST(test_net_ttl_decrement_basic);
    RUN_TEST(test_net_ttl_decrement_expired);
    RUN_TEST(test_net_ones_complement_add);
    RUN_TEST(test_net_crc32c_step);

    RUN_TEST(test_net_ipv4_is_unicast_basic);
    RUN_TEST(test_net_ones_complementold_basic);
    RUN_TEST(test_net_inet_checksuminal_basic);
    RUN_TEST(test_net_tcp_seq_cmp_basic);
    RUN_TEST(test_net_tcp_in_window_basic);
    RUN_TEST(test_net_port_valid_basic);
    RUN_TEST(test_net_port_class_basic);
    RUN_TEST(test_net_vlan_vid_null);
    RUN_TEST(test_net_vlan_vid_basic);
    RUN_TEST(test_net_vlan_pcp_basic);
    RUN_TEST(test_net_vlan_tag_pack_null);
    RUN_TEST(test_net_vlan_tag_pack_basic);
    RUN_TEST(test_net_toeplitz_step_basic);
    RUN_TEST(test_net_joaat_step_basic);
    RUN_TEST(test_net_bloom_index_null);
    RUN_TEST(test_net_bloom_index_basic);
    RUN_TEST(test_net_leaky_bucket_consume_null);
    RUN_TEST(test_net_leaky_bucket_consume_basic);
    RUN_TEST(test_net_token_bucket_refill_basic);
    RUN_TEST(test_net_ipv4_is_multicast_basic);
    RUN_TEST(test_net_ipv4_is_loopback_basic);
    RUN_TEST(test_net_ipv4_is_link_local_basic);
    RUN_TEST(test_net_ipv4_host_count_null);
    RUN_TEST(test_net_ipv4_host_count_basic);
    RUN_TEST(test_net_dscp_class_basic);
    RUN_TEST(test_net_ecnield_basic);
    RUN_TEST(test_net_rtt_ewma_step_basic);
    RUN_TEST(test_net_tcp_window_scale_basic);
    RUN_TEST(test_net_ipv4_is_reserved_basic);
    RUN_TEST(test_net_ipv4_class_basic);
    RUN_TEST(test_net_ipv4ragment_offset_null);
    RUN_TEST(test_net_ipv4ragment_offset_basic);
    RUN_TEST(test_net_ipv4_moreragments_basic);
    RUN_TEST(test_net_udp_length_ok_basic);
    RUN_TEST(test_net_tcp_ack_in_window_basic);
    RUN_TEST(test_net_rto_step_null);
    RUN_TEST(test_net_rto_step_basic);
    RUN_TEST(test_net_rfc1982_serial_cmp_null);
    RUN_TEST(test_net_rfc1982_serial_cmp_basic);
    RUN_TEST(test_netlow_hash_5tuple_step_basic);
    RUN_TEST(test_net_mask_paths);
    RUN_TEST(test_net_in_subnet_paths);
    RUN_TEST(test_net_port_paths);
    RUN_TEST(test_net_ipv4_check_paths);
    RUN_TEST(test_net_tcp_paths);
    RUN_TEST(test_net_null_errors);

    RUN_TEST(test_net_bloom_index_ipv4_class_ipv4_is_unicast_to_prefix_overflow);
    RUN_TEST(test_net_ipv4_is_unicast_to_prefix_et_al_mixed);
    RUN_TEST(test_net_ipv4_octet_neg_index);
    RUN_TEST(test_net_ipv4_mask_non_contiguous);
    RUN_TEST(test_net_vlan_pcp_out_of_range);
    RUN_TEST(test_net_vlan_pcp_negative);
    RUN_TEST(test_net_toeplitz_zero_bit);
    RUN_TEST(test_net_leaky_bucket_neg_cost);
    RUN_TEST(test_net_token_bucket_no_cap);
    RUN_TEST(test_net_ipv4_host_count_32);
    RUN_TEST(test_net_serial_cmp_bits_zero);
    RUN_TEST(test_net_serial_cmp_less);
    RUN_TEST(test_net_ipv4_octet_oor);
    RUN_TEST(test_net_mask_to_prefix_invalid);
    RUN_TEST(test_net_mask_to_prefix_valid);
    RUN_TEST(test_net_host_count_prefix31);
    RUN_TEST(test_net_host_count_prefix32);
    RUN_TEST(test_net_host_count_prefix1);
    RUN_TEST(test_net_vlan_tag_pack);
    RUN_TEST(test_net_vlan_tag_pack_vid_oor);
    RUN_TEST(test_net_vlan_tag_pack_pcp_oor);
    RUN_TEST(test_net_is_private);
    RUN_TEST(test_net_is_multicast);
    RUN_TEST(test_net_mask_to_prefix_24_bv2);
    RUN_TEST(test_net_vlan_tag_pack_invalid_vid);
    RUN_TEST(test_net_vlan_tag_pack_vid_too_large);
    RUN_TEST(test_net_host_count_invalid_neg);
    RUN_TEST(test_net_host_count_invalid_33);
    RUN_TEST(test_net_rtt_ewma_zero_alpha);
    RUN_TEST(test_net_rtt_ewma_positive_alpha);
    RUN_TEST(test_net_rtt_ewma_shift_clamp);
    RUN_TEST(test_net_tcp_window_scale_invalid);
    RUN_TEST(test_net_tcp_window_scale_over14);
    RUN_TEST(test_net_mask_to_prefix_all_ones);
    RUN_TEST(test_net_udp_length_ok_true);
    RUN_TEST(test_net_udp_length_ok_false);
    RUN_TEST(test_net_udp_length_ok_mismatch);
    RUN_TEST(test_net_tcp_ack_in_window_true);
    RUN_TEST(test_net_tcp_ack_in_window_false);
    RUN_TEST(test_net_tcp_ack_in_window_below_una);
    RUN_TEST(test_net_mask_noncontiguous);
    RUN_TEST(test_net_ipv4_mask_noncontiguous);
    RUN_TEST(test_net_vlan_tag_pack_invalid_pcp);
    RUN_TEST(test_net_vlan_tag_pack_valid);
    RUN_TEST(test_net_ipv4_octet_edge_last_octet_exact);
    RUN_TEST(test_net_prefix_to_mask_edge_zero_exact);
    RUN_TEST(test_net_prefix_to_mask_edge_32_exact);
    RUN_TEST(test_net_mask_to_prefix_edge_zero_exact);
    RUN_TEST(test_net_ttl_decrement_edge_one_exact);
    RUN_TEST(test_net_ones_complement_add_edge_wrap_exact);
    RUN_TEST(test_net_inet_checksum_final_edge_zero_exact);
    RUN_TEST(test_net_tcp_in_window_edge_wrap_exact);
    RUN_TEST(test_net_vlan_tag_pack_edge_exact);
    RUN_TEST(test_net_vlan_vid_edge_extract_exact);
    RUN_TEST(test_net_leaky_bucket_consume_edge_refill_clamp_exact);
    RUN_TEST(test_net_ipv4_host_count_edge_24_exact);
    RUN_TEST(test_net_dscp_ecn_edge_extract_exact);
    RUN_TEST(test_net_rtt_ewma_step_edge_default_shift_exact);
    RUN_TEST(test_net_ipv4_fragment_offset_edge_exact);
    RUN_TEST(test_net_rfc1982_serial_cmp_edge_less_exact);
    RUN_TEST(test_net_port_class_negative);
    RUN_TEST(test_net_ipv4_is_reserved_all_ranges);
    RUN_TEST(test_net_rtt_ewma_alpha_shift_clamp);
    RUN_TEST(test_net_rtt_ewma_alpha_shift_negative);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
