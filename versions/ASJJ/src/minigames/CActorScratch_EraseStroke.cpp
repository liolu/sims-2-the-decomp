/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 FX_Div(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Obj {
    u8 pad0[0x80];
    Fx32 x;
    Fx32 y;
    u8 pad88[8];
    Fx32 px;
    Fx32 py;
};

extern "C" void CActorScratch_ErasePixels(Obj *, s32, s32);

static inline Fx32 Abs(const Fx32 &a) {
    if (a < Fx32(0)) {
        return -a;
    }
    return a;
}

/* Scratches every point of the stroke between the previous stylus position (+0x90) and the current one (+0x80),
 * one pixel at a time. */
extern "C" void CActorScratch_EraseStroke(Obj *self) {
    Fx32 dx = self->x - self->px;
    Fx32 dy = self->y - self->py;
    Fx32 n  = Abs(dx);
    if (Abs(dy) > n) {
        n = Abs(dy);
    }
    if (n > Fx32(0)) {
        s32 i;
        s32 sx    = (dx / n).v;
        s32 sy    = (dy / n).v;
        s32 x     = self->x.v;
        s32 y     = self->y.v;
        s32 steps = n.v >> 12;
        for (i = 0; i <= steps; i++) {
            CActorScratch_ErasePixels(self, (x + 0x800) >> 12, (y + 0x800) >> 12);
            x += sx;
            y += sy;
        }
    } else {
        CActorScratch_ErasePixels(self, self->x.v >> 12, self->y.v >> 12);
    }
}
