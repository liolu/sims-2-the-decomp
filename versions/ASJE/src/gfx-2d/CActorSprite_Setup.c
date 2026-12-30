/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void CActorSprite_SetPaletteSlot(u8 *, s32);
extern void Palette_LoadObjFile(s32, s32, s32);
extern void Palette_QueueObjFile(s32, s32, s32);
extern u8 gScreen;
extern u8 data_027e0004;

typedef struct {
    volatile s32 a;
    volatile s32 b;
    volatile u8 c;
} ST;

/* Initializes an already constructed sprite: palette slot, resource, x and y position, display priority. */
void CActorSprite_Setup(u8 **self, s32 paletteSlot, u8 *resource, ST placement) {
    u8 *o;
    u8 *p;
    s32 bits;
    s32 idx;
    s32 paletteFile;
    s32 va;
    s32 vb;
    u32 vc;

    CActorSprite_SetPaletteSlot(*self, paletteSlot);
    o       = *self;
    o[0x19] = resource[6];
    if (*(u8 **) (o + 0x20) != resource) {
        *(u8 **) (o + 0x20) = resource;
        *(s32 *) (o + 4)    = *(s32 *) (o + 4) | 0x80;
    }
    if (o[0x1B] != 0 || (*(s32 *) (o + 4) & 0x80) != 0) {
        o[0x1B] = 0;
        o[0x18] = o[0x19];
        p       = o + 0x18;
        if (p[2] != p[3] || (*(s32 *) (o + 4) & 0x80) != 0) {
            *(s32 *) (o + 4) = *(s32 *) (o + 4) | 0x80;
        }
    }
    *(s32 *) (o + 4) = *(s32 *) (o + 4) & ~0x400000;
    paletteFile      = *(u16 *) (resource + 4);
    if (paletteFile != 0xFFFF) {
        idx  = *(s32 *) &gScreen;
        bits = *(s32 *) &data_027e0004 & (0x20 << idx);
        if (bits != 0) {
            if (((*(u32 *) (o + 0x10) << 18) >> 31) == 1) {
                Palette_LoadObjFile(paletteFile, 0, 0x100);
            } else {
                Palette_LoadObjFile(paletteFile, ((*(u32 *) (o + 0x14) << 16) >> 28) << 4, 0x10);
            }
        } else {
            if (((*(u32 *) (o + 0x10) << 18) >> 31) == 1) {
                Palette_QueueObjFile(paletteFile, 0, 0x100);
            } else {
                Palette_QueueObjFile(paletteFile, ((*(u32 *) (o + 0x14) << 16) >> 28) << 4, 0x10);
            }
        }
    }
    va                  = placement.a;
    o                   = *(u8 *volatile *) self;
    vc                  = placement.c;
    *(s32 *) (o + 0x50) = va;
    vb                  = placement.b;
    o                   = *self;
    *(s32 *) (o + 0x54) = vb;
    o                   = *self;
    *(u32 *) (o + 0x14) = (*(u32 *) (o + 0x14) & ~0xc00) | ((vc & 3) << 10);
}
