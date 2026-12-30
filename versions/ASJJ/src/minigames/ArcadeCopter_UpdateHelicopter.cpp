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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    s32 Int() const {
        return v >> 12;
    }
};

/* Created by ArcadeCopter_Enter; ArcadeCopter_IsInCloud tests the shot against a tile map.
   Member names are guesses from how the fields are used */
struct AimScreen {
    u8 *owner;
    s32 shotActive;
    s32 unk_08;
    Fx32 x;
    Fx32 y;
    Fx32 speedX;
    Fx32 speedY;
    Fx32 shotX;
    Fx32 shotY;
    Fx32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
};

struct Pad {
    u16 unk_00;
    u16 held;
    u16 unk_04;
    u16 unk_06;
};

extern "C" {
extern AimScreen *gArcadeCopter;
extern Pad *gPad;
s32 Sound_PlayAt(s32 sound, void *pos);
}

/* Copter machine: the D-pad accelerates the helicopter (2 pixels per frame at most) within its limits; B drops the
 * character and keeps the height used for scoring. */
extern "C" void ArcadeCopter_UpdateHelicopter(void) {
    if (gPad->held & 0x20) {
        gArcadeCopter->speedX -= Fx32(0x200);
        if (gArcadeCopter->speedX < Fx32(-0x2000)) {
            gArcadeCopter->speedX = Fx32(-0x2000);
        }
    } else if (gPad->held & 0x10) {
        gArcadeCopter->speedX += Fx32(0x200);
        if (gArcadeCopter->speedX > Fx32(0x2000)) {
            gArcadeCopter->speedX = Fx32(0x2000);
        }
    } else if (gArcadeCopter->speedX < Fx32(0)) {
        gArcadeCopter->speedX += Fx32(0x200);
    } else if (gArcadeCopter->speedX > Fx32(0)) {
        gArcadeCopter->speedX -= Fx32(0x200);
    }

    if (gPad->held & 0x40) {
        gArcadeCopter->speedY -= Fx32(0x200);
        if (gArcadeCopter->speedY < Fx32(-0x2000)) {
            gArcadeCopter->speedY = Fx32(-0x2000);
        }
    } else if (gPad->held & 0x80) {
        gArcadeCopter->speedY += Fx32(0x200);
        if (gArcadeCopter->speedY > Fx32(0x2000)) {
            gArcadeCopter->speedY = Fx32(0x2000);
        }
    } else if (gArcadeCopter->speedY < Fx32(0)) {
        gArcadeCopter->speedY += Fx32(0x200);
    } else if (gArcadeCopter->speedY > Fx32(0)) {
        gArcadeCopter->speedY -= Fx32(0x200);
    }

    gArcadeCopter->x += gArcadeCopter->speedX;
    gArcadeCopter->y += gArcadeCopter->speedY;
    if (gArcadeCopter->x > Fx32(0x60000)) {
        gArcadeCopter->x = Fx32(0x60000);
    }
    if (gArcadeCopter->x < Fx32(0)) {
        gArcadeCopter->x = Fx32(0);
    }
    if (gArcadeCopter->y > Fx32(0x60000)) {
        gArcadeCopter->y = Fx32(0x60000);
    }
    if (gArcadeCopter->y < Fx32(0x10000)) {
        gArcadeCopter->y = Fx32(0x10000);
    }
    gArcadeCopter->unk_40 = 0x55 - (gArcadeCopter->y.Int() - 0x10);

    if (!(gPad->unk_06 & 2)) {
        return;
    }
    if (gArcadeCopter->shotActive != 0) {
        return;
    }
    gArcadeCopter->unk_44     = gArcadeCopter->unk_40;
    gArcadeCopter->shotX      = gArcadeCopter->x + Fx32(0x12000);
    gArcadeCopter->shotY      = gArcadeCopter->y + Fx32(0xb000);
    gArcadeCopter->shotActive = 1;
    gArcadeCopter->unk_34     = 0;
    gArcadeCopter->unk_38     = 1;
    Sound_PlayAt(0x20, gArcadeCopter->owner + 0x78);
}
