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
    u8 pad0[4];
    s32 flags;
    u8 pad8[2];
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
    virtual void Use(s32 slot);
    s32 f4;
    s32 f8;
};

struct Info {
    u8 pad0[0x10];
    s16 f10;
};

struct V {
    virtual s32 Test();
    virtual void Fire();
};

struct World {
    u8 pad[0x4670];
    V *objs[4];
};

struct Obj {
    u8 pad0[0x18];
    Ent *icons[6];
    Ent *panel;
    u8 pad34[4];
    Ent *a;
    Ent *b;
    Need *f40[6];
    Info *f58[6];
    u8 pad70[4];
    s32 sel;
    u8 pad78[0x68];
    s32 idx;
};

struct Anim {
    s32 a, b;
};

extern "C" {
extern World *gState;
extern GameWorld *gWorld;
extern Vec2 data_0213e390[];
extern Anim gActionButtonImages[];
void CActorSprite_SetResource(Ent *, Anim *);
void Sound_Play(s32);
u16 CControllerManager_GetTopType(void *);
s32 GPMenu_IsToolOwned(V *);
void GPMenu_CTabPockets_DiscardItem(Obj *);

/* Pocket item dropped: near button 0 it is used (sound 0x175), near button 1 it is discarded (sound 0x164),
 * otherwise it goes back to its place. */
void GPMenu_CTabPockets_ReleaseItem(Obj *self) {
    Ent *t         = self->icons[self->sel];
    Ent *a         = self->a;
    Ent *b         = self->b;
    Vec2 toUse     = t->pos - a->pos;
    Vec2 toDiscard = t->pos - b->pos;
    if (self->f40[self->sel]->Test() && toUse.LenSq() <= Fx32(0x100000)) {
        Sound_Play(0x175);
        if (self->sel > -1) {
            if (CControllerManager_GetTopType(((u8 *) gWorld->player) + 0xE0) == 7) {
                self->f40[self->sel]->Use(self->sel);
            }
        } else {
            V *tool = gState->objs[self->idx];
            if (GPMenu_IsToolOwned(tool) && tool->Test() &&
                CControllerManager_GetTopType(((u8 *) gWorld->player) + 0xE0) == 7) {
                tool->Fire();
            }
        }
    } else if (self->f40[self->sel]->f8 != -1 && self->f58[self->sel]->f10 != -1 && toDiscard.LenSq() <= Fx32(0x100000)) {
        Sound_Play(0x164);
        t->pos = data_0213e390[t->id];
        GPMenu_CTabPockets_DiscardItem(self);
        return;
    }
    if (self->sel == -1) {
        return;
    }
    t->pos = data_0213e390[t->id];
    s32 r  = self->f40[self->sel]->Test();
    if (r != a->on) {
        a->state = r + 1;
        CActorSprite_SetResource(a, &gActionButtonImages[r + (a->id * 2 + 2)]);
        a->on = r;
    }
    s32 canDiscard = 0;
    if (self->f40[self->sel]->f8 != -1 && self->f58[self->sel]->f10 != -1) {
        canDiscard = 1;
    }
    if (canDiscard != b->on) {
        b->state = canDiscard + 1;
        CActorSprite_SetResource(b, &gActionButtonImages[canDiscard + (b->id * 2 + 2)]);
        b->on = canDiscard;
    }
    self->panel->flags |= 1;
}
}
