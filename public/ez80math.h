/* Copyright (C) 2026 Tobias Erichsen
 * SPDX-License-Identifier: MIT */
#ifndef EZ80MATH_H
#define EZ80MATH_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define EZ80MATH_VERSION "0.1.10"
/* Truncate v*256/z toward zero. Native ADL int; |v| <= 1023, z in [128, 0xffffff]. */
int ezm_project_signed12(int v, unsigned int z);
/* floor((magnitude * 256) / z); z in [16, 0xffffff]. */
uint32_t ezm_project(uint16_t magnitude, uint32_t z);
/* Signed division by 16384, truncating toward zero. */
int32_t ezm_q14(int32_t x);
int32_t ezm_mul16(int16_t a, int16_t b);
/* Exact products/sum/difference, then division by 16384 toward zero. */
int32_t ezm_mul_q14(int16_t a, int16_t b);
int32_t ezm_madd_q14(int16_t a, int16_t b, int16_t c, int16_t d);
int32_t ezm_msub_q14(int16_t a, int16_t b, int16_t c, int16_t d);
#ifdef __cplusplus
}
#endif
#endif
