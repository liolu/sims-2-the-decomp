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

struct V {
    virtual s32 Test();
};

struct World {
    u8 pad[0x4670];
    V *objs[4];
};

struct Obj {
    u8 pad0[0x38];
    Ent *a;
    u8 pad3c[0x98];
    Ent *ents[3];
    s32 idx;
};

struct Anim {
    s32 a, b;
};

extern "C" {
extern World *gState;
extern Anim gActionButtonImages[];
void CActorSprite_SetResource(Ent *, Anim *);

/* While a tool is dragged, lights up the use button when the icon is within 16 pixels and the tool is usable. */
void GPMenu_CTabPockets_DragTool(Obj *self) {
    Ent *button = self->a;
    Ent *icon   = self->ents[self->idx];
    Vec2 delta  = icon->pos - button->pos;
    if (gState->objs[self->idx]->Test() && delta.LenSq() <= Fx32(0x100000)) {
        if (button->on != 1) {
            button->state = 2;
            CActorSprite_SetResource(button, &gActionButtonImages[button->id * 2 + 3]);
            button->on = 1;
        }
    } else {
        if (button->on != 0) {
            button->state = 1;
            CActorSprite_SetResource(button, &gActionButtonImages[button->id * 2 + 2]);
            button->on = 0;
        }
    }
}
}
