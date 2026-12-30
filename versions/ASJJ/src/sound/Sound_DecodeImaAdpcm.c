/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

extern const u16 data_02128304[];
extern const s8 data_021282f4[];

/* Decodes IMA ADPCM: dst = output, src = data with a 4-byte header, sampleCount = sample count, is16 = 1 for
 * 16-bit output, 0 for 8-bit. */
void Sound_DecodeImaAdpcm(void *dst, u32 *src, u32 sampleCount, s32 is16) {
    u32 i;
    s32 stepIndex;
    s32 step;
    u32 packedBits;
    s32 nibble;
    s32 diff;
    s32 predictor;
    stepIndex = ((u8 *) src)[2] & 0x7f;
    predictor = *(s16 *) src;
    step      = data_02128304[stepIndex];
    src++;
    for (i = 0; i < sampleCount; i++) {
        if ((i & 7) == 0) {
            packedBits = *src++;
        }
        nibble = packedBits & 0xf;
        packedBits >>= 4;
        diff = step >> 3;
        if (nibble & 1) {
            diff += step >> 2;
        }
        if (nibble & 2) {
            diff += step >> 1;
        }
        if (nibble & 4) {
            diff += step;
        }
        if (nibble & 8) {
            diff = -diff;
        }
        predictor += diff;
        if (predictor >= 0x8000) {
            predictor = 0x7fff;
        } else if (predictor < -0x8000) {
            predictor = -0x8000;
        }
        if (is16) {
            ((s16 *) dst)[i] = predictor;
        } else {
            ((s8 *) dst)[i] = predictor >> 8;
        }
        stepIndex += data_021282f4[nibble];
        if (stepIndex < 0) {
            stepIndex = 0;
        } else if (stepIndex > 0x58) {
            stepIndex = 0x58;
        }
        step = data_02128304[stepIndex];
    }
}
