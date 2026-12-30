/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" -pragma "opt_common_subs off" */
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
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 a, s32 b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x.v = b.x.v;
        y   = b.y;
        return *this;
    }
};

struct Spr {
    u8 pad[0x14];
    s32 flags;
    u8 pad2[0x50 - 0x18];
    Vec2 pos;
};

struct Obj {
    u8 pad[0x10];
    Spr *a[5];
    Spr *b[5];
};

static inline void SetPrio(Spr *s, s32 n) {
    s->flags = (s->flags & ~0xF000) | ((n & 15) << 12);
}

extern "C" {
u8 *Mem_New(s32 a, s32 b, s32 c);
Spr *CActorSprite_CtorAlloc(u8 *p, u16 i);
void CActorSprite_SetResource(Spr *p, s32 v);
void CActorSprite_SetFrame(Spr *p, u8 v);
extern s32 data_ov014_0214b5b8[];
extern u8 *gState;

/* Opens the skills page: creates 5 icons and 5 gauges whose frame follows the level read from gState +0x5B to
 * +0x5F. */
void CScreenSkills_Open(Obj *self) {
    s32 i;
    s32 iconY;
    s32 gaugeY;
    Spr *sprite;
    s32 n;

    i      = 0;
    iconY  = 0x16;
    gaugeY = 0x24;
    do {
        u8 *m = Mem_New(0x74, 0, 4);
        if (m != NULL) {
            sprite = CActorSprite_CtorAlloc(m, (u16) i);
        } else {
            sprite = (Spr *) m;
        }
        self->a[i] = sprite;
        n          = i + 1;
        SetPrio(self->a[i], n);
        self->a[i]->pos = Vec2(0x14000, iconY << 12);
        CActorSprite_SetResource(self->a[i], data_ov014_0214b5b8[i]);
        m = Mem_New(0x74, 0, 4);
        if (m != NULL) {
            sprite = CActorSprite_CtorAlloc(m, (u16) i);
        } else {
            sprite = (Spr *) m;
        }
        self->b[i] = sprite;
        SetPrio(self->b[i], n);
        self->b[i]->pos = Vec2(0x35000, gaugeY << 12);
        CActorSprite_SetResource(self->b[i], data_ov014_0214b5b8[(u32) (i + 5)]);
        CActorSprite_SetFrame(self->b[i], gState[i + 0x5b]);
        iconY += 32;
        gaugeY += 32;
        i++;
    } while (i < 5);
}
}
