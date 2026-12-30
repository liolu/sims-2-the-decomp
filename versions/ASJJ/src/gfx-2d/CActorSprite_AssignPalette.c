/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Slot {
    u16 a;
    u16 b;
    u8 ref;
    u8 flags;
    u8 pad[2];
    void *ptr;
} Slot;

typedef struct Pal {
    s32 base;
    Slot slots[16];
} Pal;

typedef struct Obj {
    u8 pad0[4];
    u32 f4;
    u8 pad8[2];
    u16 fa;
    u16 fc;
    u8 pade[6];
    u32 c0 : 12;
    u32 pal : 4;
    u32 c16 : 16;
} Obj;

extern s32 gScreen;
extern Pal gOamPaletteSlots[];

s32 Oam_FindPaletteSlot(u16 *p);
void Palette_LoadObjFile(u16 c, s32 off, s32 n);

static inline void Release(Obj *o) {
    u32 i;

    if (o->f4 & 0x8000000) {
        o->f4 &= ~0x8000000;
        i = o->pal;
        if (gOamPaletteSlots[gScreen].slots[i].ref != 0) {
            gOamPaletteSlots[gScreen].slots[i].ref--;
            if (gOamPaletteSlots[gScreen].slots[i].ref == 0 && !(gOamPaletteSlots[gScreen].slots[i].flags & 2)) {
                gOamPaletteSlots[gScreen].slots[i].a = 0xff;
            }
        }
    }
}

/* Gives sprite self a palette slot for the ID table paletteIds, sharing an already loaded palette. */
void CActorSprite_AssignPalette(Obj *self, u16 *paletteIds) {
    s32 slot;

    if (self->f4 & 0x8000000) {
        Release(self);
    }
    slot                                    = Oam_FindPaletteSlot(paletteIds);
    self->pal                               = slot;
    gOamPaletteSlots[gScreen].slots[slot].a = self->fa;
    gOamPaletteSlots[gScreen].slots[slot].b = self->fc;
    gOamPaletteSlots[gScreen].slots[slot].ref++;
    gOamPaletteSlots[gScreen].slots[slot].ptr = paletteIds;
    Palette_LoadObjFile(paletteIds[gOamPaletteSlots[gScreen].base], slot << 4, 0x10);
    self->f4 |= 0x8000000;
}
