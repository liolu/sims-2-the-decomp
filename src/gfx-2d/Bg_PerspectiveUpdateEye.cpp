/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
extern s16 gSinTable[];
}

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

struct Obj {
    Fx32 x;
    Fx32 y;
    Fx32 cx;
    Fx32 cy;
    Fx32 f10;
    Fx32 dist;
    Fx32 f18;
    Fx32 f1c;
    Fx32 a;
    Fx32 b;
};

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

/* Recomputes the eye position (+0, +4) of a perspective background from the target, the distance (+0x14) and the
 * angles (+0x20, +0x24). */
extern "C" void Bg_PerspectiveUpdateEye(Obj *view) {
    Fx32 t  = view->dist * Sin(view->a);
    view->x = view->cx - t * Sin(view->b);
    view->y = view->cy - t * Cos(view->b);
}
