#include "m2c.h"
M2C_UNK BinkVideo_ReadTree(M2C_UNK, s32, s32, void *);

typedef struct Func020e3328Obj {
    u8 unk_00[0x10][0x10];
    u32 unk_100[0x10];
    u32 unk_140[0x10];
    s32 unk_180;
} Func020e3328Obj;

/* Reads the 16 Huffman trees of the color high nibble, then the one of the low nibble, and resets the context. */
void BinkVideo_ReadColorTrees(s32 bundle, M2C_UNK stream, void *context) {
    Func020e3328Obj *obj;
    u32 *basePtr;
    u32 *sizePtr;
    u8 *symbolRow;
    u32 treeIndex;

    obj       = context;
    symbolRow = obj->unk_00[0];
    sizePtr   = obj->unk_100;
    basePtr   = obj->unk_140;
    treeIndex = 0;
    do {
        BinkVideo_ReadTree(stream, (s32) basePtr, (s32) sizePtr, symbolRow);
        treeIndex += 1;
        symbolRow += 0x10;
        sizePtr += 1;
        basePtr += 1;
    } while (treeIndex < 0x10U);
    BinkVideo_ReadTree(stream, bundle + 0x24, bundle + 0x20, (void *) (bundle + 0x10));
    obj->unk_180 = 0;
}
