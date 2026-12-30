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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

struct Info {
    u8 p0[4];
    u16 count;
};

struct Anim {
    Fx32 pos;
    s32 f4;
    Info *info;
    Fx32 Len() const {
        return Fx32(info->count << 12);
    }
};

struct S8 {
    Anim *a;
    u16 b;
};

extern "C" {
extern s32 gFxZero;

/* Advances a 3D animation by step frames (Fx32, negative = backwards); looping = loop. Returns true when an end is
 * reached. */
bool ModelAnimSlot_Advance(S8 *slot, Fx32 step, s32 looping) {
    Anim *animObject = slot->a;
    bool reachedEnd  = false;
    Fx32 t(animObject->pos.v + step.v);
    if (t >= animObject->Len()) {
        if (looping) {
            t.v = gFxZero;
        } else {
            t = animObject->Len();
        }
        reachedEnd = true;
    } else if (t.v < gFxZero) {
        if (looping) {
            t += animObject->Len();
        } else {
            t.v = gFxZero;
        }
        reachedEnd = true;
    }
    animObject->pos = t;
    return reachedEnd;
}
}
