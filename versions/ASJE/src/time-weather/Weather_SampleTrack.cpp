/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32 num, s32 den);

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
    Fx32 operator*(s32 b) const {
        return Fx32(b * v);
    }
};

/* One keyframe of an environment track (0xc bytes). 0x8000 in fog/color means "not set". */
struct Key {
    Fx32 x;
    u16 fog;
    u16 color; /* RGB555 */
    u8 alpha;
    u8 pad9[3];
    const Fx32 &X() const {
        return x;
    }
};

struct Track {
    u8 pad0[4];
    Key *keys;
    u16 id;
    u8 count;
};

static inline s32 Raw(const Fx32 &a) {
    return a.v;
}

static inline s32 MulInt(s32 d, Fx32 t) {
    return (s32) (((s64) d * t.v + 0x800) >> 12);
}

extern "C" {
extern Fx32 gAngle360Deg;

/* Computes fog, colour, alpha and offset of ambience track e for camera angle t, between two 12-byte keys; 0x8000
 * = missing value. */
void Weather_SampleTrack(void *self, Track *e, Fx32 t, Fx32 *shift, Fx32 *alpha, Fx32 *r, Fx32 *g, Fx32 *b, u16 *fog) {
    u32 j;
    u32 keyCount = e->count;
    s32 fullTurn = gAngle360Deg.v;
    u32 i        = (s32) (keyCount * t.v) / fullTurn;
    j            = i + 1;
    if (j >= keyCount) {
        j -= keyCount;
    }
    Fx32 f       = Fx32(FX_Div((t * Fx32(keyCount << 12) - Fx32(i * fullTurn)).v, fullTurn));
    Key *fromKey = &e->keys[i];
    Key *toKey   = &e->keys[j];

    *alpha = f * (toKey->alpha - fromKey->alpha) + Fx32(fromKey->alpha << 12);
    *shift = (toKey->x - fromKey->X()) * f + fromKey->X();
    if (fromKey->color == 0x8000) {
        if (toKey->color == 0x8000) {
            *r = *g = *b = Fx32(0x8000000);
        } else {
            *r = Fx32((toKey->color & 0x1f) << 12);
            *g = Fx32(((toKey->color & 0x3e0) >> 5) << 12);
            *b = Fx32(((toKey->color & 0x7c00) >> 10) << 12);
        }
    } else if (toKey->color == 0x8000) {
        *r = Fx32((fromKey->color & 0x1f) << 12);
        *g = Fx32(((fromKey->color & 0x3e0) >> 5) << 12);
        *b = Fx32(((fromKey->color & 0x7c00) >> 10) << 12);
    } else {
        *r = Fx32(((toKey->color & 0x1f) - (fromKey->color & 0x1f)) * Raw(f)) + Fx32((fromKey->color & 0x1f) << 12);
        *g = Fx32((((toKey->color & 0x3e0) >> 5) - ((fromKey->color & 0x3e0) >> 5)) * Raw(f)) +
             Fx32(((fromKey->color & 0x3e0) >> 5) << 12);
        *b = Fx32((((toKey->color & 0x7c00) >> 10) - ((fromKey->color & 0x7c00) >> 10)) * Raw(f)) +
             Fx32(((fromKey->color & 0x7c00) >> 10) << 12);
    }
    u16 fog0 = fromKey->fog;
    if (fog0 == 0x8000) {
        *fog = toKey->fog;
        return;
    }
    u16 fog1 = toKey->fog;
    if (fog1 == 0x8000) {
        *fog = fog0;
        return;
    }
    *fog = fog0 + MulInt(fog1 - fog0, f);
}
}
