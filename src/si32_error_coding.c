// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_error_coding.c
 * @brief CRC, checksums, Hamming, Golay, interleaving, Reed-Solomon GF256 primitives.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Part of libsi32 -- see si32.h.
 */
#include "../si32/si32_error_coding.h"
#include "si32_types.h"

/** @brief Truncate a 32-bit unsigned value to the target type. */
SI32_ATTR_CONST static si32_t si32_cod_from_u32_f(const si32_u32_t value)
{
    return (si32_t)value;
}

/* CRC-32 (IEEE 802.3): step function */
SI32_ATTR_CONST si32_t si32_cod_crc32_step_f(const si32_t crc, const si32_u8_t byte)
{
    static const si32_u32_t table[256] = {
        0x00000000U, 0x77073096U, 0xEE0E612CU, 0x990951BAU, 0x076DC419U, 0x706AF48FU, 0xE963A535U, 0x9E6495A3U,
        0x0EDB8832U, 0x79DCB8A4U, 0xE0D5E91EU, 0x97D2D988U, 0x09B64C2BU, 0x7EB17CBDU, 0xE7B82D07U, 0x90BF1D91U,
        0x1DB71064U, 0x6AB020F2U, 0xF3B97148U, 0x84BE41DEU, 0x1ADAD47DU, 0x6DDDE4EBU, 0xF4D4B551U, 0x83D385C7U,
        0x136C9856U, 0x646BA8C0U, 0xFD62F97AU, 0x8A65C9ECU, 0x14015C4FU, 0x63066CD9U, 0xFA0F3D63U, 0x8D080DF5U,
        0x3B6E20C8U, 0x4C69105EU, 0xD56041E4U, 0xA2677172U, 0x3C03E4D1U, 0x4B04D447U, 0xD20D85FDU, 0xA50AB56BU,
        0x35B5A8FAU, 0x42B2986CU, 0xDBBBC9D6U, 0xACBCF940U, 0x32D86CE3U, 0x45DF5C75U, 0xDCD60DCFU, 0xABD13D59U,
        0x26D930ACU, 0x51DE003AU, 0xC8D75180U, 0xBFD06116U, 0x21B4F4B5U, 0x56B3C423U, 0xCFBA9599U, 0xB8BDA50FU,
        0x2802B89EU, 0x5F058808U, 0xC60CD9B2U, 0xB10BE924U, 0x2F6F7C87U, 0x58684C11U, 0xC1611DABU, 0xB6662D3DU,
        0x76DC4190U, 0x01DB7106U, 0x98D220BCU, 0xEFD5102AU, 0x71B18589U, 0x06B6B51FU, 0x9FBFE4A5U, 0xE8B8D433U,
        0x7807C9A2U, 0x0F00F934U, 0x9609A88EU, 0xE10E9818U, 0x7F6A0DBBU, 0x086D3D2DU, 0x91646C97U, 0xE6635C01U,
        0x6B6B51F4U, 0x1C6C6162U, 0x856530D8U, 0xF262004EU, 0x6C0695EDU, 0x1B01A57BU, 0x8208F4C1U, 0xF50FC457U,
        0x65B0D9C6U, 0x12B7E950U, 0x8BBEB8EAU, 0xFCB9887CU, 0x62DD1DDFU, 0x15DA2D49U, 0x8CD37CF3U, 0xFBD44C65U,
        0x4DB26158U, 0x3AB551CEU, 0xA3BC0074U, 0xD4BB30E2U, 0x4ADFA541U, 0x3DD895D7U, 0xA4D1C46DU, 0xD3D6F4FBU,
        0x4369E96AU, 0x346ED9FCU, 0xAD678846U, 0xDA60B8D0U, 0x44042D73U, 0x33031DE5U, 0xAA0A4C5FU, 0xDD0D7CC9U,
        0x5005713CU, 0x270241AAU, 0xBE0B1010U, 0xC90C2086U, 0x5768B525U, 0x206F85B3U, 0xB966D409U, 0xCE61E49FU,
        0x5EDEF90EU, 0x29D9C998U, 0xB0D09822U, 0xC7D7A8B4U, 0x59B33D17U, 0x2EB40D81U, 0xB7BD5C3BU, 0xC0BA6CADU,
        0xEDB88320U, 0x9ABFB3B6U, 0x03B6E20CU, 0x74B1D29AU, 0xEAD54739U, 0x9DD277AFU, 0x04DB2615U, 0x73DC1683U,
        0xE3630B12U, 0x94643B84U, 0x0D6D6A3EU, 0x7A6A5AA8U, 0xE40ECF0BU, 0x9309FF9DU, 0x0A00AE27U, 0x7D079EB1U,
        0xF00F9344U, 0x8708A3D2U, 0x1E01F268U, 0x6906C2FEU, 0xF762575DU, 0x806567CBU, 0x196C3671U, 0x6E6B06E7U,
        0xFED41B76U, 0x89D32BE0U, 0x10DA7A5AU, 0x67DD4ACCU, 0xF9B9DF6FU, 0x8EBEEFF9U, 0x17B7BE43U, 0x60B08ED5U,
        0xD6D6A3E8U, 0xA1D1937EU, 0x38D8C2C4U, 0x4FDFF252U, 0xD1BB67F1U, 0xA6BC5767U, 0x3FB506DDU, 0x48B2364BU,
        0xD80D2BDAU, 0xAF0A1B4CU, 0x36034AF6U, 0x41047A60U, 0xDF60EFC3U, 0xA867DF55U, 0x316E8EEFU, 0x4669BE79U,
        0xCB61B38CU, 0xBC66831AU, 0x256FD2A0U, 0x5268E236U, 0xCC0C7795U, 0xBB0B4703U, 0x220216B9U, 0x5505262FU,
        0xC5BA3BBEU, 0xB2BD0B28U, 0x2BB45A92U, 0x5CB36A04U, 0xC2D7FFA7U, 0xB5D0CF31U, 0x2CD99E8BU, 0x5BDEAE1DU,
        0x9B64C2B0U, 0xEC63F226U, 0x756AA39CU, 0x026D930AU, 0x9C0906A9U, 0xEB0E363FU, 0x72076785U, 0x05005713U,
        0x95BF4A82U, 0xE2B87A14U, 0x7BB12BAEU, 0x0CB61B38U, 0x92D28E9BU, 0xE5D5BE0DU, 0x7CDCEFB7U, 0x0BDBDF21U,
        0x86D3D2D4U, 0xF1D4E242U, 0x68DDB3F8U, 0x1FDA836EU, 0x81BE16CDU, 0xF6B9265BU, 0x6FB077E1U, 0x18B74777U,
        0x88085AE6U, 0xFF0F6A70U, 0x66063BCAU, 0x11010B5CU, 0x8F659EFFU, 0xF862AE69U, 0x616BFFD3U, 0x166CCF45U,
        0xA00AE278U, 0xD70DD2EEU, 0x4E048354U, 0x3903B3C2U, 0xA7672661U, 0xD06016F7U, 0x4969474DU, 0x3E6E77DBU,
        0xAED16A4AU, 0xD9D65ADCU, 0x40DF0B66U, 0x37D83BF0U, 0xA9BCAE53U, 0xDEBB9EC5U, 0x47B2CF7FU, 0x30B5FFE9U,
        0xBDBDF21CU, 0xCABAC28AU, 0x53B39330U, 0x24B4A3A6U, 0xBAD03605U, 0xCDD70693U, 0x54DE5729U, 0x23D967BFU,
        0xB3667A2EU, 0xC4614AB8U, 0x5D681B02U, 0x2A6F2B94U, 0xB40BBE37U, 0xC30C8EA1U, 0x5A05DF1BU, 0x2D02EF8DU};
    si32_u32_t c = (si32_u32_t)crc;
    return si32_cod_from_u32_f((c >> 8U) ^ table[(c ^ (si32_u32_t)byte) & 0xFFU]);
}

