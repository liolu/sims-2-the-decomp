/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &ax, const Fx32 &ay) :
        x(ax),
        y(ay) {}
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Fx32 LenSq() const {
        return x * x + y * y;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Ent {
    u8 pad0[0xA];
    u16 id;
    u8 padC[8];
    u32 lo : 12;
    u32 state : 4;
    u32 hi : 16;
    u8 pad18[0x38];
    Vec2 pos;
    u8 pad58[0x3C];
    u8 on;
};

struct Need {
    virtual void f0();
    virtual void f1();
    virtual s32 Test();
    s32 f4;
    s32 f8;
};

struct Info {
    u8 pad0[0x10];
    s16 f10;
};

struct Obj {
    u8 pad0[0x18];
    Ent *icons[6];
    u8 pad30[8];
    Ent *a;
    Ent *b;
    Need *f40[6];
    Info *f58[6];
    u8 pad70[4];
    s32 sel;
};

struct Anim {
    s32 a, b;
};

extern "C" {
extern Anim gActionButtonImages[];
void CActorSprite_SetResource(Ent *, Anim *);

/* While a pocket item is dragged, lights up the use button or the discard button if it is within 16 pixels and
 * allowed. */
void GPMenu_CTabPockets_DragItem(Obj *self) {
    Ent *useButton = self->a;
    Ent *icon      = self->icons[self->sel];
    Vec2 delta     = icon->pos - useButton->pos;
    if (self->f40[self->sel]->Test() && delta.LenSq() <= Fx32(0x100000)) {
        if (useButton->on != 1) {
            useButton->state = 2;
            CActorSprite_SetResource(useButton, &gActionButtonImages[useButton->id * 2 + 3]);
            useButton->on = 1;
        }
    } else {
        if (useButton->on != 0) {
            useButton->state = 1;
            CActorSprite_SetResource(useButton, &gActionButtonImages[useButton->id * 2 + 2]);
            useButton->on = 0;
        }
    }
    Ent *discardButton = self->b;
    delta              = icon->pos - discardButton->pos;
    if (self->f40[self->sel]->f8 != -1 && self->f58[self->sel]->f10 != -1 && delta.LenSq() <= Fx32(0x100000)) {
        if (discardButton->on != 1) {
            discardButton->state = 2;
            CActorSprite_SetResource(discardButton, &gActionButtonImages[discardButton->id * 2 + 3]);
            discardButton->on = 1;
        }
    } else {
        if (discardButton->on != 0) {
            discardButton->state = 1;
            CActorSprite_SetResource(discardButton, &gActionButtonImages[discardButton->id * 2 + 2]);
            discardButton->on = 0;
        }
    }
}
}
