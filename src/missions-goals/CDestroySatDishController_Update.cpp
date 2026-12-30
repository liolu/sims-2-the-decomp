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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        *this = b;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x.v += b.x.v;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 &operator-=(const Vec3 &b) {
        x.v -= b.x.v;
        y -= b.y;
        z -= b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0x90 - 0x84];
    Vec3 scale;
    u8 pad9c[0xdc - 0x9c];
    u8 dirty;
    u8 paddd[0x14c - 0xdd];
    u8 f14c[4];

    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    void SetScale(const Vec3 &s) {
        if (s != scale) {
            scale = s;
            dirty = 1;
        }
    }
};

static inline void Scale(Actor *a, const Vec3 &s) {
    a->SetScale(s);
}

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x13 - 8];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Actor *target;
    u8 state;
};

struct World {
    u8 pad[0xf8];
    s32 player;
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x10];
    Actor *target;
    u8 pad24[0xc];
    u16 anim;
    u8 pad32;
    u8 loop;
    u8 pad34[2];
    u8 f36;
    u8 pad37[5];
};

struct Msg21 {
    u8 base[0x10];
    Actor *target;
    u16 kind;
    u8 pad16[6];
};

struct Msg22 {
    u8 base[0x10];
    u16 kind;
    u8 pad12[0x12];
};

struct Msg23 {
    u8 base[0x18];
};

struct Msg08 {
    u8 base[0x4c];
};

struct Msg10 {
    u8 base[0x10];
    u8 pad10[0x18];
    Actor *target;
    u8 pad2c[4];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 pad28[0xc];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 pad14[4];
    Vec3 pos;
    u8 pad24[4];
};

extern "C" {
extern void *gState;
extern World *gWorld;

void CAnimationControllerParams_Ctor(Msg03 *);
void CMessageControllerParams_Ctor(Msg21 *);
void CAttachObjectControllerParams_Ctor(Msg22 *);
void CAttachedObjAnimControllerParams_Ctor(Msg23 *);
void CWaitForControllerParams_Ctor(Msg08 *);
void CGradualLookAtControllerParams_Ctor(Msg10 *);
void CWaypointControllerParams_Ctor(Msg1b *);
void CSFXControllerParams_Ctor(Msg2d *);
void ModelAnim_Freeze(void *);
void ModelAnim_Stop(void *);
void Actor_PushController(Actor *, s32, void *, s32);
void State_SetFlag(void *, s32, s32);
void State_SetInputLock(s32, s32, s32);
void ControllerParams_Dtor(void *);

/* Growth potion scene: the player drinks (object 0x106), grows to 2.0, goes to the dish (+0x28) and destroys it,
 * shrinks back, then sets State flag 0x2D. */
void CDestroySatDishController_Update(Obj *self) {
    Msg03 anim;
    Msg21 m21;
    Msg22 snd;
    Msg23 m23;
    Msg08 m08;
    Msg10 face;
    Msg1b move;
    Msg2d talk;

    CAnimationControllerParams_Ctor(&anim);
    CMessageControllerParams_Ctor(&m21);
    CAttachObjectControllerParams_Ctor(&snd);
    CAttachedObjAnimControllerParams_Ctor(&m23);
    CWaitForControllerParams_Ctor(&m08);
    CGradualLookAtControllerParams_Ctor(&face);
    CWaypointControllerParams_Ctor(&move);
    CSFXControllerParams_Ctor(&talk);
    switch (self->state) {
        case 0:
            self->state++;
            ModelAnim_Freeze(self->owner->f14c);
            ModelAnim_Stop(self->owner->f14c);
            anim.anim = 0x57;
            anim.loop = 1;
            Actor_PushController(self->owner, 3, &anim, 0);
            talk.pos  = self->owner->GetPos();
            talk.kind = 6;
            Actor_PushController(self->owner, 0x2d, &talk, 0);
            snd.kind = 0x14b;
            Actor_PushController(self->owner, 0x22, &snd, 0);
            anim.loop = 0;
            anim.anim = 0x53;
            Actor_PushController(self->owner, 3, &anim, 0);
            snd.kind = 0x106;
            Actor_PushController(self->owner, 0x22, &snd, 0);
            break;
        case 1: {
            Vec3 s = self->owner->GetScale();
            s += Vec3(0x88, 0x88, 0x88);
            Scale(self->owner, s);
            if (s.x >= Fx32(0x2000)) {
                self->state++;
                anim.anim = 0x57;
                anim.loop = 1;
                Actor_PushController(self->owner, 3, &anim, 0);
                talk.pos  = self->owner->GetPos();
                talk.kind = 7;
                Actor_PushController(self->owner, 0x2d, &talk, 0);
                m21.target = self->owner;
                m21.kind   = 0x3a;
                Actor_PushController(self->owner, 0x21, &m21, 0);
                anim.anim = 0x2a;
                anim.loop = 1;
                Actor_PushController(self->owner, 3, &anim, 0);
                anim.loop = 0;
                anim.anim = 0x58;
                Actor_PushController(self->owner, 3, &anim, 0);
                anim.anim   = 0x29;
                anim.target = self->target;
                anim.f36    = 1;
                Actor_PushController(self->owner, 3, &anim, 0);
                face.target = self->target;
                Actor_PushController(self->owner, 0x10, &face, 0);
                move.pos   = self->target->GetPos();
                move.speed = Fx32(0xc000);
                Actor_PushController(self->owner, 0x1b, &move, 0);
            }
            break;
        }
        case 2: {
            Vec3 s = self->owner->GetScale();
            s -= Vec3(0x88, 0x88, 0x88);
            Scale(self->owner, s);
            if (s.x <= Fx32(0x1000)) {
                State_SetFlag(gState, 0x2d, 1);
                State_SetInputLock(gWorld->player, 0, 0);
                self->done = 1;
            }
            break;
        }
    }
    ControllerParams_Dtor(&talk);
    ControllerParams_Dtor(&move);
    ControllerParams_Dtor(&face);
    ControllerParams_Dtor(&m08);
    ControllerParams_Dtor(&m23);
    ControllerParams_Dtor(&snd);
    ControllerParams_Dtor(&m21);
    ControllerParams_Dtor(&anim);
}
}
