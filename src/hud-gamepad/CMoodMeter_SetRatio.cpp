/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Obj {
    u8 pad[8];
    u8 f8;
    u8 pad9[3];
    Fx32 c;
    Fx32 x10;
    Fx32 max;
};

/* Sets the meter to fraction ratio (0 to 0x1000) of its maximum length +0x14; animate = 0 applies it without
 * animation. */
extern "C" void CMoodMeter_SetRatio(Obj *self, Fx32 ratio, s32 animate) {
    self->c = ratio * self->max;
    if (self->c < Fx32(0)) {
        self->c = Fx32(0);
    } else if (self->c > self->max) {
        self->c = self->max;
    }
    if (animate == 0) {
        self->x10 = self->c;
    }
    self->f8 |= 1;
}
