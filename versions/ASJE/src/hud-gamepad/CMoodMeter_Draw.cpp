/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;

struct Obj {
    u8 pad[4];
    u16 x4, x6;
    u8 flags;
    u8 f9;
    s8 fa;
    u8 pad_b;
    s32 target;
    s32 disp;
    u8 pad14[4];
    u8 f18;
};

static inline A16 MakeA16(u16 x, u16 y) {
    A16 r;
    r.a = x;
    r.b = y;
    return r;
}

extern "C" {
void Bg_LoadFile(s32, u16, u16, s32, s32, s32, A16, B8, s32);

/* Draws the meter tile by tile: end caps, filled part and empty part from the value +0x10 and the length +0x18, on
 * row +9. */
void CMoodMeter_Draw(Obj *self) {
    s32 barTiles;
    s32 remaining;
    s32 column;
    s32 value;
    s32 tileCount;

    column    = 14;
    barTiles  = self->f18 * 2 + 2;
    value     = self->disp >> 12;
    remaining = value;

    if (value <= 4) {
        B8 b;
        b.a = value + 5;
        b.b = 0x18;
        b.c = 1;
        b.d = 2;
        Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
        remaining = 0;
    } else {
        B8 b;
        b.a = 9;
        b.b = 0x18;
        b.c = 1;
        b.d = 2;
        Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
        remaining -= 4;
    }
    column--;
    tileCount = remaining >> 3;
    if (tileCount > 0) {
        B8 b;
        b.a = 8;
        b.b = 0x1a;
        b.c = 1;
        b.d = 2;
        for (; tileCount > 0; tileCount--) {
            Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
            column--;
        }
    }
    if (value >= barTiles * 8 - 12) {
        if (barTiles == 14) {
            B8 b;
            b.a = (remaining & 7) + 5;
            b.b = 0x1c;
            b.c = 1;
            b.d = 2;
            Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
            return;
        } else {
            B8 b;
            b.a = remaining & 7;
            b.b = 0x1c;
            b.c = 1;
            b.d = 2;
            Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
            column--;
        }
    } else {
        {
            B8 b;
            b.a = remaining & 7;
            b.b = 0x1a;
            b.c = 1;
            b.d = 2;
            Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
        }
        column--;
        remaining = (column - 1) - (14 - barTiles);
        if (remaining > 0) {
            B8 b;
            b.a = 0;
            b.b = 0x1a;
            b.c = 1;
            b.d = 2;
            for (; remaining > 0; remaining--) {
                Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
                column--;
            }
        }
        if (barTiles == 14) {
            B8 b;
            b.a = 5;
            b.b = 0x1c;
            b.c = 1;
            b.d = 2;
            Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
            column--;
        } else {
            B8 b;
            b.a = 0;
            b.b = 0x1c;
            b.c = 1;
            b.d = 2;
            Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
            column--;
        }
    }
    tileCount = 13 - barTiles;
    if (tileCount > 0) {
        B8 b;
        b.a = 0;
        b.b = 0x1e;
        b.c = 1;
        b.d = 2;
        for (; tileCount > 0; tileCount--) {
            Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
            column--;
        }
    }
    {
        B8 b;
        b.a = 1;
        b.b = 0x1e;
        b.c = 1;
        b.d = 2;
        Bg_LoadFile(2, self->x4, self->x6, self->fa << 4, 0, 0, MakeA16(32 - column, self->f9), b, 0x105);
    }
}
}
