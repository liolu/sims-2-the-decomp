/* compiler: 1.2/sp2p3 -pragma "inline_max_size(10000)" */
#include "m2c.h"

struct H4 {
    u16 a, b;
};
struct B4 {
    u8 a, b, c, d;
};
struct U16One {
    u16 v;
};

extern "C" {
extern s32 gScreen;
s32 FX_Div(s32, s32);
void Bg_ClearLayerWithTile(s32 a, s32 b);
void Bg_ClearLayerByControl(U16One *p);
void Bg_LoadFileWithControl(U16One a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, H4 h, B4 i, s32 j);
void Bg_LoadFile(s32 a, s32 b, s32 c, s32 d, s32 e, s32 e2, H4 f, B4 g, s32 h);
void Bg_CopyFilePalette(s32 a, s32 b, s32 c, s32 d);
void Bg_SetScrollX(s32 a, s32 b);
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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

struct Obj {
    u8 pad0[0xc0];
    U16One bg[2];
    s32 state;
    s32 count;
    s32 dur;
    u16 d0;
    u16 d2;
    s32 d4;
    u8 pad1[0xe4 - 0xd8];
    u8 e4;
    u8 pad2[3];
    Fx32 e8;
    Fx32 ec;
    s32 f0;
    u8 pad3[0x108 - 0xf4];
    u8 x108;
};

static inline void Load1(U16One *bg, s32 k) {
    H4 h1;
    B4 b1;
    u8 *q;
    u16 *w;

    q    = (u8 *) &b1;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    w    = (u16 *) &h1;
    w[0] = 0;
    w[1] = 0;
    Bg_LoadFileWithControl(*bg, 0x1a5a, k, 0, 0, 0, 0, h1, b1, 5);
}

static inline void Load2(Obj *o) {
    H4 h2;
    B4 b2;
    u8 *q;
    u16 *w;

    q    = (u8 *) &b2;
    q[0] = 0;
    q[1] = 0;
    q[2] = 0;
    q[3] = 0;
    w    = (u16 *) &h2;
    w[0] = 0;
    w[1] = 0;
    Bg_LoadFile(3, o->d0, 1, 0x50, 0x50, 0xb0, h2, b2, 0);
}

static inline void Setup(Obj *o) {
    U16One *bg;
    s32 k;

    Bg_ClearLayerWithTile(3, 1);
    o->x108 = 0;
    if (o->d0 == 0xffff) {
        o->e8   = Fx32(0);
        o->ec   = Fx32(0x80);
        k       = 1;
        o->x108 = 1;
        o->f0   = 0;
        if (o->e4 == 0) {
            bg = &o->bg[1];
            k  = 0x79;
        } else {
            bg = &o->bg[0];
        }
        Bg_ClearLayerByControl(bg);
        Load1(bg, k);
        o->d0 = 0x1a5a;
        o->d2 = 0x1a5a;
    }
    Bg_ClearLayerWithTile(3, 0);
    Load2(o);
    Bg_CopyFilePalette((s32) ((u8 *) 0x5000000 + (gScreen << 10)) + 0xa0, o->d2, 0x50, 0xb0);
}

static inline void Enter(Obj *o) {
    Setup(o);
}

/* Animates the target image: scrolls layer 3 out then in over 4 frames, loading the new image in between. */
extern "C" void GPMenu_CCore_UpdatePortrait(Obj *self) {
    if (self->state == 0) {
        return;
    }
    if (self->state == 2) {
        return;
    }
    Fx32 t(0x1000);
    Fx32 off(0);
    if (self->dur != 0) {
        self->count++;
        t = Fx32(self->count << 12) / Fx32(self->dur << 12);
    }
    switch (self->state) {
        case 1:
            off = (Fx32(0x1000) - t) * Fx32(0x50000);
            if (self->count >= self->dur) {
                self->dur   = 0;
                self->state = 2;
            }
            break;
        case 3:
            off = -t * Fx32(0x50000);
            if (self->count > self->dur) {
                self->count = 0;
                self->dur   = 4;
                self->state = 1;
                Enter(self);
            }
            break;
    }
    Bg_SetScrollX(3, -((self->d4 << 16) + (off.v << 4)));
}
