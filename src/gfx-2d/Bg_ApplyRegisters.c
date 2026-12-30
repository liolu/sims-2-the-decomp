/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;

typedef struct {
    u8 pad0[0x14];
    s32 flags;
    s32 x;
    s32 y;
    u8 pad20[0x4a - 0x20];
    u16 pa;
    u16 pb;
    u16 pc;
    u16 pd;
    u8 pad52[2];
    s32 dx;
    s32 dy;
    u8 pad5c[0x74 - 0x5c];
} Bg;

typedef struct {
    u8 pad0[8];
    Bg bg[4];
} Scr;

extern s32 gScreen;
extern Scr gBgLayers[];

/* During VBlank, writes scroll and affine matrices of the four layers of the current screen to the registers. */
void Bg_ApplyRegisters(void) {
    s32 i;
    Bg *layer;

    for (i = 0; i < 4; i++) {
        layer = &gBgLayers[gScreen].bg[i];
        if (layer->flags & 0x500) {
            ((vu16 *) (0x4000010 + (gScreen << 12)))[i << 1] = layer->x >> 16;
            ((vu16 *) (0x4000012 + (gScreen << 12)))[i << 1] = layer->y >> 16;
            if (layer->flags & 2) {
                if (i == 2) {
                    *(vu16 *) (0x4000020 + (gScreen << 12)) = layer->pa;
                    *(vu16 *) (0x4000022 + (gScreen << 12)) = layer->pb;
                    *(vu16 *) (0x4000024 + (gScreen << 12)) = layer->pc;
                    *(vu16 *) (0x4000026 + (gScreen << 12)) = layer->pd;
                    *(vu32 *) (0x4000028 + (gScreen << 12)) = layer->dx & ~0xf0000000;
                    *(vu32 *) (0x400002c + (gScreen << 12)) = layer->dy & ~0xf0000000;
                } else if (i == 3) {
                    *(vu16 *) (0x4000030 + (gScreen << 12)) = layer->pa;
                    *(vu16 *) (0x4000032 + (gScreen << 12)) = layer->pb;
                    *(vu16 *) (0x4000034 + (gScreen << 12)) = layer->pc;
                    *(vu16 *) (0x4000036 + (gScreen << 12)) = layer->pd;
                    *(vu32 *) (0x4000038 + (gScreen << 12)) = layer->dx & ~0xf0000000;
                    *(vu32 *) (0x400003c + (gScreen << 12)) = layer->dy & ~0xf0000000;
                }
            }
        }
    }
}
