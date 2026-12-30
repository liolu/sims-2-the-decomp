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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 ToInt() const {
        return (v + 0x800) >> 12;
    }
};

struct BgCnt {
    u16 pri : 2;
    u16 charBase : 3;
    u16 rest : 11;
};

struct Obj {
    u8 pad0[0xc0];
    BgCnt bg[2];
    u8 pad1[0xe4 - 0xc4];
    u8 xe4;
    u8 pad2[3];
    Fx32 angle;
    Fx32 speed;
    u8 pad3[0x100 - 0xf0];
    s32 delay;
    Fx32 accel;
    u8 active;
    u8 dirty;
};

extern "C" {
extern s32 gScreen;
void GPMenu_CCore_UpdateSpinTouch(Obj *);
s32 RomBin_ReadAsync(s32, u32 *);
}

/* Rotates the default image: angle +0xE8, speed +0xEC brought back to 0x80, then asynchronously loads view 0x1A3A
 * to 0x1A59 into the hidden background. */
extern "C" void GPMenu_CCore_UpdateSpin(Obj *self) {
    u32 vramDest;
    BgCnt *hiddenBg;
    s32 tileBase;
    u16 fileId;

    if (!self->active) {
        return;
    }
    self->dirty = 1;
    GPMenu_CCore_UpdateSpinTouch(self);
    if (self->xe4 == 0) {
        hiddenBg = &self->bg[1];
        tileBase = 0x79;
    } else {
        hiddenBg = &self->bg[0];
        tileBase = 1;
    }
    if (self->delay == 0) {
        if (self->accel < Fx32(8)) {
            self->accel += Fx32(1);
            if (self->accel > Fx32(8)) {
                self->accel = Fx32(8);
            }
        }
        if (self->speed < Fx32(0x80)) {
            self->speed += self->accel;
            if (self->speed > Fx32(0x80)) {
                self->speed = Fx32(0x80);
            }
        } else if (self->speed > Fx32(0x80)) {
            self->speed -= self->accel;
            if (self->speed < Fx32(0x80)) {
                self->speed = Fx32(0x80);
            }
        }
    } else {
        self->delay--;
    }
    self->angle += self->speed;
    self->angle.v &= 0xfff;
    fileId   = (u16) (0x1a3a + (self->angle * Fx32(0x1f000)).ToInt());
    vramDest = (gScreen << 21) + 0x6000000 + (hiddenBg->charBase << 14) + tileBase * 64;
    RomBin_ReadAsync(fileId, &vramDest);
}
