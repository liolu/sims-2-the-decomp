/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W;

void RomBin_TreeFind(void **, void *, void *);
u32 RomBin_TreeEraseAt(void *, W);
void Mem_Free(s32);
void Mem_Delete(void *);

/* Removes a reference to file fileId of cache arg0 and frees it when none is left. */
void RomBin_ReleaseCacheEntry(void *arg0, s32 fileId, ...) {
    u8 *sp0;
    W sp4;
    u8 *node;
    u8 *b;
    u8 *c;
    s32 t;

    RomBin_TreeFind((void **) &sp0, arg0, &fileId);
    node = sp0;
    if (((u32) (*(s32 *) (*(u8 **) (node + 0x10) + 8) << 9) >> 0x19) == 0) {
        return;
    }
    b                = node + 0xc;
    c                = *(u8 **) (b + 4);
    t                = *(s32 *) (c + 8);
    *(s32 *) (c + 8) = (t & ~0x7F0000) | (((((u32) (t << 9) >> 0x19) - 1) & 0x7F) << 0x10);
    if (((u32) (*(s32 *) (*(u8 **) (b + 4) + 8) << 9) >> 0x19) != 0) {
        return;
    }
    Mem_Free(**(s32 **) (node + 0x10));
    Mem_Delete(*(u8 **) (node + 0x10));
    sp4.v = (s32) node;
    RomBin_TreeEraseAt(arg0, sp4);
}
