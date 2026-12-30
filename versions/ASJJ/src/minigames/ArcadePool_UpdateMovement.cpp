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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Pad {
    u16 x0;
    u16 held;
};

struct Cursor {
    s32 x0;
    s32 x4;
    Fx32 x;
    Fx32 y;
    Fx32 velX;
    Fx32 velY;
};

extern "C" {
extern Pad *gPad;
extern Cursor *gArcadePool;
}

/* Deluxe Pool: the D-pad accelerates the character in four directions (2 pixels per frame at most), with slowdown
 * and pool limits. */
extern "C" void ArcadePool_UpdateMovement(void) {
    if (gPad->held & 0x20) {
        gArcadePool->velX -= Fx32(0x200);
        if (gArcadePool->velX < Fx32(-0x2000)) {
            gArcadePool->velX = Fx32(-0x2000);
        }
    } else if (gPad->held & 0x10) {
        gArcadePool->velX += Fx32(0x200);
        if (gArcadePool->velX > Fx32(0x2000)) {
            gArcadePool->velX = Fx32(0x2000);
        }
    } else if (gArcadePool->velX < Fx32(0)) {
        gArcadePool->velX += Fx32(0x200);
    } else if (gArcadePool->velX > Fx32(0)) {
        gArcadePool->velX -= Fx32(0x200);
    }

    if (gPad->held & 0x40) {
        gArcadePool->velY -= Fx32(0x200);
        if (gArcadePool->velY < Fx32(-0x2000)) {
            gArcadePool->velY = Fx32(-0x2000);
        }
    } else if (gPad->held & 0x80) {
        gArcadePool->velY += Fx32(0x200);
        if (gArcadePool->velY > Fx32(0x2000)) {
            gArcadePool->velY = Fx32(0x2000);
        }
    } else if (gArcadePool->velY < Fx32(0)) {
        gArcadePool->velY += Fx32(0x200);
    } else if (gArcadePool->velY > Fx32(0)) {
        gArcadePool->velY -= Fx32(0x200);
    }

    gArcadePool->x += gArcadePool->velX;
    gArcadePool->y += gArcadePool->velY;
    if (gArcadePool->x > Fx32(0x58000)) {
        gArcadePool->x = Fx32(0x58000);
    }
    if (gArcadePool->x < Fx32(0x8000)) {
        gArcadePool->x = Fx32(0x8000);
    }
    if (gArcadePool->y > Fx32(0x68000)) {
        gArcadePool->y = Fx32(0x68000);
    }
    if (gArcadePool->y < Fx32(0x10000)) {
        gArcadePool->y = Fx32(0x10000);
    }
}
