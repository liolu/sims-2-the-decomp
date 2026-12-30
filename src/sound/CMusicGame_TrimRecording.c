/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Finds the start of the sound in the microphone recording src (0xA000 16-bit samples), then copies 0x7FC0 samples
 * into dst, padded with silence. */
void CMusicGame_TrimRecording(s32 arg0, s16 *dst, s16 *src) {
    s32 window[64] = {0};
    s32 energy;
    s32 j;
    s32 start;
    s32 old;
    s32 copyCount;
    s32 k;
    s16 *unused;
    s32 i;

    energy = 0;
    j      = 0;
    start  = 0;
    for (i = 1; i < 0xa000; i++) {
        energy -= window[j];
        window[j] = src[i] - *(s16 *) ((s32) src + (i - 1) * 2);
        window[j] = window[j] * window[j];
        energy += window[j];
        j = (j + 1) & ~0x3f;
        if (energy >= 0x400000) {
            start = i - 0x60;
            if (start < 0) {
                start = 0;
            }
            break;
        }
    }
    copyCount = 0x7fc0;
    if (start + 0x7fc0 > 0xa000) {
        copyCount = 0xa000 - start;
    }
    for (k = 0; k < copyCount; k++) {
        dst[k] = src[start + k];
    }
    for (; copyCount < 0x7fc0; copyCount++) {
        dst[copyCount] = 0;
    }
}
