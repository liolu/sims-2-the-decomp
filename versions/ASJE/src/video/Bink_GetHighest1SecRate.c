/* compiler: 1.2/sp3 */
#include "m2c.h"

extern u32 mult64anddiv(u32, s32, s32);

/* Finds the heaviest second of the video in the frame offset table frameOffsets. Returns its size, writes the
 * start frame and whether all frames are key frames. */
u32 Bink_GetHighest1SecRate(s32 frameCount, u32 *frameOffsets, s32 frameRate, s32 *outFrame, s32 *outAllKeys) {
    s32 lim;
    u32 bestSize;
    s32 bestFrame;
    s32 i;
    s32 allKeys;
    s32 j;
    u32 bytes;

    bestSize  = 0;
    lim       = frameCount - frameRate;
    bestFrame = 0;
    i         = 0;
    allKeys   = 1;
    for (; i < lim; i++) {
        j     = frameRate + i;
        bytes = frameOffsets[j] - frameOffsets[i];
        if (bytes > bestSize) {
            bestFrame = i;
            bestSize  = bytes;
        }
    }
    if (bestSize == 0) {
        bestSize = mult64anddiv(frameOffsets[frameCount] - frameOffsets[0], frameRate, frameCount);
    }
    for (j = 0; j < frameCount; j++) {
        if ((frameOffsets[j] & 1) == 0) {
            allKeys = 0;
            break;
        }
    }
    *outAllKeys = allKeys;
    *outFrame   = bestFrame;
    return bestSize;
}
