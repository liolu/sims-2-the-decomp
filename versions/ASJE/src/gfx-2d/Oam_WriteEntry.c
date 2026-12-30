/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gScreen;
extern u8 gOam;
extern u8 data_0213c0f9;

/* Writes attributes attributes into OAM entry entryIndex of the current screen; returns -1 beyond 128 entries. */
s32 Oam_WriteEntry(s32 entryIndex, s32 *attributes) {
    s32 idx;
    u8 *base;

    idx = gScreen * 0x132C;
    if (*(&data_0213c0f9 + idx) > 0x7F) {
        return -1;
    }
    base                                 = *(u8 **) (&gOam + idx);
    *(s32 *) (base + entryIndex * 8)     = attributes[0];
    *(s32 *) (base + entryIndex * 8 + 4) = attributes[1];
    base                                 = *(u8 **) (&gOam + gScreen * 0x132C) + 0x400;
    *(s32 *) (base + entryIndex * 8)     = attributes[0];
    *(s32 *) (base + entryIndex * 8 + 4) = attributes[1];
    *(&data_0213c0f9 + gScreen * 0x132C) += 1;
    return 0;
}
