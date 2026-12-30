/* compiler: 1.2/sp3 */
#include "m2c.h"

s32 BinkVideo_GetBundleSize(M2C_UNK, u32, M2C_UNK, M2C_UNK);

/* Computes the size of the decoder's nine read buffers (types, subtypes, colors, patterns, motion, DC, runs) for
 * the given width. */
void BinkVideo_GetBundleSizes(void *sizes, u32 width) {
    M2C_FIELD(sizes, s32 *, 0)    = BinkVideo_GetBundleSize(0x200, width, 4, 1);
    M2C_FIELD(sizes, s32 *, 4)    = BinkVideo_GetBundleSize(0x200, width >> 1, 4, 1);
    M2C_FIELD(sizes, s32 *, 8)    = BinkVideo_GetBundleSize(0x200, width, 8, 0x40);
    M2C_FIELD(sizes, s32 *, 0xC)  = BinkVideo_GetBundleSize(0x200, width, 8, 8);
    M2C_FIELD(sizes, s32 *, 0x10) = BinkVideo_GetBundleSize(0x200, width, 5, 1);
    M2C_FIELD(sizes, s32 *, 0x14) = BinkVideo_GetBundleSize(0x200, width, 5, 1);
    M2C_FIELD(sizes, s32 *, 0x18) = BinkVideo_GetBundleSize(0x200, width, 0xB, 1);
    M2C_FIELD(sizes, s32 *, 0x1C) = BinkVideo_GetBundleSize(0x200, width, 0xB, 1);
    M2C_FIELD(sizes, s32 *, 0x20) = BinkVideo_GetBundleSize(0x200, width, 4, 0x30);
}
