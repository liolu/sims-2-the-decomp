/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 FX_Div(s32, s32);
void NNSi_G3dModifyPolygonAttrMask(void *, s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
};

static inline s32 Round(Fx32 x) {
    return (x.v + 0x800) >> 12;
}

static inline s32 ScaleToInt(const Fx32 &v, Fx32 k) {
    return Round(Fx32((s32) (((s64) v.v * k.v + 0x800) >> 12)));
}

struct Comp {
    virtual void f0();
    virtual void f1();
    u8 pad[0x1c - 4];
    u8 x1c;
};

struct Obj {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x1c - 8];
    Obj *child[2];
    u8 pad24[0x130 - 0x24];
    Comp *comp;
    u8 pad134[0x1a8 - 0x134];
    u8 *model;
    u8 pad1ac[0x210 - 0x1ac];
    u8 alpha;
};

struct Scene {
    u8 pad[4];
    s32 mode;
};

struct Game {
    u8 pad[0xdac];
    Scene *scene;
};

struct Self {
    u8 pad0[0x13];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Obj *target;
    Fx32 from;
    Fx32 to;
    u8 pad34[4];
    u8 reverse;
    u8 x39;
    u8 x3a;
    u8 x3b;
    s32 count;
    s32 dur;
    u8 saved;
};

extern "C" {
extern Game *gGame;
void GPMenu_CCore_RemoveTarget(Scene *, Obj *);
}

static inline void Notify(Obj *o) {
    Scene *p = gGame->scene;
    s32 kind;
    if (p != 0) {
        kind = p->mode;
    } else {
        kind = 0x32;
    }
    if (kind == 0xc) {
        GPMenu_CCore_RemoveTarget(p, o);
    }
}

/* Interpolates the actor opacity (+0x210, 0 to 31) and, if requested, that of its held objects; disables or
 * removes the interaction during the fade. */
extern "C" void CFadeController_Update(Self *self) {
    Obj *fadeActor = self->target;
    s32 i;
    u8 alphaValue;
    if (fadeActor->comp != 0) {
        if (self->x39 != 0 && fadeActor->comp->x1c != 0) {
            fadeActor->comp->x1c = 0;
            Notify(fadeActor);
        }
        if (self->x3a != 0) {
            if (fadeActor->comp != 0) {
                fadeActor->comp->f1();
            }
            fadeActor->comp = 0;
            Notify(fadeActor);
        }
    }
    fadeActor->flags |= 1;
    self->count++;
    Fx32 t;
    t = Fx32(self->count << 12) / Fx32(self->dur << 12);
    if (self->reverse != 0) {
        t = Fx32(0x1000) - t;
    }
    Fx32 alpha;
    alpha            = t * self->to + (Fx32(0x1000) - t) * self->from;
    alphaValue       = ScaleToInt(alpha, Fx32(0x1f000));
    fadeActor->alpha = alphaValue;
    if (self->x3b != 0) {
        for (i = 0; i < 2; i++) {
            if (fadeActor->child[i] != 0) {
                u8 *m = self->target->child[i]->model;
                NNSi_G3dModifyPolygonAttrMask(m + *(s32 *) (m + *(u16 *) (m + 0xe) + 0xc), 0, 0x1f0000);
                fadeActor->child[i]->alpha = alphaValue;
            }
        }
    }
    if (self->count < self->dur) {
        return;
    }
    if (self->x39 != 0 && fadeActor->comp != 0 && fadeActor->comp->x1c == 0) {
        fadeActor->comp->x1c = self->saved;
    }
    self->done = 1;
}
