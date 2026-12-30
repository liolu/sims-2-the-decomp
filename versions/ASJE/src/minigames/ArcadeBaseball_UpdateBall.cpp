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
    Fx32 &operator=(s32 x) {
        return *this = Fx32(x);
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

/* Launch minigame: states 0 and 1 pick the power and the angle with the gauge (ArcadeBaseball_UpdateGauge),
   2 launches, 3 is the flight, 4 waits for a key to start again */
struct Launch {
    void *unk_00;
    Fx32 power;
    Fx32 angle; /* degrees */
    Fx32 x;
    Fx32 y;
    Fx32 speedX;
    Fx32 speedY;
    u8 unk_1C;
    Fx32 scroll;
    Fx32 gauge;
    u8 state;
    u8 gaugeUp;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
};

struct Pad {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
};

extern "C" {
extern Launch *gArcadeBaseball;
extern Pad *gPad;
extern s16 gSinTable[];
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

/* Baseball arcade: launches the ball from power and angle, applies gravity 0x199, scrolls the field and stops it
 * on the ground; B then restarts. */
extern "C" void ArcadeBaseball_UpdateBall(void) {
    if (gArcadeBaseball->state == 2) {
        /* 0x47: degrees to radians */
        Fx32 speed              = gArcadeBaseball->power * Fx32(0x800);
        gArcadeBaseball->speedX = speed * Cos(gArcadeBaseball->angle * Fx32(0x47));
        gArcadeBaseball->speedY = -speed * Sin(gArcadeBaseball->angle * Fx32(0x47));
        gArcadeBaseball->state++;
    } else if (gArcadeBaseball->state == 3) {
        gArcadeBaseball->x += gArcadeBaseball->speedX;
        gArcadeBaseball->y += gArcadeBaseball->speedY;
        if (gArcadeBaseball->x - gArcadeBaseball->scroll > Fx32(0x60000)) {
            gArcadeBaseball->scroll = gArcadeBaseball->x - Fx32(0x60000);
        }
        if (gArcadeBaseball->y < Fx32(0x74000)) {
            gArcadeBaseball->speedY += Fx32(0x199);
        } else {
            gArcadeBaseball->speedX = Fx32(0);
            gArcadeBaseball->speedY = Fx32(0);
            gArcadeBaseball->state  = 4;
        }
    } else if (gArcadeBaseball->state == 4) {
        if (gPad->unk_06 & 2) {
            gArcadeBaseball->power   = 0;
            gArcadeBaseball->angle   = 0;
            gArcadeBaseball->unk_2C  = 0x40;
            gArcadeBaseball->unk_30  = 0x64;
            gArcadeBaseball->unk_34  = 0x40;
            gArcadeBaseball->unk_38  = 0x80;
            gArcadeBaseball->unk_3C  = 0x64;
            gArcadeBaseball->unk_40  = 0x80;
            gArcadeBaseball->x       = 0xa000;
            gArcadeBaseball->y       = 0x64000;
            gArcadeBaseball->speedX  = 0;
            gArcadeBaseball->speedY  = 0;
            gArcadeBaseball->unk_1C  = 0;
            gArcadeBaseball->scroll  = 0;
            gArcadeBaseball->state   = 0;
            gArcadeBaseball->gaugeUp = 1;
            gArcadeBaseball->gauge   = 0;
        }
    }
}
