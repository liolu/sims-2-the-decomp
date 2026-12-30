/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f0, f1, f2, f3, f4, f5, f6, f7;
} E8;
typedef struct {
    E8 e[12];
} G60;
typedef struct {
    u16 f0;
    u8 pad2[4];
    u8 f6;
    u8 pad7[3];
    u16 fa;
    u8 padc[0xC];
} E18;
typedef struct {
    E18 e[12];
} G120;
typedef struct {
    u16 *src;
    u16 *dst;
} Pair;
typedef struct {
    Pair p[2];
} T10;

extern T10 gPalette[];
extern G60 data_02139830[];
extern u32 gScreen;
extern G120 data_021399f0[];
void Mem_DmaCopy(s32, u16 *, u16 *, s32, s32);

/* During VBlank, sends to VRAM the colors changed by rotations and fades. */
void Palette_UploadEffects(void) {
    u32 i;
    u32 j;
    E8 *cycle;
    E18 *fade;
    Pair *buffers;
    s32 n;
    u8 position;
    u8 firstColor;

    for (i = 0; i < 12; i++) {
        cycle = &data_02139830[gScreen].e[i];
        if ((cycle->f0 & 1) && (cycle->f0 & 2)) {
            cycle->f0 &= ~2;
            firstColor = cycle->f3;
            position   = cycle->f4;
            if (cycle->f0 & 4) {
                buffers = &gPalette[gScreen].p[1];
            } else {
                buffers = &gPalette[gScreen].p[0];
            }
            if (position == firstColor) {
                Mem_DmaCopy(3, buffers->src + firstColor, buffers->dst + firstColor, cycle->f6 << 1, 0x10);
            } else {
                n = cycle->f5 - position + 1;
                Mem_DmaCopy(3, buffers->src + firstColor, buffers->dst + position, n << 1, 0x10);
                n = cycle->f4 - cycle->f3;
                Mem_DmaCopy(3, buffers->src + (cycle->f5 - n + 1), buffers->dst + cycle->f3, n << 1, 0x10);
            }
        }
    }
    for (j = 0; j < 12; j++) {
        fade = &data_021399f0[gScreen].e[j];
        if ((fade->f0 & 1) && (fade->f0 & 2)) {
            fade->f0 &= ~2;
            if (fade->f0 & 4) {
                buffers = &gPalette[gScreen].p[1];
            } else {
                buffers = &gPalette[gScreen].p[0];
            }
            Mem_DmaCopy(3, buffers->src + fade->f6, buffers->dst + fade->f6, fade->fa << 1, 0x10);
        }
    }
}
