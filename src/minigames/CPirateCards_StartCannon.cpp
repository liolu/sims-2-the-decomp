/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

extern "C" s32 FX_Div(s32, s32);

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
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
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
    u8 pad58[8];
    Fx32 vx;
    Fx32 vy;
    u8 pad68[4];
    Fx32 vz;
};

struct O {
    u8 pad[0x2e8];
    s32 f2e8;
    u16 f2ec;
    u8 f2ee;
    u8 pad2ef[0x2f1 - 0x2ef];
    u8 f2f1;
    u8 pad2f2[0x34c - 0x2f2];
    Spr *spr;
};

extern "C" {
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
extern s32 gScreen;
extern u8 data_0212f948[];
extern XY data_02139254[];

/* Creates the cannonball on the other screen and computes its velocity towards the targeted player's score, a 12
 * frame flight. */
void CPirateCards_StartCannon(O *self) {
    void *sprite;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (self->spr != NULL) {
        if (self->spr != NULL) {
            ((V *) self->spr)->f1();
        }
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->spr = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->spr, 4);
    CActorSprite_SetResource(self->spr, data_0212f948);
    CActorSprite_SetPriority(self->spr, 0);
    self->spr->x.v = data_02139254[0].x.v;
    self->spr->y   = data_02139254[0].y + Fx32(0xb9000);
    Fx32 a(0x5000);
    Fx32 b(0x70000);
    if (self->f2f1 == 0) {
        a = Fx32(0x5000);
        b = Fx32(0xf0000);
    }
    self->spr->vy = -(self->spr->y - a) / Fx32(0xc000);
    self->spr->vz = Fx32(0);
    self->spr->vx = -(self->spr->x - b) / Fx32(0xc000);
    self->f2e8    = -1;
    self->f2ee    = 0;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}
}
