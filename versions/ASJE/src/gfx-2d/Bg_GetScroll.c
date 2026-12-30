/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Channel0203c42c {
    u8 unk0[0x20];
    s32 x;
    s32 y;
    u8 unk28[0x74 - 0x28];
} Channel0203c42c;

extern u8 gBgLayers;
extern s32 gScreen;

/* Reads the scroll of layer layer in 16.16 and writes it to *x (x) and *y (y). */
void Bg_GetScroll(s32 layer, s32 *x, s32 *y) {
    *x = ((Channel0203c42c *) ((u8 *) &gBgLayers + gScreen * 0x1D8 + 8))[layer].x;
    *y = ((Channel0203c42c *) ((u8 *) &gBgLayers + gScreen * 0x1D8 + 8))[layer].y;
}
