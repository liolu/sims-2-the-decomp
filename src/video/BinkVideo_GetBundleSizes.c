/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Func020e22c0Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
} Func020e22c0Obj;

s32 BinkVideo_GetBundleSize(M2C_UNK, u32, M2C_UNK, M2C_UNK);

/* Computes the size of the decoder's nine read buffers (types, subtypes, colors, patterns, motion, DC, runs) for
 * the given width. */
void BinkVideo_GetBundleSizes(void *sizes, u32 width) {
    Func020e22c0Obj *obj = sizes;

    obj->unk_00 = BinkVideo_GetBundleSize(0x200, width, 4, 1);
    obj->unk_04 = BinkVideo_GetBundleSize(0x200, width >> 1, 4, 1);
    obj->unk_08 = BinkVideo_GetBundleSize(0x200, width, 8, 0x40);
    obj->unk_0C = BinkVideo_GetBundleSize(0x200, width, 8, 8);
    obj->unk_10 = BinkVideo_GetBundleSize(0x200, width, 5, 1);
    obj->unk_14 = BinkVideo_GetBundleSize(0x200, width, 5, 1);
    obj->unk_18 = BinkVideo_GetBundleSize(0x200, width, 0xB, 1);
    obj->unk_1C = BinkVideo_GetBundleSize(0x200, width, 0xB, 1);
    obj->unk_20 = BinkVideo_GetBundleSize(0x200, width, 4, 0x30);
}
