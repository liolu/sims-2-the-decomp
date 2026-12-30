/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Pal {
    u8 pad[8];
};

struct U8Pair {
    u8 x;
    u8 y;
};

struct Spr {
    u8 *vt;
    u32 flags; /* 0x04 */
    u8 pad08[8];
    u32 f10;
    u32 f14;
    u8 pad18[0x50 - 0x18];
    Vec2 pos; /* 0x50 */
};

struct Obj;

struct Canvas {
    u8 *vt;
    u32 flags; /* 0x04 */
    u8 pad08[8];
    u32 f10;
    u32 f14;
    u8 pad18[0x50 - 0x18];
    Vec2 pos; /* 0x50 */
    u8 pad58[0x90 - 0x58];
    s32 f90;
    s32 f94;
    s32 f98;
    u8 grid[32][32]; /* 0x9c */
    u8 pad49c[4];
    s32 f4a0;
    u8 pad4a4[4];
    s32 f4a8;
    Obj *owner; /* 0x4ac */
};

struct Ent {
    s32 id;
    u8 pad[8];
};

struct Obj {
    u8 pad0[0x24];
    Ent ents[8];     /* 0x24 */
    Spr *sprs[8];    /* 0x84 */
    Canvas *canv[8]; /* 0xa4 */
    u8 padc4[0xe0 - 0xc4];
    s32 cur; /* 0xe0 */
};

extern "C" {
extern Pal *data_ov013_0214adc4[];
extern u16 *data_ov013_0214add0[];
extern Pal data_ov013_0214ae1c[];
extern U8Pair data_ov013_0214ae34[][8];
extern u8 CActorScratch_vtable[];

void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetResource(void *, Pal *);
void Oam_LoadPaletteSlot(u16, u16 *);
void IActorStylus_Ctor(void *, u16);
void IActorStylus_SetRegionBox(void *, Fx32, Fx32, Fx32, Fx32);

/* Creates the 8 boxes of the ticket: the hidden image according to the drawn symbol, then the 32 x 32 pixel
 * scratch layer on top. */
void CScratchPlayMenu_CreateBoxes(Obj *self) {
    u16 i;
    s32 j;
    s32 k;
    Spr *symbolSprite;
    Canvas *scratchLayer;

    for (i = 0; i < 8; i++) {
        symbolSprite = (Spr *) Mem_New(0x74, 0, 4);
        if (symbolSprite != NULL) {
            symbolSprite = CActorSprite_CtorAlloc(symbolSprite, 0);
        }
        self->sprs[i] = symbolSprite;
        CActorSprite_SetResource(self->sprs[i], &data_ov013_0214adc4[self->cur][self->ents[i].id]);
        self->sprs[i]->pos.x = Fx32(data_ov013_0214ae34[self->cur][i].x << 12);
        self->sprs[i]->pos.y = Fx32(data_ov013_0214ae34[self->cur][i].y << 12);
        self->sprs[i]->flags |= 0x200009;
        self->sprs[i]->f14 = (self->sprs[i]->f14 & ~0xc00) | 0x800;
        self->sprs[i]->f14 = (self->sprs[i]->f14 & ~0xf000) | ((i & 0xf) << 12);
        Oam_LoadPaletteSlot(i, &data_ov013_0214add0[self->cur][self->ents[i].id]);
        scratchLayer = (Canvas *) Mem_New(0x4b0, 0, 4);
        if (scratchLayer != NULL) {
            IActorStylus_Ctor(scratchLayer, i);
            scratchLayer->vt    = CActorScratch_vtable;
            scratchLayer->f90   = 0;
            scratchLayer->f94   = 0;
            scratchLayer->owner = self;
            scratchLayer->f14   = (scratchLayer->f14 & ~0xf000) | 0x8000;
            scratchLayer->f14   = (scratchLayer->f14 & ~0xc00) | 0x400;
            scratchLayer->f10 &= ~0xc00;
            scratchLayer->f10 &= ~0x2000;
            CActorSprite_SetResource(scratchLayer, &data_ov013_0214ae1c[self->cur]);
            scratchLayer->flags |= 1;
            scratchLayer->f98 = 0x400;
            for (j = 0; j < 32; j++) {
                for (k = 0; k < 32; k++) {
                    scratchLayer->grid[j][k] = 1;
                }
            }
            scratchLayer->f4a0 = 0;
            scratchLayer->f4a8 = -1;
        }
        self->canv[i]     = scratchLayer;
        scratchLayer->pos = self->sprs[i]->pos;
        IActorStylus_SetRegionBox(scratchLayer, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
    }
}
}
