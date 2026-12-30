/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(const Fx32 &b) const {
        return Fx32(FX_Div(v, b.v));
    }
};

struct Obj {
    u8 pad[0x20];
    Fx32 f20;
    Fx32 f24;
};

extern "C" {
extern Fx32 data_0213e21c;

/* Computes the target angle of the energy needle (pi to 2 pi, +0x24): energy = remaining energy, animate = 0 to
 * place the needle at once. */
void MetalDetector_SetNeedleTarget(Obj *display, Fx32 energy, s32 animate) {
    Fx32 r       = (Fx32(0x6486) - Fx32(0x3243)) * energy / data_0213e21c + Fx32(0x3243);
    display->f24 = r;
    if (animate == 0) {
        display->f20 = r;
    }
}
}
