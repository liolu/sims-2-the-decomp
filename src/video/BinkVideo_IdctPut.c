/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern s32 gBinkQuantTables[][64];
void BinkVideo_IdctPutCore(u8 *dst, s32 pitch, s16 *in, s32 *q);

/* Inverse DCT of an 8x8 intra block, using the quantization table selected by level in gBinkQuantTables. */
void BinkVideo_IdctPut(u8 *dst, s32 pitch, s16 *in, s32 level) {
    BinkVideo_IdctPutCore(dst, pitch, in, gBinkQuantTables[level]);
}
