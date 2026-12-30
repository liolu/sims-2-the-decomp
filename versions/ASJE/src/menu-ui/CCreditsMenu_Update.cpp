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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    s32 Int() const {
        return v >> 16;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

typedef struct {
    u8 p[0x24];
    Fx32 pos;
    Fx32 speed;
    s32 line;
} Obj;
typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;
typedef struct {
    u16 f0, f2, f4;
    u16 f6;
} Pad;
typedef struct {
    u8 p[0x50];
    u8 f50;
} Glob;

extern "C" {
extern s16 gSinTable[];
extern Fx32 data_0213e2cc;
extern u32 data_0213e2d0;
extern Fx32 gAngleZero;
extern Cam gPerspectiveBg;
extern Pad *gPad;
extern Glob *gState;
extern void *gGame;
void CCreditsMenu_DrawLine(Obj *, s32);
void Bg_SetPerspectiveYaw(Cam *, Fx32, s32);
void Bg_SetPerspectivePosition(Cam *, Fx32, Fx32);
void Bg_UpdatePerspective(Cam *);
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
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

/* Scrolls the credits in perspective; at line 0x1B3, or with A, B, Select or Start after line 0x8E, returns to the
 * saved room (State+0x50). */
extern "C" void CCreditsMenu_Update(Obj *self) {
    Fx32 pos = self->pos + self->speed;
    s32 line = pos.Int();
    s32 leave;

    /* function static: Fx32 angle = gAngleZero (value, then its guard flag) */
    if (!(data_0213e2d0 & 1)) {
        data_0213e2cc.v = gAngleZero.v;
        data_0213e2d0 |= 1;
    }
    if (line != self->line) {
        if (self->speed < Fx32(0)) {
            CCreditsMenu_DrawLine(self, line + 0x10);
        } else {
            CCreditsMenu_DrawLine(self, line);
        }
    }
    self->pos  = pos;
    self->line = line;
    Bg_SetPerspectiveYaw(&gPerspectiveBg, data_0213e2cc, 0);
    Bg_SetPerspectivePosition(&gPerspectiveBg, Fx32(0x80000) + Cos(data_0213e2cc) * Fx32(0) + Sin(data_0213e2cc) * Fx32(0),
                              self->pos + Fx32(0x70000) + Cos(data_0213e2cc) * Fx32(0) - Sin(data_0213e2cc) * Fx32(0));
    Bg_UpdatePerspective(&gPerspectiveBg);
    leave = 0;
    if (self->line == 0x1b3) {
        leave = 1;
    }
    if (self->line >= 0x8e) {
        u16 pressedKeys = gPad->f6;
        if ((pressedKeys & 8) || (pressedKeys & 4) || (pressedKeys & 2) || (pressedKeys & 1)) {
            leave = 1;
        }
    }
    if (leave == 0) {
        return;
    }
    Game_OpenMenu(gGame, 2, 0, 0, gState->f50, 1);
    Game_OpenMenu(gGame, 12, 1, 4, 0, 0);
}
