/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 held : 1;
    u8 pad0[0x2a - 1];
    u16 x;
    u16 y;
};

struct Obj {
    u8 pad0[0xe8];
    Fx32 angle;
    Fx32 speed;
    s32 drag;
    Fx32 start;
    Fx32 prev;
    s32 startX;
    s32 delay;
    Fx32 accel;
};

extern "C" {
extern Touch *gStylus;
void Fx_Sub(Fx32 *r, Fx32 *a, Fx32 b);
void Fx_Assign(Fx32 *a, Fx32 b);
void Fx_FromInt(Fx32 *r, s32 x);
void Fx_SetRaw(Fx32 *r, s32 x);
void Fx_Mul(Fx32 *r, Fx32 *a, Fx32 b);
s32 Fx_IsGreater(Fx32 *a, Fx32 b);
void Fx_Negate(Fx32 *r, Fx32 *a);
s32 Fx_IsLess(Fx32 *a, Fx32 b);
}

static inline bool InRect(s32 x, s32 y) {
    if (x >= 0x4d && x <= 0x6f && y >= 0x2d && y <= 0x7e) {
        return true;
    }
    return false;
}

static inline void Fling(Obj *o) {
    Fx32 diff;
    Fx32 zero;
    Fx32 r1, a1, b1;
    Fx32 r2, a2, b2;
    Fx32 n3, r3, a3, b3;
    Fx32 n4, r4, a4, b4;

    Fx_Sub(&diff, &o->angle, o->prev);
    Fx_Assign(&o->speed, diff);
    o->delay = 0x3c;
    Fx_FromInt(&zero, 0);
    Fx_Assign(&o->accel, zero);
    Fx_FromInt(&b1, 2);
    Fx_SetRaw(&a1, 0x800);
    Fx_Mul(&r1, &a1, b1);
    if (Fx_IsGreater(&o->speed, r1)) {
        Fx_FromInt(&b2, 2);
        Fx_SetRaw(&a2, 0x800);
        Fx_Mul(&r2, &a2, b2);
        Fx_Assign(&o->speed, r2);
    }
    Fx_FromInt(&b3, 2);
    Fx_SetRaw(&a3, 0x800);
    Fx_Mul(&r3, &a3, b3);
    Fx_Negate(&n3, &r3);
    if (Fx_IsLess(&o->speed, n3)) {
        Fx_FromInt(&b4, 2);
        Fx_SetRaw(&a4, 0x800);
        Fx_Mul(&r4, &a4, b4);
        Fx_Negate(&n4, &r4);
        Fx_Assign(&o->speed, n4);
    }
}

static inline void Release(Obj *o) {
    if (o->drag == 1) {
        o->drag = 0;
        Fling(o);
    }
}

/* Lets the stylus rotate the default image (area x 0x4D-0x6F, y 0x2D-0x7E); on release, keeps a momentum limited
 * to plus or minus 1.0. */
extern "C" void GPMenu_CCore_UpdateSpinTouch(Obj *self) {
    if (gStylus->held) {
        s32 x         = gStylus->x;
        s32 y         = gStylus->y;
        bool isInside = InRect(x, y);

        if (isInside) {
            if (self->drag == 0) {
                self->start  = self->angle;
                self->startX = x;
            }
            self->drag  = 1;
            self->speed = Fx32(0);
            self->prev  = self->angle;
        }
        if (self->drag == 1) {
            self->angle = self->start + Fx32((x - self->startX) << 12) / Fx32(0x22000) * Fx32(0x800);
        }
        if (!isInside) {
            Release(self);
        }
    } else {
        Release(self);
    }
}
