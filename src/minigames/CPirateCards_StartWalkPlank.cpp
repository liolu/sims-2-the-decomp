/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        Fx32 r;
        r.v = v + b.v;
        return r;
    }
};

struct XY {
    Fx32 x;
    Fx32 y;
};

struct Spr {
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
    u8 pad58[0xc];
    Fx32 z;
};

struct O {
    u8 pad[0x2e8];
    s32 f2e8;
    u16 f2ec;
    u8 f2ee;
    u8 pad2ef[0x304 - 0x2ef];
    u8 f304;
    u8 pad305[0x338 - 0x305];
    Spr *sub[5];
    u8 pad34c[0x3ac - 0x34c];
    Spr *f3ac;
};

extern "C" {
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
extern s32 gScreen;
extern u8 data_0212f960[];
extern u8 data_021177c4[];
extern XY data_02139254[];

/* Prepares the walk on the plank: cardId = card, cardCount = number of cards to show (max 5), isGhost = 1 for a
 * ghost card. */
void CPirateCards_StartWalkPlank(O *self, s32 cardId, u32 cardCount, u8 isGhost) {
    void *sprite;
    u8 i;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    self->f304 = isGhost;
    if (self->f3ac != NULL) {
        ((V *) self->f3ac)->f1();
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->f3ac = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->f3ac, 1);
    CActorSprite_SetResource(self->f3ac, data_0212f960);
    CActorSprite_SetPriority(self->f3ac, 1);
    *(u32 *) ((u8 *) self->f3ac + 4) &= ~1;
    for (i = 0; i < 5; i++) {
        if (self->sub[i] != 0) {
            if (self->sub[i] != 0) {
                ((V *) self->sub[i])->f1();
            }
            self->sub[i] = 0;
        }
        if (i < cardCount) {
            sprite = Mem_New(0x74, 0, 4);
            if (sprite != NULL) {
                sprite = CActorSprite_CtorAlloc(sprite, 0);
            }
            self->sub[i] = (Spr *) sprite;
            if (self->f304 == 0) {
                CActorSprite_SetPaletteSlot(self->sub[i], 1);
            } else {
                CActorSprite_SetPaletteSlot(self->sub[i], 2);
            }
            CActorSprite_SetResource(self->sub[i], data_021177c4 + cardId * 8);
            self->sub[i]->x = data_02139254[i].x;
            self->sub[i]->y = data_02139254[i].y + Fx32(0xb9000);
            self->sub[i]->z = Fx32(-0x4000);
        } else {
            self->sub[i] = 0;
        }
    }
    self->f2e8 = -1;
    self->f2ec = cardId;
    self->f2ee = 0;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}
}
