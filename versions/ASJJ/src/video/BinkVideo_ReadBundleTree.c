/* compiler: 1.2/sp3 -nointerworking */
#include "m2c.h"

typedef struct BitStreamView {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStreamView;

typedef struct PermDec {
    u8 pad0[0x10];
    u8 perm[16];
    u32 size;
    u32 base;
} PermDec;

void BinkVideo_ReadTree(BitStreamView *bs, u32 *base, u32 *size, u8 *perm);

/* Reads from the stream the Huffman tree of a video decoder read buffer (bundle). */
void BinkVideo_ReadBundleTree(PermDec *bundle, BitStreamView *bs) {
    BinkVideo_ReadTree(bs, &bundle->base, &bundle->size, bundle->perm);
}