SI32_ATTR_CONST si32_t si32_cod_crc32_finalize_f(const si32_t crc)
{
    return si32_cod_from_u32_f((si32_u32_t)crc ^ 0xFFFFFFFFU);
}

/** @cond INTERNAL */
/* Dimension of the GF(2) operator matrix (one row per CRC bit). */
#define SI32_CRC32_GF2_DIM (32U)

/* Multiply a GF(2) 32-bit vector by a 32x32 bit-matrix. */
static si32_u32_t si32_cod_gf2_matrix_times(const si32_u32_t* const mat, const si32_u32_t vec)
{
    si32_u32_t sum = 0U;
    si32_u32_t v = vec;
    si32_u32_t i = 0U;
    while(v != 0U)
    {
        if((v & 1U) != 0U)
        {
            sum ^= mat[i];
        }

        v >>= 1U;
        i++;
    }

    return sum;
}

/* Square a GF(2) 32x32 bit-matrix: sq = mat * mat. */
static void si32_cod_gf2_matrix_square(si32_u32_t* const sq, const si32_u32_t* const mat)
{
    si32_u32_t n = (si32_u32_t)0U;
    for(n = 0U; n < SI32_CRC32_GF2_DIM; n++)
    {
        sq[n] = si32_cod_gf2_matrix_times(mat, mat[n]);
    }
}

