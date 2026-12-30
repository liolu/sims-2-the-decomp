#include "m2c.h"
extern M2C_UNK gScreen;
extern M2C_UNK gOam;

/* Hides OAM entry entryIndex of the current screen in the second copy (+0x400) of its table. */
void Oam_HideEntry(s32 entryIndex) {
    u8 *p;
    u32 v;
    p                           = (u8 *) *(u32 *) ((u8 *) &gOam + *(s32 *) &gScreen * 0x132C) + 0x400;
    v                           = ((u32 *) p)[entryIndex * 2];
    ((u32 *) p)[entryIndex * 2] = (v & ~0x300) | 0x200;
}
