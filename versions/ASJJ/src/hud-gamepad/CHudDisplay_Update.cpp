/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;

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
};

struct Obj {
    u8 pad[4];
    u16 x4, x6;
    u8 flags;
    u8 f9;
    s8 fa;
    u8 pad_b;
    Fx32 target;
    Fx32 disp;
    u8 pad14[6];
    s16 timer;
    u8 f1c;
};

static inline A16 MakeA16(u16 x, u16 y) {
    A16 r;
    r.a = x;
    r.b = y;
    return r;
}

/* moves the displayed value toward the target by 2.0 per frame */
static inline void Approach(Obj *p) {
    if (p->disp < p->target) {
        p->disp += Fx32(0x2000);
        if (p->disp > p->target) {
            p->disp = p->target;
        }
        p->flags |= 1;
    } else if (p->disp > p->target) {
        p->disp -= Fx32(0x2000);
        if (p->disp < p->target) {
            p->disp = p->target;
        }
        p->flags |= 1;
    }
}

extern "C" {
extern S16 data_0211f4f4;
extern GameState *gState;
extern s8 data_0211f4f8[];
void Text_SetLayer(S16);
void Text_SetFont(s32, s32, s32);
void Bg_LoadFile(s32, u16, u16, s32, s32, s32, A16, B8, s32);
void Time_FormatClock(void *, u8 *, s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void Text_SetFirstNumber(s32);
u8 *Text_GetString(s32);
void CMoodMeter_Draw(Obj *);
void Bg_ScrollTo(s32, s32, s32, s32);

static inline void Label(Obj *p) {
    B8 b;

    b.a = 0;
    b.b = 0x16;
    b.c = 0x12;
    b.d = 2;
    Bg_LoadFile(2, p->x4, p->x6, p->fa << 4, 0, 0, MakeA16(0, p->f9), b, 0x105);
}

/* Draws the bottom bar of the screen: time, money (State+0x2F68), "Sanity:" label (0x975) and meter, then closes
 * the message banner when its timer ends. */
void CHudDisplay_Update(Obj *self) {
    u8 clockText[44];

    Text_SetLayer(data_0211f4f4);
    Text_SetFont(0, 4, -1);
    self->fa = 0;
    Label(self);
    Time_FormatClock(gState->date, clockText, 0x1e);
    Text_DrawLine(0x31, 0x3c, 0xb4, clockText, 2);
    Text_SetFirstNumber(gState->money);
    Text_DrawLine(0x41, 0x66, 0xb4, Text_GetString(0x1c), 2);
    Text_DrawLine(0x4d, 0x8e, 0xb4, Text_GetString(0x975), 2);
    self->fa = data_0211f4f8[gState->unk_2174];
    Approach(self);
    if (self->flags & 1) {
        CMoodMeter_Draw(self);
        self->flags &= ~1;
    }
    if (self->timer-- > 0) {
        return;
    }
    if (self->f1c == 0) {
        return;
    }
    Bg_ScrollTo(1, -0x380000, 0x400000, 0x3c);
    self->f1c = 0;
}
}
