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
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Item {
    s32 a;
    s32 mode;
    s32 n;
};

/* Returns the width taken by a target in the strip (0x22 pixels), reduced while it appears or disappears over 6
 * frames. */
extern "C" Fx32 GPMenu_CTabInteract_GetTargetSpacing(void *self, Item *it) {
    Fx32 width;
    switch (it->mode) {
        case 0:
            width = Fx32((6 - it->n) << 12) / Fx32(0x6000) * Fx32(0x22000);
            break;
        case 1:
            width = Fx32(0x22000);
            break;
        case 2:
            width = Fx32(it->n << 12) / Fx32(0x6000) * Fx32(0x22000);
            break;
    }
    return width;
}
