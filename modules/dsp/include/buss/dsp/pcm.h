#ifndef BUSS_PCM_H
#define BUSS_PCM_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Return -1 for null pointers with nonzero count. Buffers must not overlap. */
int buss_pcm16_encode(const float* src, int16_t* dst, size_t count);
int buss_pcm16_decode(const int16_t* src, float* dst, size_t count);
int16_t buss_q15_mul(int16_t a, int16_t b);
int32_t buss_q31_mul(int32_t a, int32_t b);
#ifdef __cplusplus
}
#endif
#endif
