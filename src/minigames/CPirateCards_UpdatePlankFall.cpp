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

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
    u8 pad58[8];
    Fx32 vx;
    Fx32 vy;
    u8 pad68[4];
    Fx32 vz;

    s32 IsSet(u32 m) const {
        return (flags & m) ? 1 : 0;
    }
};

struct O {
    u8 pad[0x2ec];
    s16 f2ec;
    u8 f2ee;
    u8 pad2ef[0x304 - 0x2ef];
    u8 f304;
    u8 pad305[0x34c - 0x305];
    Spr *spr;
    u8 pad350[0x3a8 - 0x350];
    Spr *f3a8;
};

extern "C" {
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
void CActorSprite_SetFrame(Spr *, u8);
s32 Sound_Play(s32);
extern s32 gScreen;
extern u8 data_0212f940[];
extern u8 data_02117744[];

/* When the pirate reaches y = 0xBE, replaces it with a splash (sound 0x125) and makes it fall on the other screen,
 * then goes to stage 4. */
void CPirateCards_UpdatePlankFall(O *self) {
    void *sprite;
    Spr *s;

    if (self->spr == NULL) {
        return;
    }
    if (self->spr->IsSet(0x400000)) {
        self->spr->flags &= ~0x10;
    }
    if (self->spr->y < Fx32(0xbe000)) {
        return;
    }
    self->spr->vy = Fx32(0);
    self->spr->vz = Fx32(0);
    if (self->spr != NULL) {
        ((V *) self->spr)->f1();
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->spr = (Spr *) sprite;
    CActorSprite_SetPaletteSlot(self->spr, 1);
    CActorSprite_SetResource(self->spr, data_0212f940);
    self->spr->flags |= 0x10;
    CActorSprite_SetPriority(self->spr, 2);
    Sound_Play(0x125);
    self->spr->x = Fx32(0xc8000);
    self->spr->y = Fx32(0xbe000);
    self->f2ee   = 4;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (self->f3a8 != NULL) {
        if (self->f3a8 != NULL) {
            ((V *) self->f3a8)->f1();
        }
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->f3a8 = (Spr *) sprite;
    if (self->f304 != 0) {
        CActorSprite_SetPaletteSlot(self->f3a8, 5);
    }
    if (self->f2ec < 8) {
        CActorSprite_SetResource(self->f3a8, data_02117744 + self->f2ec * 8);
    } else {
        CActorSprite_SetResource(self->f3a8, data_02117744 + (self->f2ec - 9) * 8);
    }
    CActorSprite_SetPriority(self->f3a8, 3);
    self->f3a8->x  = Fx32(0xc8000);
    self->f3a8->y  = -Fx32(0x28000);
    self->f3a8->vy = Fx32(0x6000);
    CActorSprite_SetFrame(self->f3a8, 10);
    s = (Spr *) Mem_New(0x74, 0, 4);
    if (s != NULL) {
        s = CActorSprite_CtorAlloc(s, 0);
    }
    CActorSprite_SetPaletteSlot(s, 5);
    if (self->f2ec < 8) {
        CActorSprite_SetResource(s, data_02117744 + self->f2ec * 8);
    } else {
        CActorSprite_SetResource(s, data_02117744 + (self->f2ec - 1) * 8);
    }
    if (s != NULL) {
        ((V *) s)->f1();
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    self->f2ec = -1;
}
}
