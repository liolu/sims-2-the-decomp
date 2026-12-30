/* compiler: 1.2/sp2p3 */
#include "game.h"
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
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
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
    virtual void Fire();
};

struct World {
    u8 pad[0x4678];
    V *objs[4];
};

struct Flags {
    u32 f0;
    u32 f4;
};

struct Obj {
    u8 pad0[0x34];
    Flags *flags;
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
extern GameWorld *gWorld;
extern Vec2 data_0213dfc0[];
extern Anim gActionButtonImages[];
void CActorSprite_SetResource(Ent *, Anim *);
u16 CControllerManager_GetTopType(void *);

/* Tool dropped: if the use button is within 16 pixels and the player is free, fires the tool, then puts the icon
 * back in place. */
void GPMenu_CTabPockets_ReleaseTool(Obj *self) {
    Ent *icon   = self->ents[self->idx];
    Ent *button = self->a;
    Vec2 delta  = icon->pos - button->pos;
    s32 canUse;
    if (gState->objs[self->idx]->Test()) {
        if (delta.LenSq() <= Fx32(0x100000) && CControllerManager_GetTopType(((u8 *) gWorld->player) + 0xE0) == 7) {
            gState->objs[self->idx]->Fire();
        }
    }
    icon->pos = data_0213dfc0[self->idx];
    canUse    = gState->objs[self->idx]->Test();
    if (canUse != button->on) {
        button->state = canUse + 1;
        CActorSprite_SetResource(button, &gActionButtonImages[canUse + (button->id * 2 + 2)]);
        button->on = canUse;
    }
    self->flags->f4 |= 1;
}
}
