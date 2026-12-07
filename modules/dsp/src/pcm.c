#include <buss/dsp/pcm.h>
#include <math.h>
int buss_pcm16_encode(const float* src, int16_t* dst, size_t count) {
    if (count && (!src || !dst)) return -1;
    for (size_t i=0;i<count;++i) {
        float x=src[i];
        if (isnan(x)) x=0;
        if (x>=1) dst[i]=INT16_MAX;
        else if (x<=-1) dst[i]=INT16_MIN;
        else {
            long q=lroundf(x*32768.0f);
            dst[i]=(int16_t)(q>INT16_MAX?INT16_MAX:q);
        }
    }
    return 0;
}
int buss_pcm16_decode(const int16_t* src, float* dst, size_t count) {
    if (count && (!src || !dst)) return -1;
    for(size_t i=0;i<count;++i) dst[i]=src[i]/32768.0f;
    return 0;
}
int16_t buss_q15_mul(int16_t a,int16_t b) {
    int32_t q=(int32_t)a*b/32768;
    return (int16_t)(q>INT16_MAX?INT16_MAX:q);
}
int32_t buss_q31_mul(int32_t a,int32_t b) {
    int64_t q=(int64_t)a*b/INT64_C(2147483648);
    return (int32_t)(q>INT32_MAX?INT32_MAX:q);
}
