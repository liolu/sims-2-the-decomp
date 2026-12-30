/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Sqrt(s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
};

static inline Fx32 Sqrt(Fx32 a) {
    return Fx32(FX_Sqrt(a.v));
}

struct Vec2 {
    Fx32 x, y;
};

/* Returns the Fx32 length of the 2D vector vec, as the square root of x2 + y2. */
extern "C" Fx32 Vec2_Length(const Vec2 *vec) {
    return Sqrt(vec->x * vec->x + vec->y * vec->y);
}
