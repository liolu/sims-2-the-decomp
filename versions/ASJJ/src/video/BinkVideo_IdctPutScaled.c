/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 gBinkQuantTables[][64];
void BinkVideo_IdctPutScaledCore(u8 *dst, s32 pitch, s16 *in, s32 *q);

/* Inverse DCT of an intra block scaled up to 16x16, using the quantization table selected by level in
 * gBinkQuantTables. */
void BinkVideo_IdctPutScaled(u8 *dst, s32 pitch, s16 *in, s32 level) {
    BinkVideo_IdctPutScaledCore(dst, pitch, in, gBinkQuantTables[level]);
}
