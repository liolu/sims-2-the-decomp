/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct {
    u16 off;
    u16 len;
    void *src;
} Ent;
typedef struct {
    u16 *p0;
    u16 *p1;
} Pair;
typedef struct {
    u32 a;
    u32 b;
    Pair buf;
} Buf;

extern s32 gScreen;
extern u32 data_021396c0[];
extern Ent data_021397b0[][16];
extern Buf gPalette[];

void MIi_CpuCopy16(void *src, void *dst, u32 len);
void Mem_DmaCopy(s32 a, void *b, void *c, u32 d, s32 e);

/* During VBlank, copies to VRAM the sprite palettes queued for the current screen. */
void Palette_FlushObjQueue(void) {
    u32 i;
    s32 screen;
    Pair *buffers;
    u16 firstColor;
    u16 *shadow;
    u32 byteCount;

    screen = gScreen;
    for (i = 0; i < data_021396c0[screen]; i++) {
        buffers    = &gPalette[screen].buf;
        firstColor = data_021397b0[screen][i].off;
        byteCount  = data_021397b0[screen][i].len * 2;
        shadow     = buffers->p0 + firstColor;
        MIi_CpuCopy16(data_021397b0[screen][i].src, shadow, byteCount);
        Mem_DmaCopy(3, shadow, buffers->p1 + firstColor, byteCount, 0x10);
        screen = gScreen;
    }
    data_021396c0[screen] = 0;
}
