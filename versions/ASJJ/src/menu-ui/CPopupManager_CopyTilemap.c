/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gScreen;

typedef struct {
    u8 pad0[0x548];
    s32 y;
    u8 pad54c[0x558 - 0x54c];
    u16 tiles[32][32];
    u8 pad[0xd98 - 0x558 - 0x800];
    s32 screen;
    u32 tile;
    s32 pal;
} O;

/* Copies the 32x32 tile map of the message (+0x558) to video memory; rows below the screen, given height +0x548,
 * are filled with blank tiles. */
void CPopupManager_CopyTilemap(O *self) {
    int rowCount;
    int i, j, k;
    rowCount = ((0xc0 - self->y) >> 3) + 1;
    if (rowCount > 32) {
        rowCount = 32;
    }
    for (i = 0; i < rowCount; i++) {
        for (j = 0; j < 32; j++) {
            ((u16 *) (gScreen * 0x200000 + 0x6000000 + self->screen * 0x800))[j + i * 32] = self->tiles[i][j];
        }
    }
    for (; rowCount < 32; rowCount++) {
        for (k = 0; k < 32; k++) {
            ((u16 *) (gScreen * 0x200000 + 0x6000000 + self->screen * 0x800))[k + rowCount * 32] =
                self->tile | (self->pal << 12);
        }
    }
}
