/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator-() const {
        return Fx32(-v);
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
    s16 ToS16() const {
        return v >> 4;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Obj {
    u8 pad[0x24];
    s16 timer;
    s16 arg;
    u8 state;
    u8 pad29[3];
    s32 n;
};

struct Cur {
    s32 f0;
    s32 id;
    u8 pad8[0x10 - 0x8];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    s32 f24;
    s32 f28;
};

struct Game {
    u8 pad[0x19];
    u8 f19;
    u8 pad1a[0xda8 - 0x1a];
    Cur *cur;
    u8 paddac[0xe10 - 0xdac];
    s32 mode;
};

struct Elem {
    u8 pad[0x14];
    u32 flags;
    u8 pad18[0x4a - 0x18];
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    u8 pad52[2];
    s32 x;
    s32 y;
    u8 pad5c[0x74 - 0x5c];
};

struct Slot {
    u32 flags;
    u8 pad[4];
    Elem e[4];
};

struct Pad {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
};

struct Save {
    u8 pad[0x50];
    u8 f50;
};

extern "C" {
extern Game *gGame;
extern s32 gScreen;
extern Slot gBgLayers[];
extern Pad *gStylus;
extern Save *gState;
void Game_OpenMenu(Game *, s32, s32, s32, s32, s32);
void Bg_ResetAllLayers(void);
}

static inline Fx32 Abs(const Fx32 &a) {
    if (a < Fx32(0)) {
        return -a;
    }
    return a;
}

/* State 5 zooms layer 3 of the current screen: the scale is 1 / (0.25 to 0.27) over a 40 frame cycle and the
   layer origin follows it. The other states start a screen change on the flag, the timer or the input bit. */

/* Runs the picture screen by mode (+0x28): automatic chaining after a delay, painting sway in mode 5, return to
 * the title or next video when the screen is touched. */
extern "C" void CBGDisplayMenu_Update(Obj *self) {
    if (self->state == 4) {
        Game *game = gGame;
        u8 phase   = game->f19;
        game->f19  = 0;
        if (phase == 0) {
            return;
        }
        Game_OpenMenu(gGame, 0x26, 0, 0x18, 0, 3);
        Game_OpenMenu(gGame, 0x2b, 1, 3, 0x32, 0);
        return;
    }
    if (self->state == 5) {
        Fx32 ratio   = Abs(Fx32(self->n << 12) / Fx32(0x14000));
        Fx32 divisor = ratio * Fx32(0x400) + (Fx32(0x1000) - ratio) * Fx32(0x451);
        Fx32 s       = Fx32(0x1000) / divisor;
        Fx32 x       = Fx32(-0x80000) * s + Fx32(0xc0000);
        Fx32 y       = Fx32(-0x60000) * s + Fx32(0x80000);
        self->n++;
        if (self->n > 20) {
            self->n = -20;
        }
        Elem *e = &gBgLayers[gScreen].e[3];
        e->flags |= 0x502;
        e->x           = x.v >> 4;
        e->y           = y.v >> 4;
        s16 scaleShort = s.ToS16();
        e->pa          = scaleShort;
        e->pb          = 0;
        e->pc          = 0;
        e->pd          = scaleShort;
        return;
    }
    if (self->state == 6) {
        return;
    }
    s16 c       = self->timer;
    self->timer = c - 1;
    if (c > 0 && self->state != 0) {
        return;
    }
    u8 phase = self->state;
    if (phase != 0) {
        Game_OpenMenu(gGame, 0x2b, 1, phase - 1, self->arg, 0);
        return;
    }
    if (phase != 0) {
        return;
    }
    if (gStylus->b4 == 0) {
        return;
    }
    Game *game = gGame;
    if (game->mode != 0x32) {
        return;
    }
    Cur *q = game->cur;
    s32 menuId;
    if (q != 0) {
        menuId = q->id;
    } else {
        menuId = 0x32;
    }
    if (menuId == 0x26) {
        if (q->f10 == 0) {
            Game_OpenMenu(game, q->f24, 0, 0, gState->f50, 0xf);
        } else {
            Game_OpenMenu(game, q->f24, 0, 0, 0, 0);
        }
        Game_OpenMenu(gGame, q->f28, 1, 0, 0, 0);
        Bg_ResetAllLayers();
        return;
    }
    Game_OpenMenu(game, 0x18, 0, 0, 0, 0);
    Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
    Bg_ResetAllLayers();
}
