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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    s32 Int() const {
        return v >> 12;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct U16One {
    u16 a;
};

struct Spr {
    virtual void f0();
    virtual void Release();
    u8 pad4[4];
    s32 buf[2][0xc0];
    u8 f608;
};

struct Fling {
    Vec2 pos;
    Vec2 vel;
    Fx32 slope;
    Fx32 f30;
    Fx32 f34;
    Spr *spr;
    u8 f3c;
};

struct Obj {
    u8 pad0[0x118];
    u16 *tbl;
    u8 pad11c[0xc9e0 - 0x11c];
    void *c9e0;
    u8 padc9e4[0xc9f4 - 0xc9e4];
    u8 state;
    u8 padc9f5[2];
    u8 next;
    u8 padc9f8[0xca1c - 0xc9f8];
    Fling fl;
};

extern "C" {
extern U16One data_ov000_0214e834;
void Bg_ShowLayer(s32);
void Bg_SetScroll(s32, s32, s32);
void Bg_HideLayer(s32);
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(s32, s32);
void Mem_Set(void *, s32, s32);
void Bg_SetControl(s32, U16One);
void Bg_SetScrollPixels(s32, s32, s32);
}

static inline s32 ClampX(s32 a) {
    if (a < 0) {
        a = 0;
    } else if (a >= 0x100) {
        a = 0xff;
    }
    return a;
}

/* Animates the torn membrane: spreads layers 1 and 2 with windows recomputed every line, then goes to the next
 * state once the opening reaches 192 pixels. */
extern "C" void CAlienAutopsy_UpdateTear(Obj *self) {
    self->fl.f30 += self->fl.f34;
    self->fl.f34 += Fx32(0xcc);
    if (self->fl.f3c == 0) {
        self->fl.f3c = 1;
    } else if (self->fl.f3c == 1) {
        self->fl.f3c = 2;
        Bg_ShowLayer(1);
    }
    if (self->fl.f30 < Fx32(0xc0000)) {
        s32 i;
        Vec2 edges;
        Fx32 leftEdge, rightEdge;
        s32 *windowBuffer = self->fl.spr->buf[self->fl.spr->f608 ^ 1];
        edges.x = -self->fl.pos.y * self->fl.slope + (self->fl.f30 * self->fl.vel.y) * self->fl.slope + self->fl.pos.x -
                  self->fl.f30 * self->fl.vel.x;
        edges.y = -self->fl.pos.y * self->fl.slope - (self->fl.f30 * self->fl.vel.y) * self->fl.slope + self->fl.pos.x +
                  self->fl.f30 * self->fl.vel.x;
        leftEdge  = edges.x;
        rightEdge = edges.y;
        for (i = 0; i < 0xc0; i++) {
            s32 a         = leftEdge.Int();
            s32 b         = rightEdge.Int();
            a             = ClampX(a);
            b             = ClampX(b);
            u16 v         = self->tbl[i];
            s32 spanStart = v >> 8;
            s32 leftEnd   = v & 0xff;
            u16 leftWindow;
            s32 rightStart;
            if ((v & 0xff) > a) {
                leftEnd = a;
                if (a < spanStart) {
                    leftEnd = spanStart;
                }
            }
            leftWindow = leftEnd | (spanStart << 8);
            rightStart = spanStart;
            if (spanStart < b) {
                rightStart = b;
                if (b > (v & 0xff)) {
                    rightStart = v & 0xff;
                }
            }
            windowBuffer[i] = leftWindow | ((u16) ((v & 0xff) | (rightStart << 8)) << 16);
            leftEdge += self->fl.slope;
            rightEdge += self->fl.slope;
        }
        self->fl.spr->f608 ^= 1;
        Bg_SetScroll(2, (self->fl.f30 * self->fl.vel.x).v << 4, (self->fl.f30 * self->fl.vel.y).v << 4);
        Bg_SetScroll(1, (-(self->fl.f30 * self->fl.vel.x)).v << 4, (-(self->fl.f30 * self->fl.vel.y)).v << 4);
    } else {
        Bg_HideLayer(2);
        Bg_HideLayer(1);
        if (self->fl.spr != 0) {
            self->fl.spr->Release();
        }
        self->fl.spr = 0;
        Screen_SetBlendPlanes(2, 0x3d);
        Screen_SetBlendAlpha(0xe, 4);
        Mem_Set(self->c9e0, 0, 0x6000);
        Bg_SetControl(1, data_ov000_0214e834);
        Bg_SetScrollPixels(1, 0, 0);
        self->state = self->next;
    }
}
