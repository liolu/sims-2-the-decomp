/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void Screen_PushCurrent(s32);
s32 FX_Div(s32, s32);
void Screen_PopCurrent(void);
void CScene_RunScript(void *, u8);
void Bg_SetScrollY(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct V {
    virtual void f0();
};

struct Mgr {
    u8 pad[0xfc];
    void *fc;
};

struct Fade {
    u8 pad0[0x8];
    s32 state;
    u8 padc[0x10 - 0xc];
    s32 mode;
    u8 pad14[0x18 - 0x14];
    u8 b18;
    u8 pad19[0x1c - 0x19];
    s32 cnt;
    s32 dur;
    Fx32 t;
    V *obj;
    void (*cb)(void);
    s32 f30;
    u8 pad34[0x544 - 0x34];
    s32 h;
    s32 y;
    s32 z;
};

extern "C" {
void CPopupManager_UpdateButtons(Fade *);
extern Mgr *gWorld;
}

/* Animates the message according to state +8: 1 rising, 2 open (calls object +0x28 then function +0x2C), 3 sliding
 * down, 4 and 5 closing; +0x1C and +0x20 = counter and duration. */
extern "C" void CPopupManager_Update(Fade *self) {
    if (self->state < 1) {
        return;
    }
    if (self->state == 4) {
        return;
    }
    Screen_PushCurrent(1);
    if (self->dur != 0) {
        if (self->state != 3 || self->f30 == 0) {
            self->cnt++;
        }
        self->t = Fx32(self->cnt << 12) / Fx32(self->dur << 12);
    }
    switch (self->state) {
        case 0:
            break;
        case 1: {
            s32 h   = self->h;
            self->y = h + (((Fx32(0x1000) - self->t) * Fx32((0xc0 - h) << 12)).v >> 12);
            self->z = (self->t * Fx32(0x8000)).v >> 12;
            if (self->cnt >= self->dur) {
                self->state = 2;
                self->cnt   = 0;
                self->dur   = 0;
            }
            break;
        }
        case 2:
            self->y = self->h;
            self->z = 8;
            if (self->obj != 0) {
                self->obj->f0();
                self->obj = 0;
            }
            if (self->cb != 0) {
                self->cb();
                self->cb = 0;
            }
            break;
        case 3: {
            s32 h   = self->h;
            self->y = h + ((self->t * Fx32((0xc0 - h) << 12)).v >> 12);
            self->z = ((Fx32(0x1000) - self->t) * Fx32(0x8000)).v >> 12;
            if (self->cnt >= self->dur) {
                self->state = 4;
                self->cnt   = 0;
                self->dur   = 0;
                Screen_PopCurrent();
                return;
            }
            break;
        }
        case 4:
            break;
        case 5: {
            u8 b        = self->b18;
            self->state = 0;
            self->b18   = 0;
            Screen_PopCurrent();
            CScene_RunScript(gWorld->fc, b);
            return;
        }
    }
    if (self->state == 2 && self->mode != 3) {
        CPopupManager_UpdateButtons(self);
    }
    Bg_SetScrollY(0, -self->y << 16);
    Screen_PopCurrent();
}