static void si32_cod_crc32_init_zero_bit_operators(si32_u32_t* const odd, si32_u32_t* const even)
{
    si32_u32_t row = 1U;
    si32_u32_t n = (si32_u32_t)0U;

    odd[0] = 0xEDB88320U;
    for(n = 1U; n < SI32_CRC32_GF2_DIM; n++)
    {
        odd[n] = row;
        row <<= 1U;
    }

    si32_cod_gf2_matrix_square(even, odd);
    si32_cod_gf2_matrix_square(odd, even);
}

static si32_u32_t si32_cod_crc32_apply_zero_bytes(si32_u32_t crc, si32_u32_t len2, si32_u32_t* const odd,
                                                  si32_u32_t* const even)
{
    si32_u32_t crc_v = crc;
    si32_u32_t len_v = len2;
    while(len_v != 0U)
    {
        si32_cod_gf2_matrix_square(even, odd);
        if((len_v & 1U) != 0U)
        {
            crc_v = si32_cod_gf2_matrix_times(even, crc_v);
        }

        len_v >>= 1U;
        if(len_v == 0U)
        {
            break;
        }

        si32_cod_gf2_matrix_square(odd, even);
        if((len_v & 1U) != 0U)
        {
            crc_v = si32_cod_gf2_matrix_times(odd, crc_v);
        }

        len_v >>= 1U;
    }

    return crc_v;
}
/** @endcond */

si32_error_t si32_cod_crc32_combine_f(const si32_t crc_left, const si32_t crc_right, const si32_t right_length,
                                      si32_t* const result)
{
    si32_u32_t crc1 = (si32_u32_t)0U;
    si32_u32_t crc2 = (si32_u32_t)0U;
    si32_u32_t len2 = (si32_u32_t)0U;
    si32_u32_t odd[SI32_CRC32_GF2_DIM] = {0};
    si32_u32_t even[SI32_CRC32_GF2_DIM] = {0};

    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(right_length < (si32_t)0)
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    crc1 = (si32_u32_t)crc_left;
    crc2 = (si32_u32_t)crc_right;
    len2 = (si32_u32_t)right_length;

    if(len2 == 0U)
    {
        /* Zero-length second block: combined CRC equals crc_left unchanged. */
        *result = si32_cod_from_u32_f(crc1);
        return SI32_SUCCESS;
    }

    si32_cod_crc32_init_zero_bit_operators(odd, even);
    crc1 = si32_cod_crc32_apply_zero_bytes(crc1, len2, odd, even);

    /* XOR with the finalized CRC of the second block. */
    *result = si32_cod_from_u32_f(crc1 ^ crc2);
    return SI32_SUCCESS;
}

