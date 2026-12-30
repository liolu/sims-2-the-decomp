/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void RomBin_TreeFind(void **a, void *b, u16 *c);
void *Mem_New(s32 a, s32 b, s32 c);
void *RomBin_TreeGetOrInsert(void *a, u16 *b);

/* Adds fileId fileId to cache arg0: locked locked, unpacked decompressed, data data. */
void RomBin_AddCacheEntry(void *arg0, u16 fileId, s32 locked, s32 unpacked, s32 data) {
    void *tmp;
    u8 *entry;
    u8 *p8;
    s32 b2;
    s32 b3;
    s32 v;

    RomBin_TreeFind(&tmp, arg0, &fileId);
    if (tmp != (u8 *) arg0 + 4) {
        return;
    }
    entry                = Mem_New(0xc, 0, 4);
    b2                   = locked & 1;
    b3                   = unpacked & 1;
    *(u16 *) (entry + 8) = fileId;
    *(s32 *) (entry + 8) = (*(s32 *) (entry + 8) & ~0x800000) | (b2 << 0x17);
    *(s32 *) (entry + 8) = (*(s32 *) (entry + 8) & ~0x1000000) | (b3 << 0x18);
    *(s32 *) entry       = data;
    p8                   = entry + 8;
    *(s32 *) (entry + 4) = 0;
    if (locked != 0) {
        v           = *(s32 *) p8;
        v           = (v & ~0x7f0000) | 0x10000;
        *(s32 *) p8 = v;
    } else {
        v           = *(s32 *) p8;
        v           = (v & ~0x7f0000) | 0xa0000;
        *(s32 *) p8 = v;
    }
    *(void **) ((u8 *) RomBin_TreeGetOrInsert(arg0, &fileId) + 4) = entry;
}
