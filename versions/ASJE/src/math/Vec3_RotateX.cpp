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

struct Vec3 {
    Fx32 x;
    Fx32 y;
    Fx32 z;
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

/* Rotates a Vec3 around the X axis by an angle in Fx32 radians; the X component is unchanged. */
extern "C" void Vec3_RotateX(Vec3 *vec, const Fx32 &a) {
    Fx32 sine   = Sin(a);
    Fx32 cosine = Cos(a);
    Fx32 y      = vec->y;
    Fx32 z      = vec->z;
    vec->y      = y * cosine - z * sine;
    vec->z      = z * cosine + y * sine;
}
