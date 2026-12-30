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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(const Fx32 &b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

/* Splits an RGB555 color into its three channels as 20.12 fixed point. */
static inline void UnpackRgb555(u16 c, Fx32 &r, Fx32 &g, Fx32 &b) {
    r = Fx32((c & 0x1f) << 12);
    g = Fx32(((c & 0x3e0) >> 5) << 12);
    b = Fx32(((c & 0x7c00) >> 10) << 12);
}

static inline u16 PackRgb555(const Fx32 &r, const Fx32 &g, const Fx32 &b) {
    return (r.v >> 12) | ((g.v >> 12) << 5) | ((b.v >> 12) << 10);
}

/* Blends two BGR555 colors (from toward to) by the Fx32 ratio ratio and returns the resulting color. */
extern "C" u16 Palette_LerpColor(u16 from, u16 to, Fx32 ratio) {
    Fx32 r0, g0, b0;
    Fx32 r1, g1, b1;
    Fx32 r, g, b;

    UnpackRgb555(from, r0, g0, b0);
    UnpackRgb555(to, r1, g1, b1);
    r = (r1 - r0) * ratio + r0;
    g = (g1 - g0) * ratio + g0;
    b = (b1 - b0) * ratio + b0;
    return PackRgb555(r, g, b);
}
