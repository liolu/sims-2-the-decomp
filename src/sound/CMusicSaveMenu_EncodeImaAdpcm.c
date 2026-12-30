/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s8 data_02125a50[];
extern u16 data_02125ae8[];
void Mem_Set(void *p, s32 v, s32 n);

/* Compresses len 16-bit samples (src) into 4-bit IMA ADPCM in dst, with a 4-byte header; used for the sound
 * recorded by the player. */
void CMusicSaveMenu_EncodeImaAdpcm(s32 arg0, s32 *dst, s16 *src, s32 sampleCount) {
    s32 paddedCount;
    s32 predictor;
    s32 stepIndex;
    s32 step;
    s32 i;
    s32 j;
    s32 sample;
    s32 diff;
    s32 code;
    u32 mask;
    s32 stepBit;
    s32 delta;

    paddedCount = (sampleCount + 7) & ~7;
    predictor   = 0;
    step        = data_02125ae8[0];
    stepIndex   = 0;
    Mem_Set(dst, 0, paddedCount / 2);
    i      = 0;
    dst[0] = 0;
    for (; i < paddedCount; i++) {
        if (i >= sampleCount) {
            sample = 0;
        } else {
            sample = src[i];
        }
        diff = sample - predictor;
        if (diff >= 0) {
            code = 0;
        } else {
            diff = -diff;
            code = 8;
        }
        mask    = 4;
        stepBit = step;
        for (j = 0; j < 3; j++) {
            if (diff >= stepBit) {
                code |= mask;
                diff -= stepBit;
            }
            stepBit >>= 1;
            mask >>= 1;
        }
        dst[(i >> 3) + 1] |= code << ((i & 7) * 4);
        delta = step >> 3;
        if (code & 4) {
            delta += step;
        }
        if (code & 2) {
            delta += step >> 1;
        }
        if (code & 1) {
            delta += step >> 2;
        }
        if (code & 8) {
            delta = -delta;
        }
        predictor += delta;
        if (predictor > 0x7fff) {
            predictor = 0x7fff;
        } else if (predictor < -0x8000) {
            predictor = -0x8000;
        }
        stepIndex += data_02125a50[code];
        if (stepIndex < 0) {
            stepIndex = 0;
        } else if (stepIndex > 88) {
            stepIndex = 88;
        }
        step = data_02125ae8[stepIndex];
    }
}
