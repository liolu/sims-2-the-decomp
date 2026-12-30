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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

extern "C" s32 FX_Atan2(s32, s32);
static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
}

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Fx32 AngY() const {
        return Atan2(x, z);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u8 pad0c[0x78 - 0xc];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0xe0 - 0x90];
    u8 queue[0x1fe - 0xe0];
    u16 anim;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct World {
    u8 pad0[0xf8];
    Ent *player;
};

struct Sim {
    u8 pad0[0x10];
    s32 state;
    u8 pad14[0x2c - 0x14];
};

struct Glob {
    u32 flags;
    u8 pad4[0x21e4 - 4];
    Sim sims[57];
};

struct WanderEvt {
    u8 pad0[0x24];
    u8 f24;
    u8 f25;
    u8 f26;
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x28 - 8];
    s8 val;
    u8 pad29[0x3d - 0x29];
    s8 timer;
    u8 pad3e[0x44 - 0x3e];
    Ent *other;
};

extern "C" {
extern World *gWorld;
extern Glob *gState;
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
extern Fx32 gAngle180Deg;
extern const Fx32 gAngle5Deg;
Ent *World_FindNearestActor(World *, Ent *, s32, s32, Fx32, s32, s32);
s32 Random_GetRange(s32, s32);
void CGoonController_StartHarassNpc(Act *, Ent *);
s32 CControllerManager_HasController(void *, s32, Act *);
void CRandomWalkControllerParams_Ctor(WanderEvt *);
void Actor_AddController(Ent *, s32, void *, Act *);
void ControllerParams_Dtor(void *);
Fx32 Vec3_LengthSq(const Vec3 &);
void CGoonController_CatchPlayer(Act *);
s32 CGoonController_GetGoonType(Act *);
void CGoonController_StartEscape(Act *);
void CGoonController_ShootLaserAtPlayer(Act *);
s32 CGoonController_AddAlert(Act *, s8, s32);
void CGoonController_ChaseOrFleePlayer(Act *);
}

static inline Fx32 Wrap(Fx32 a) {
    while (a.v < gAngleZero.v) {
        a.v += gAngle360Deg.v;
    }
    while (a.v > gAngle360Deg.v) {
        a.v -= gAngle360Deg.v;
    }
    return a;
}

static inline void Wander(Act *o) {
    WanderEvt evt;
    CRandomWalkControllerParams_Ctor(&evt);
    evt.f24 = 0;
    Actor_AddController(o->ent, 10, &evt, o);
    ControllerParams_Dtor(&evt);
}

/* Patrol: sometimes attacks a nearby NPC, captures the player within 15.0, and raises the alert when the player is
 * seen in front or runs nearby. */
extern "C" void CGoonController_UpdatePatrol(Act *self) {
    if (self->timer > 0) {
        self->timer--;
    }
    self->other = 0;
    Ent *e      = World_FindNearestActor(gWorld, self->ent, 2, -1, Fx32(0x15f9000), -1, 1);
    if (e != 0) {
        s32 npcState = gState->sims[e->id].state;
        if (npcState == 3 || npcState == 5 || npcState == 0 || npcState == 10 || npcState == 1) {
            if (Random_GetRange(0, 1000) <= 5 && self->val < 10 && self->timer <= 0) {
                CGoonController_StartHarassNpc(self, e);
                self->timer = 100;
                return;
            }
        }
    }
    if (!CControllerManager_HasController(self->ent->queue, 10, self)) {
        Wander(self);
    }
    Vec3 toPlayer = self->ent->GetPos() - gWorld->player->GetPos();
    if (Vec3_LengthSq(toPlayer) <= Fx32(0xe1000) && !CControllerManager_HasController(gWorld->player->queue, 0x21, self)) {
        if (!(gState->flags & 0x20)) {
            CGoonController_CatchPlayer(self);
        } else if (CGoonController_GetGoonType(self) != 1 && CGoonController_GetGoonType(self) != 5) {
            CGoonController_StartEscape(self);
        } else {
            CGoonController_ShootLaserAtPlayer(self);
        }
        return;
    }
    self->val--;
    if (self->val <= 0) {
        self->val = 0;
    }
    if (Vec3_LengthSq(toPlayer) <= Fx32(0x9c4000)) {
        Fx32 angle = toPlayer.AngY();
        angle.v += gAngle180Deg.v;
        Fx32 facing = self->ent->rot.y;
        angle       = Wrap(angle);
        facing      = Wrap(facing);
        if (facing - angle < gAngle5Deg * Fx32(0x3000) && facing - angle > -gAngle5Deg * Fx32(0x3000)) {
            if (CGoonController_AddAlert(self, 10, 1)) {
                return;
            }
        }
    }
    if (gWorld->player->anim == 0x3f || gWorld->player->anim == 0x42) {
        if (Vec3_LengthSq(toPlayer) <= Fx32(0x7e9000)) {
            if (CGoonController_AddAlert(self, 2, 1)) {
                return;
            }
        }
    }
    CGoonController_ChaseOrFleePlayer(self);
}
