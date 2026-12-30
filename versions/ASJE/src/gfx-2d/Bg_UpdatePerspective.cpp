/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

/* 20.12 fixed point */
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(const Fx32 &b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(const Fx32 &b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        Fx32 r(*this);
        r += b;
        return r;
    }
    Fx32 operator-(Fx32 b) const {
        Fx32 r(*this);
        r -= b;
        return r;
    }
    friend Fx32 operator*(Fx32 a, Fx32 b) {
        return Fx32((s32) (((s64) a.v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    Fx32 &operator/=(Fx32 b) {
        *this = Fx32(FX_Div(v, b.v));
        return *this;
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    s32 Fix8() const {
        return (v + 8) >> 4;
    }
};

/* Affine parameters of one scanline (BGnPA..BGnY) */
struct Row {
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    s32 x;
    s32 y;
};

/* Copy request, run at the next v-blank by Game_OnVBlank */
struct Xfer {
    void *src;
    void *dst;
    u16 size;
    u8 x;
    u8 type;
};

struct Cam {
    Fx32 x;
    Fx32 y;
    u8 pad8[0x10 - 0x8];
    Fx32 height;
    u8 pad14[0x18 - 0x14];
    Fx32 zoom;
    s32 fov;
    s32 pitch;
    Fx32 angle;
    void *f28;
    void *f2c;
    u8 active;
};

extern "C" {
extern s16 gSinTable[];
extern s32 data_02139e00;
extern Xfer data_02139e04[];
extern Row data_0213a16c[];
extern void *gBgPerspectiveLines;
extern void *data_027e1100;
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
static inline void SetMatrix(Row *row, s16 pa, s32 pb, s32 pc, s16 pd) {
    row->pa = pa;
    row->pb = pb;
    row->pc = pc;
    row->pd = pd;
}
static inline void AddXfer(void *src, void *dst, u16 size, u8 x, u8 type) {
    Xfer *e = &data_02139e04[data_02139e00++];
    e->src  = src;
    e->dst  = dst;
    e->size = size;
    e->x    = x;
    e->type = type;
}

/* Computes the 192 scanline matrices of the perspective background from distance +0x14, zoom +0x18, tilt +0x20 and
 * angle +0x24. */
extern "C" void Bg_UpdatePerspective(Cam *view) {
    s32 step = view->fov / 192;
    s32 a;
    Fx32 cos = Cos(view->angle);
    Fx32 sin = Sin(view->angle);
    s32 i;
    Row *row = data_0213a16c;

    for (i = 0, a = 0; i < 0xc0; i++, row++, a += step) {
        s32 ang;
        s32 pitch;
        pitch = view->pitch;
        ang   = pitch + view->fov / 2 - a;
        Fx32 scale;
        scale = view->height / Cos(ang);
        scale *= Cos(ang - pitch);
        scale /= view->zoom;
        s32 p = (cos * scale).Fix8();
        s32 q = (sin * scale).Fix8();
        SetMatrix(row, p, q, -q, p);
        Fx32 h  = Fx32((0x60 - i) << 12);
        Fx32 w  = Fx32(0x80000);
        Fx32 y  = h * scale;
        Fx32 x  = w * scale;
        Fx32 rx = x * cos + y * sin;
        Fx32 ry = y * cos - x * sin;
        row->x  = view->x.Fix8() - rx.Fix8();
        row->y  = view->y.Fix8() - ry.Fix8();
    }
    if (view->active == 0) {
        return;
    }
    void *dstX = gBgPerspectiveLines;
    void *dstY = data_027e1100;
    AddXfer(data_0213a16c, dstX, 0xc00, 0x20, 4);
    AddXfer(data_0213a16c, dstY, 0x10, 0x20, 3);
}
