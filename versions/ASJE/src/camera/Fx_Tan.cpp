/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 FX_Div(s32, s32);
extern s16 gSinTable[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
};

static inline s32 Idx(const Fx32 &a) {
    return (s32) (((u32) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 32) << 4) >> 16);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

/* Computes the tangent of an Fx32 angle in radians by dividing the sine by the cosine read from gSinTable. */
extern "C" Fx32 Fx_Tan(Fx32 a) {
    return Sin(a) / Cos(a);
}
