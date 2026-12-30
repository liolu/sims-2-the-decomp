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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Sprite {
    virtual void f0();
    virtual void Release();
    u32 flags;
    u8 pad8[0x10 - 0x8];
    u32 pad10_0 : 8;
    u32 mode : 2;
    u32 blend : 2;
    u32 pad10_12 : 1;
    u32 color : 1;
    u32 pad10_14 : 18;
    u32 pad14_0 : 10;
    u32 prio : 2;
    u32 pal : 4;
    u32 pad14_16 : 16;
    u8 pad18[0x24 - 0x18];
    u16 f24;
    u8 pad26[0x50 - 0x26];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x72 - 0x58];
    u8 f72;
};

struct Item {
    Fx32 x;
    Fx32 y;
    u8 type;
};

struct Anim {
    u32 f0;
    u32 flags;
};

struct Obj {
    Fx32 x;
    Fx32 y;
    Fx32 angle;
    u8 padc[0x12 - 0xc];
    u8 f12;
    u8 pad13[0x1c - 0x13];
    Item *item;
    u8 pad20[0x28 - 0x20];
    Sprite *spr;
    u8 pad2c[0x38 - 0x2c];
    Anim *anim;
};

struct Pal {
    u8 b[8];
};

extern "C" {
void *Mem_New(s32, s32, s32);
Sprite *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetScale(Sprite *, Fx32, Fx32, s16);
void CActorSprite_SetResource(Sprite *, Pal *);
void CActorSprite_SetFrame(Sprite *, s32);
void *CActorSprite_PlayAnimScript(Anim *, s16, s32);
s32 Sound_Play(s32);
extern s16 gSinTable[];
extern u8 *data_027e20d0;
extern Pal data_ov009_0214bbac[];
extern Fx32 data_ov009_0214bd40;
}

static inline Fx32 Scale(const Fx32 &a) {
    return Fx32((s32) (((s64) a.v * data_ov009_0214bd40.v + 0x800) >> 12));
}
static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

/* Shows the nearby buried object item = map entry (x, y, type): places it according to the player's angle, makes
 * the retrieve button blink and plays sound 0x14F. */
extern "C" void MetalDetector_ShowTarget(Obj *display, Item *item) {
    Sprite *spr;

    if (display->item != item) {
        display->item = item;
        if (display->spr != 0) {
            if (display->spr != 0) {
                display->spr->Release();
            }
        }
        spr = (Sprite *) Mem_New(0x74, 0, 4);
        if (spr != 0) {
            spr = CActorSprite_CtorAlloc(spr, 8);
        }
        display->spr        = spr;
        spr->pal            = 5;
        spr->prio           = 3;
        display->spr->blend = 0;
        display->spr->color = 0;
    } else {
        spr = display->spr;
    }
    Fx32 dx = display->x - Scale(item->x);
    Fx32 dy = display->y - Scale(item->y);
    spr->x  = Fx32(0x80000) - dx * Cos(display->angle) + dy * Sin(display->angle);
    spr->y  = Fx32(0x4f000) - dy * Cos(display->angle) - dx * Sin(display->angle);
    CActorSprite_SetScale(spr, Fx32(0x1000), Fx32(0x1000), Idx(display->angle));
    spr->mode = 3;
    CActorSprite_SetResource(spr, &data_ov009_0214bbac[item->type]);
    spr->f24 = 0xffff;
    if (display->f12 != 1) {
        spr->flags |= 1;
    } else {
        spr->flags &= ~1;
    }
    CActorSprite_SetFrame(spr, 0);
    data_027e20d0 = &spr->f72;
    if (display->f12 == 1) {
        display->f12 = 0;
        display->anim->flags &= ~0x10;
    }
    if (display->anim->flags & 0x10) {
        return;
    }
    CActorSprite_PlayAnimScript(display->anim, 0x1aba, 0);
    display->anim->flags |= 0x10;
    Sound_Play(0x14f);
}
