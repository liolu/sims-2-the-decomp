/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef volatile u32 vu32;
typedef volatile u16 vu16;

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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() :
        x(0),
        y(0) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Fx32 LengthSq() const {
        return x * x + y * y;
    }
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 held : 1;
    u8 b3 : 1;
    u8 trig : 1;
    u8 b5 : 3;
    u8 pad1[0x29];
    u16 x;
    u16 y;
};

struct Spr {
    void *vtbl;
    u8 pad4[4];
    s32 a[0xc0];
    s32 b[0xc0];
    u8 f608;
};

struct Fling {
    Vec2 pos;
    Vec2 vel;
    Fx32 slope;
    Fx32 f30;
    Fx32 f34;
    Spr *spr;
    u8 f3c;
};

struct Obj {
    u8 pad0[0xc9f4];
    u8 state;
    u8 padc9f5[0xca12 - 0xc9f5];
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    u8 padca1a[2];
    Fling fl;
};

extern "C" {
extern Touch *gStylus;
extern u8 IHBlankEffect_vtable[];
extern u8 CVBlankMembraneMask_vtable[];
extern s32 *gHBlankEffect;
void CAlienAutopsy_HBlankSetWindows(void);
void Mem_Set(void *, s32, s32);
void Sound_Play(s32);
Fx32 Vec2_Length(const Vec2 *);
void Fx_FromDouble(Fx32 *, double);
s32 Fx_IsGreater(const Fx32 *, Fx32);
void Fx_FromInt(Fx32 *, s32);
Fx32 Fx_Divide(const Fx32 *, Fx32);
void Vec2_Scale(Vec2 *, const Fx32 *);
void Vec2_SetZero(Vec2 *);
void *Mem_New(s32, s32, s32);
void IVBlankProcess_Ctor(void *, s32, s32);
void HBlank_SetHandler(void (*)(void));
}

static inline Fx32 Recip(const Fx32 &a) {
    Fx32 one;
    Fx_FromInt(&one, 1);
    return Fx_Divide(&one, a);
}

static inline void Normalize(Vec2 *v) {
    Fx32 len = Vec2_Length(v);
    Fx32 eps;
    Fx_FromDouble(&eps, 0.0002f);
    if (Fx_IsGreater(&len, eps)) {
        Fx32 inv = Recip(len);
        Vec2_Scale(v, &inv);
    } else {
        Vec2_SetZero(v);
    }
}

static inline void Norm2(Vec2 *v) {
    Normalize(v);
}

static inline void Norm3(Vec2 *v) {
    Norm2(v);
}

static inline void InitSpr(Spr *p) {
    s32 i;
    IVBlankProcess_Ctor(p, 0, 0);
    p->vtbl = IHBlankEffect_vtable;
    p->vtbl = CVBlankMembraneMask_vtable;
    p->f608 = 0;
    for (i = 0; i < 0xc0; i++) {
        p->b[i] = 0xff00ff;
        p->a[i] = p->b[i];
    }
    *(vu32 *) 0x4001000 |= 0x6000;
    *(vu16 *) 0x4001048 = 0x3b3d;
    *(vu16 *) 0x400104a = 0x39;
    *(vu16 *) 0x4001040 = 0x100;
    *(vu16 *) 0x4001044 = 0xc0;
    *(vu16 *) 0x4001042 = 0x100;
    *(vu16 *) 0x4001046 = 0xc0;
    gHBlankEffect       = p->a;
    HBlank_SetHandler(CAlienAutopsy_HBlankSetWindows);
}

/* Waits for the player to drag the stylus on the membrane at least about 16 pixels, computes the tear direction,
 * plays sound 0x2F and goes to state 6. */
extern "C" void CAlienAutopsy_UpdateTearInput(Obj *self) {
    Touch *stylus = gStylus;
    Spr *mask;

    if (stylus->trig) {
        self->sx = stylus->x;
        self->sy = stylus->y;
        return;
    }
    if (!stylus->held) {
        return;
    }
    self->cx = stylus->x;
    self->cy = stylus->y;
    Vec2 drag;
    s32 deltaX = (self->cx - self->sx) << 12;
    drag.x     = Fx32(deltaX);
    drag.y     = Fx32((self->cy - self->sy) << 12);
    if (drag.LengthSq() < Fx32(0x100000)) {
        return;
    }
    Vec2 dragEnd;
    dragEnd.x = Fx32(self->cx << 12);
    dragEnd.y = Fx32(self->cy << 12);
    Mem_Set(&self->fl, 0, sizeof(Fling));
    Sound_Play(0x2f);
    self->fl.pos   = dragEnd;
    self->fl.slope = Fx32(deltaX) / drag.y;
    self->fl.vel.x = Fx32(0x1999);
    self->fl.vel.y = -self->fl.slope;
    Norm3(&self->fl.vel);
    self->fl.f30 = Fx32(0);
    self->fl.f34 = Fx32(0x2000);
    mask         = (Spr *) Mem_New(0x60c, 3, 4);
    if (mask != 0) {
        InitSpr(mask);
    }
    self->fl.spr = mask;
    self->fl.f3c = 0;
    self->state  = 6;
}
