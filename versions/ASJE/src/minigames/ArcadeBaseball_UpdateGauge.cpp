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
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct St {
    u8 pad0[4];
    Fx32 f4;
    Fx32 f8;
    u8 padc[0x24 - 0xc];
    Fx32 f24;
    u8 f28;
    u8 f29;
};

struct Pad {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
};

extern "C" {
extern St *gArcadeBaseball;
extern Pad *gPad;

/* Baseball arcade: makes the gauge +0x24 oscillate between 0 and 32; the first press of B sets the power (+4), the
 * second the angle in degrees, 0 to 90 (+8). */
void ArcadeBaseball_UpdateGauge(void) {
    if (gArcadeBaseball->f28 >= 2) {
        return;
    }
    if (gArcadeBaseball->f29 != 0) {
        gArcadeBaseball->f24 += Fx32(0x800);
        if (gArcadeBaseball->f24 >= Fx32(0x20000)) {
            gArcadeBaseball->f29 = 0;
        }
    } else {
        gArcadeBaseball->f24 -= Fx32(0x800);
        if (gArcadeBaseball->f24 <= Fx32(0)) {
            gArcadeBaseball->f29 = 1;
        }
    }
    if ((gPad->f6 & 2) == 0) {
        return;
    }
    if (gArcadeBaseball->f28 == 0) {
        gArcadeBaseball->f28++;
        gArcadeBaseball->f4  = gArcadeBaseball->f24;
        gArcadeBaseball->f24 = Fx32(0);
        gArcadeBaseball->f29 = 1;
        return;
    }
    gArcadeBaseball->f28++;
    gArcadeBaseball->f8  = gArcadeBaseball->f24 * Fx32(0x5a00) * Fx32(0x800);
    gArcadeBaseball->f24 = Fx32(0);
    gArcadeBaseball->f29 = 1;
}
}
