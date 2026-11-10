/*
 * Minimal portable SSE2-to-NEON mapping for keyhunt on ARM/AArch64 (Android NDK & Termux)
 * MIT License
 */
#ifndef KEYHUNT_SSE2NEON_H
#define KEYHUNT_SSE2NEON_H

#if defined(__aarch64__) || defined(__arm__) || defined(_M_ARM64)

#include <arm_neon.h>
#include <stdint.h>
#include <string.h>

typedef uint32x4_t __m128i;

static inline __m128i _mm_setzero_si128(void) {
    return vdupq_n_u32(0);
}

static inline __m128i _mm_cmpeq_epi32(__m128i a, __m128i b) {
    return vceqq_u32(a, b);
}

static inline __m128i _mm_andnot_si128(__m128i a, __m128i b) {
    // SSE andnot(a, b) computes (~a) & b
    // NEON vbicq_u32(b, a) computes b & (~a)
    return vbicq_u32(b, a);
}

static inline __m128i _mm_xor_si128(__m128i a, __m128i b) {
    return veorq_u32(a, b);
}

static inline __m128i _mm_or_si128(__m128i a, __m128i b) {
    return vorrq_u32(a, b);
}

static inline __m128i _mm_and_si128(__m128i a, __m128i b) {
    return vandq_u32(a, b);
}

static inline __m128i _mm_add_epi32(__m128i a, __m128i b) {
    return vaddq_u32(a, b);
}

#define _mm_slli_epi32(a, imm) vshlq_n_u32((a), (imm))
#define _mm_srli_epi32(a, imm) vshrq_n_u32((a), (imm))

static inline __m128i _mm_set1_epi32(int val) {
    return vdupq_n_u32((uint32_t)val);
}

static inline __m128i _mm_set_epi32(int e3, int e2, int e1, int e0) {
    uint32_t __attribute__((aligned(16))) data[4] = { (uint32_t)e0, (uint32_t)e1, (uint32_t)e2, (uint32_t)e3 };
    return vld1q_u32(data);
}

static inline __m128i _mm_set_epi8(char e15, char e14, char e13, char e12,
                                   char e11, char e10, char e9, char e8,
                                   char e7, char e6, char e5, char e4,
                                   char e3, char e2, char e1, char e0) {
    uint8_t __attribute__((aligned(16))) data[16] = {
        (uint8_t)e0, (uint8_t)e1, (uint8_t)e2, (uint8_t)e3,
        (uint8_t)e4, (uint8_t)e5, (uint8_t)e6, (uint8_t)e7,
        (uint8_t)e8, (uint8_t)e9, (uint8_t)e10, (uint8_t)e11,
        (uint8_t)e12, (uint8_t)e13, (uint8_t)e14, (uint8_t)e15
    };
    return vreinterpretq_u32_u8(vld1q_u8(data));
}

static inline __m128i _mm_load_si128(const __m128i* p) {
    return vld1q_u32((const uint32_t*)p);
}

static inline void _mm_store_si128(__m128i* p, __m128i a) {
    vst1q_u32((uint32_t*)p, a);
}

static inline __m128i _mm_unpacklo_epi32(__m128i a, __m128i b) {
    uint32x4x2_t zipped = vzipq_u32(a, b);
    return zipped.val[0];
}

static inline __m128i _mm_unpackhi_epi32(__m128i a, __m128i b) {
    uint32x4x2_t zipped = vzipq_u32(a, b);
    return zipped.val[1];
}

static inline __m128i _mm_shuffle_epi8(__m128i a, __m128i mask) {
    uint8x16_t tbl = vreinterpretq_u8_u32(a);
    uint8x16_t idx = vreinterpretq_u8_u32(mask);
#if defined(__aarch64__) || defined(_M_ARM64)
    uint8x16_t res = vqtbl1q_u8(tbl, idx);
#else
    uint8x8x2_t tblx2 = { vget_low_u8(tbl), vget_high_u8(tbl) };
    uint8x8_t res_lo = vtbl2_u8(tblx2, vget_low_u8(idx));
    uint8x8_t res_hi = vtbl2_u8(tblx2, vget_high_u8(idx));
    uint8x16_t res = vcombine_u8(res_lo, res_hi);
#endif
    return vreinterpretq_u32_u8(res);
}

#endif // ARM/AArch64

#endif // KEYHUNT_SSE2NEON_H
