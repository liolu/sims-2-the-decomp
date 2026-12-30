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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct XY {
    Fx32 x;
    Fx32 y;
};

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[8];
    u32 lo : 10;
    u32 mode : 2;
    u32 hi : 20;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
    u8 pad58[8];
    Fx32 vx;
    Fx32 vy;
};

struct O {
    u8 pad[0x2ec];
    s16 f2ec;
    u8 f2ee;
    u8 pad2ef[0x338 - 0x2ef];
    Spr *sub[5];
    Spr *spr;
    u8 pad350[0x384 - 0x350];
    Spr *f384;
};

extern "C" {
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
extern u8 data_0212f930[];
extern u8 data_02117744[];
extern XY data_02139254[];

/* Turns the cards to the right at the top of their path then, at x = 0x7B, replaces them with a cloud and creates
 * the sprite of pirate +0x2EC. */
void CPirateCards_UpdatePlankCards(O *self) {
    void *p;
    Spr *s;
    u8 i;

    if (self->sub[0] == NULL) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (self->sub[i] != NULL && self->sub[i]->y < data_02139254[0].y) {
            self->sub[i]->vx = -self->sub[i]->vy;
            self->sub[i]->vy = Fx32(0);
            self->sub[i]->y  = data_02139254[0].y;
        }
    }
    if (self->sub[0]->x < Fx32(0x7b000)) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (self->sub[i] != NULL) {
            if (self->sub[i] != NULL) {
                ((V *) self->sub[i])->f1();
            }
            self->sub[i] = 0;
        }
    }
    if (self->f384 != NULL) {
        if (self->f384 != NULL) {
            ((V *) self->f384)->f1();
        }
    }
    p = Mem_New(0x74, 0, 4);
    if (p != NULL) {
        p = CActorSprite_CtorAlloc(p, 0);
    }
    self->f384 = (Spr *) p;
    CActorSprite_SetPaletteSlot(self->f384, 4);
    CActorSprite_SetResource(self->f384, data_0212f930);
    self->f384->flags |= 0x10;
    self->f384->x = Fx32(0x7b000);
    self->f384->y = Fx32(0x41000);
    self->f2ee    = 1;
    p             = Mem_New(0x74, 0, 4);
    if (p != NULL) {
        p = CActorSprite_CtorAlloc(p, 0);
    }
    self->spr = (Spr *) p;
    CActorSprite_SetPaletteSlot(self->spr, 2);
    if (self->f2ec < 8) {
        CActorSprite_SetResource(self->spr, data_02117744 + self->f2ec * 8);
    } else {
        CActorSprite_SetResource(self->spr, data_02117744 + (self->f2ec - 9) * 8);
        self->spr->mode = 1;
    }
    CActorSprite_SetPriority(self->spr, 0);
    self->spr->x = Fx32(0x8f000);
    self->spr->y = Fx32(0x71000);
    s            = (Spr *) Mem_New(0x74, 0, 4);
    if (s != NULL) {
        s = CActorSprite_CtorAlloc(s, 0);
    }
    CActorSprite_SetPaletteSlot(s, 2);
    if (self->f2ec < 8) {
        CActorSprite_SetResource(s, data_02117744 + self->f2ec * 8);
    } else {
        CActorSprite_SetResource(s, data_02117744 + (self->f2ec - 1) * 8);
    }
    if (s != NULL) {
        ((V *) s)->f1();
    }
}
}
