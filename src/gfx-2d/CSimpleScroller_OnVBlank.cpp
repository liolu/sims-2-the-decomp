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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    s32 Diff(Fx32 b) const {
        return v - b.v;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    s32 Round() const {
        return (v + 0x800) >> 12;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
    void Copy(const Vec2 &b) {
        x = b.x;
        y = b.y;
    }
    Vec2 &operator=(const Vec2 &b) {
        x.v = b.x.v;
        y   = b.y;
        return *this;
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x.Diff(b.x), y.Diff(b.y));
    }
    Vec2 operator+(const Vec2 &b) const {
        return Vec2((x + b.x).v, (y + b.y).v);
    }
    Vec2 operator*(const Fx32 &s) const {
        return Vec2((x * s).v, (y * s).v);
    }
};

/* BGnHOFS / BGnVOFS */
struct BgOffsetRegs {
    u16 x;
    u16 y;
};

/* Scrolling background layer: the object CSimpleScroller_Ctor builds and CSimpleScroller_DrawTiles (its `BgLayer`) draws */
struct ScrollBg {
    /* draws the map tiles [row, row + rows) x [col, col + cols) */
    typedef void (ScrollBg::*DrawFn)(s32 row, s32 rows, s32 col, s32 cols);

    u8 unk_00[0x18];
    BgOffsetRegs *regs; /* 0x18 */
    u8 unk_1c[0x24 - 0x1c];
    u8 affine; /* 0x24 */
    u8 unk_25[0x40 - 0x25];
    DrawFn draw; /* 0x40 */
    u8 unk_48[0x50 - 0x48];
    s32 oldCol; /* 0x50 */
    s32 oldRow; /* 0x54 */
    s32 col;    /* 0x58 */
    s32 row;    /* 0x5c */
    Vec2 prev;  /* 0x60 */
    Vec2 pos;   /* 0x68 */
    u8 unk_70[0x78 - 0x70];
    Vec2 from; /* 0x78 */
    Vec2 to;   /* 0x80 */
    s32 step;  /* 0x88 */
    s32 steps; /* 0x8c */
    u8 unk_90[0x94 - 0x90];
    u8 redraw;  /* 0x94 */
    u8 enabled; /* 0x95 */
};

static inline s32 Abs(s32 x) {
    return x < 0 ? -x : x;
}

/* Moves the layer one step towards its target, draws the map tiles that scrolled into view (all 32x32 after a
   long jump) and writes the hardware offsets. */

/* Slides the background toward its target position and redraws only the newly visible tile rows and columns. */
extern "C" void CSimpleScroller_OnVBlank(ScrollBg *self) {
    s32 dy;
    s32 dx;

    if (self->enabled == 0) {
        return;
    }
    if (self->steps <= 0) {
        self->pos.Copy(self->to);
    } else {
        Fx32 t    = Fx32(self->step++ << 12) / Fx32(self->steps << 12);
        self->pos = (self->to - self->from) * t + self->from;
        if (self->step >= self->steps) {
            self->step  = 0;
            self->steps = 0;
        }
    }
    self->col = self->pos.x.Round() / 8;
    self->row = self->pos.y.Round() / 8;
    if (self->redraw != 0 || Abs(dx = self->col - self->oldCol) >= 32 || Abs(dy = self->row - self->oldRow) >= 32) {
        (self->*self->draw)(self->row, 32, self->col, 32);
        self->redraw = 0;
    } else {
        s32 row  = self->row;
        s32 rows = 32;
        if (dy > 0) {
            (self->*self->draw)(self->oldRow + 32, dy, self->col, 32);
            rows = 32 - dy;
            row  = self->row;
        } else if (dy < 0) {
            (self->*self->draw)(self->row, -dy, self->col, 32);
            rows = dy + 32;
            row  = self->row - dy;
        }
        if (dx > 0) {
            (self->*self->draw)(row, rows, self->oldCol + 32, dx);
        } else if (dx < 0) {
            (self->*self->draw)(row, rows, self->col, -dx);
        }
    }
    self->oldRow = self->row;
    self->oldCol = self->col;
    if (self->affine == 0) {
        self->regs->x = self->pos.x.Round();
        self->regs->y = self->pos.y.Round();
    }
    self->prev.Copy(self->pos);
}