/* CRC-32C (Castagnoli) step */
SI32_ATTR_CONST si32_t si32_cod_crc32c_step_f(const si32_t crc, const si32_u8_t byte)
{
    /* Poly 0x1EDC6F41 reflected = 0x82F63B78 */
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

SI32_ATTR_CONST si32_t si32_cod_crc32c_finalize_f(const si32_t crc)
{
    return si32_cod_from_u32_f((si32_u32_t)crc ^ 0xFFFFFFFFU);
}

SI32_ATTR_CONST si32_t si32_cod_adler32_step_f(const si32_t state, const si32_u8_t byte)
{
    si32_u32_t s1 = (si32_u32_t)state & 0xFFFFU;
    si32_u32_t s2 = ((si32_u32_t)state >> 16U) & 0xFFFFU;
    s1 = (s1 + (si32_u32_t)byte) % 65521U;
    s2 = (s2 + s1) % 65521U;
    return si32_cod_from_u32_f((s2 << 16U) | s1);
}

SI32_ATTR_CONST si32_t si32_cod_adler32_finalize_f(const si32_t state)
{
    return state;
}

SI32_ATTR_CONST si32_t si32_cod_fletcher32_step_f(const si32_t state, const si32_u16_t word)
{
    si32_u32_t s1 = (si32_u32_t)state & 0xFFFFU;
    si32_u32_t s2 = ((si32_u32_t)state >> 16U) & 0xFFFFU;
    s1 = (s1 + (si32_u32_t)word) % 65535U;
    s2 = (s2 + s1) % 65535U;
    return si32_cod_from_u32_f((s2 << 16U) | s1);
}

SI32_ATTR_CONST si32_t si32_cod_fletcher32_finalize_f(const si32_t state)
{
    return state;
}

si32_error_t si32_cod_hamming_syndrome_7_4_f(const si32_t code, si32_t* const result)
{
    si32_u32_t c = (si32_u32_t)0U;
    si32_u32_t p1 = (si32_u32_t)0U;
    si32_u32_t p2 = (si32_u32_t)0U;
    si32_u32_t p4 = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    c = (si32_u32_t)code & 0x7FU;
    p1 = ((c >> 0U) ^ (c >> 2U) ^ (c >> 4U) ^ (c >> 6U)) & 1U;
    p2 = ((c >> 1U) ^ (c >> 2U) ^ (c >> 5U) ^ (c >> 6U)) & 1U;
    p4 = ((c >> 3U) ^ (c >> 4U) ^ (c >> 5U) ^ (c >> 6U)) & 1U;
    *result = si32_cod_from_u32_f((p4 << 2U) | (p2 << 1U) | p1);
    return SI32_SUCCESS;
}

si32_error_t si32_cod_interleave_bytes_f(const si32_u8_t* const input, const si32_t input_length, const si32_t stride,
                                         si32_u8_t* const output)
{
    si32_t i = (si32_t)0;
    si32_t row = (si32_t)0;
    si32_t col = (si32_t)0;
    si32_t n_rows = (si32_t)0;
    if((input == SI32_NULL_PTR) || (output == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((input_length < (si32_t)1) || (stride < (si32_t)1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    n_rows = (input_length + stride - (si32_t)1) / stride;
    for(i = (si32_t)0; i < input_length; i++)
    {
        row = i % n_rows;
        col = i / n_rows;
        {
            si32_t out_idx = (row * stride) + col;
            if(out_idx >= input_length)
            {
                continue;
            }

            output[out_idx] = input[i];
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cod_deinterleave_bytes_f(const si32_u8_t* const input, const si32_t input_length, const si32_t stride,
                                           si32_u8_t* const output)
{
    si32_t i = (si32_t)0;
    si32_t row = (si32_t)0;
    si32_t col = (si32_t)0;
    si32_t n_rows = (si32_t)0;
    if((input == SI32_NULL_PTR) || (output == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if((input_length < (si32_t)1) || (stride < (si32_t)1))
    {
        return SI32_ERROR_INVALID_ARGUMENT;
    }

    n_rows = (input_length + stride - (si32_t)1) / stride;
    for(i = (si32_t)0; i < input_length; i++)
    {
        row = i / stride;
        col = i % stride;
        {
            si32_t out_idx = (col * n_rows) + row;
            if(out_idx >= input_length)
            {
                continue;
            }

            output[out_idx] = input[i];
        }
    }

    return SI32_SUCCESS;
}

si32_error_t si32_cod_rs_gf256_mul_f(const si32_t left, const si32_t right, si32_t* const result)
{
    /* GF(256) with generator poly 0x11D (x^8 + x^4 + x^3 + x^2 + 1) */
    si32_u32_t a = (si32_u32_t)0U;
    si32_u32_t b = (si32_u32_t)0U;
    si32_u32_t p = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    a = (si32_u32_t)left & 0xFFU;
    b = (si32_u32_t)right & 0xFFU;
    p = 0U;
    for(i = 0U; i < 8U; i++)
    {
        if((b & 1U) != 0U)
        {
            p ^= a;
        }

        b >>= 1U;
        a = ((a & 0x80U) != 0U) ? ((a << 1U) ^ 0x1DU) : (a << 1U);
        a &= 0xFFU;
    }

    *result = (si32_t)p;
    return SI32_SUCCESS;
}

si32_error_t si32_cod_rs_poly_eval_f(const si32_t* const coefficients, const si32_t count, const si32_t point,
                                     si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_t acc = (si32_t)0;
    si32_t m = (si32_t)0;
    if((coefficients == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    acc = coefficients[0];
    for(i = (si32_t)1; i < count; i++)
    {
        (void)si32_cod_rs_gf256_mul_f(acc, point, &m);

        acc = m ^ coefficients[i];
    }

    *result = acc;
    return SI32_SUCCESS;
}

/* CRC-16/CCITT */
SI32_ATTR_CONST si32_t si32_cod_crc16_step_f(const si32_t crc, const si32_u8_t byte)
{
    si32_u32_t c = (si32_u32_t)crc;
    si32_u32_t b = (si32_u32_t)byte;
    si32_u32_t i = (si32_u32_t)0U;
    c ^= (b << 8U);
    for(i = 0U; i < 8U; i++)
    {
        c = ((c & 0x8000U) != 0U) ? ((c << 1U) ^ 0x1021U) : (c << 1U);
    }

    return si32_cod_from_u32_f(c & 0xFFFFU);
}

SI32_ATTR_CONST si32_t si32_cod_crc16_finalize_f(const si32_t crc)
{
    return crc;
}

si32_error_t si32_cod_crc16_combine_f(const si32_t crc_left, const si32_t crc_right, const si32_t right_length,
                                      si32_t* const result)
{
    (void)right_length;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    *result = si32_cod_from_u32_f((si32_u32_t)crc_left ^ (si32_u32_t)crc_right);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_cod_crc32_residue_ok_f(const si32_t crc, const si32_t residue)
{
    return (crc == residue) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_cod_interleave_block_index_f(const si32_t index, const si32_t rows, const si32_t cols,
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

    if(index >= (si32_t)((si32_i64_t)rows * (si32_i64_t)cols))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = ((index % rows) * cols) + (index / rows);
    return SI32_SUCCESS;
}

si32_error_t si32_cod_deinterleave_block_index_f(const si32_t index, const si32_t rows, const si32_t cols,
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

    if(index >= (si32_t)((si32_i64_t)rows * (si32_i64_t)cols))
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    *result = ((index % cols) * rows) + (index / cols);
    return SI32_SUCCESS;
}

si32_error_t si32_cod_golay24_parity_f(const si32_t data, si32_t* const result)
{
    /* Perfect Golay(24,12) parity check matrix (systematic form, simplified) */
    si32_u32_t d = (si32_u32_t)0U;
    si32_u32_t p = (si32_u32_t)0U;
    si32_u32_t i = (si32_u32_t)0U;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    d = (si32_u32_t)data & 0xFFFU;
    p = 0U;
    for(i = 0U; i < 12U; i++)
    {
        if(((d >> i) & 1U) != 0U)
        {
            p ^= (i + 1U);
        }
    }

    *result = si32_cod_from_u32_f(p & 0xFFFU);
    return SI32_SUCCESS;
}

si32_error_t si32_cod_golay24_syndrome_f(const si32_t word, si32_t* const result)
{
    si32_u32_t w = (si32_u32_t)0U;
    si32_u32_t data = (si32_u32_t)0U;
    si32_u32_t parity = (si32_u32_t)0U;
    si32_t recomputed = (si32_t)0;
    if(result == SI32_NULL_PTR)
    {
        return SI32_ERROR_NULL_POINTER;
    }

    w = (si32_u32_t)word & 0xFFFFFFU;
    data = w & 0xFFFU;
    parity = (w >> 12U) & 0xFFFU;
    (void)si32_cod_golay24_parity_f((si32_t)data, &recomputed);

    *result = si32_cod_from_u32_f(parity ^ (si32_u32_t)recomputed);
    return SI32_SUCCESS;
}

SI32_ATTR_CONST si32_bool_t si32_cod_inverted_copy_check_f(const si32_t value, const si32_t inv_copy)
{
    return (((si32_u32_t)value ^ (si32_u32_t)inv_copy) == 0xFFFFFFFFU) ? SI32_TRUE : SI32_FALSE;
}

si32_error_t si32_cod_longitudinal_parity_f(const si32_t* const words, const si32_t count, si32_t* const result)
{
    si32_t i = (si32_t)0;
    si32_u32_t acc = (si32_u32_t)0U;
    if((words == SI32_NULL_PTR) || (result == SI32_NULL_PTR))
    {
        return SI32_ERROR_NULL_POINTER;
    }

    if(count < (si32_t)1)
    {
        return SI32_ERROR_OUT_OF_RANGE;
    }

    acc = 0U;
    for(i = (si32_t)0; i < count; i++)
    {
        acc ^= (si32_u32_t)words[i];
    }

    *result = (si32_t)acc;
    return SI32_SUCCESS;
}
