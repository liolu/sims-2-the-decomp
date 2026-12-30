/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gScreen;
extern u8 data_0213c238[];
extern u8 gOam[];
void Oam_WriteAffineMatrices(void *, void *, s32, s32);

/* Copies the affine matrices of rotated or zoomed sprites into the OAM table of the current screen. */
void Oam_UpdateAffineMatrices(void) {
    u8 *counts = data_0213c238;
    u8 count   = counts[gScreen * 0x132C];
    if (count == 0) {
        return;
    }
    Oam_WriteAffineMatrices(gOam + gScreen * 0x132C + 0x1248, (u16 *) *(u8 **) (gOam + gScreen * 0x132C) + 3, count, 8);
    Oam_WriteAffineMatrices(gOam + gScreen * 0x132C + 0x1248, (u16 *) (*(u8 **) (gOam + gScreen * 0x132C) + 0x400) + 3,
                            counts[gScreen * 0x132C], 8);
}
