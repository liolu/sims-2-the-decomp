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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Ent {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[4];
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct World {
    u8 pad0[0xf8];
    Ent *player;
};

/* run event: built by CWaypointControllerParams_Ctor */
struct RunEvt {
    u8 pad0[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 radius;
    Fx32 speed;
    u16 anim;
    u8 pad2e[6];
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x28 - 8];
    s8 val;
    u8 pad29[3];
    u8 moved;
    u8 pad2d[3];
    Vec3 last;
};

extern "C" {
extern World *gWorld;
extern u32 *gState;
Fx32 Vec3_LengthSq(const Vec3 &);
s32 CControllerManager_HasController(void *, s32, Act *);
void CControllerManager_KillChildren(void *, Act *);
void *CWaypointControllerParams_Ctor(RunEvt *);
void Actor_AddController(Ent *, s32, void *, Act *);
void ControllerParams_Dtor(void *);
s32 CGoonController_GetGoonType(Act *);
void CGoonController_StartEscape(Act *);
}

/* Depending on the alert level (+0x28), walks toward the player from 9 and runs from 19; if the player wears the
 * rat costume, flees the opposite way, except robots. */
extern "C" void CGoonController_ChaseOrFleePlayer(Act *self) {
    if (Vec3_LengthSq(gWorld->player->GetPos() - self->last) >= Fx32(0x271000)) {
        if (Vec3_LengthSq(gWorld->player->GetPos() - self->ent->GetPos()) <= Fx32(0x9c4000)) {
            if (CControllerManager_HasController(self->ent->queue, 0x1b, self)) {
                self->moved = 1;
            }
        }
    }
    if (!(*gState & 0x20)) {
        if (self->val >= 0x13 || (self->moved && self->val >= 9)) {
            if (CControllerManager_HasController(self->ent->queue, 0x1b, self) && !self->moved) {
                return;
            }
            CControllerManager_KillChildren(self->ent->queue, self);
            RunEvt runParams;
            CWaypointControllerParams_Ctor(&runParams);
            runParams.anim = 0x3f;
            runParams.speed *= Fx32(0x2000);
            runParams.pos.Copy(gWorld->player->GetPos());
            runParams.radius = Fx32(0x5000);
            Actor_AddController(self->ent, 0x1b, &runParams, self);
            self->last.Copy(runParams.pos);
            self->moved = 0;
            ControllerParams_Dtor(&runParams);
        } else if (self->val >= 9 || self->moved) {
            if (CControllerManager_HasController(self->ent->queue, 0x1b, self) && !self->moved) {
                return;
            }
            CControllerManager_KillChildren(self->ent->queue, self);
            RunEvt runParams;
            CWaypointControllerParams_Ctor(&runParams);
            runParams.anim = 3;
            runParams.pos.Copy(gWorld->player->GetPos());
            runParams.radius = Fx32(0x5000);
            Actor_AddController(self->ent, 0x1b, &runParams, self);
            self->last.Copy(runParams.pos);
            self->moved = 0;
            ControllerParams_Dtor(&runParams);
        }
    } else {
        if (self->val >= 0x13 && CGoonController_GetGoonType(self) != 1 && CGoonController_GetGoonType(self) != 5) {
            CGoonController_StartEscape(self);
        } else if (self->val >= 9 && !CControllerManager_HasController(self->ent->queue, 0x1b, self)) {
            CControllerManager_KillChildren(self->ent->queue, self);
            RunEvt runParams;
            CWaypointControllerParams_Ctor(&runParams);
            runParams.speed *= Fx32(0x2000);
            runParams.anim   = 0x3f;
            Vec3 d           = gWorld->player->GetPos() - self->ent->GetPos();
            runParams.pos    = self->ent->GetPos() - d;
            runParams.radius = Fx32(0x5000);
            if (CGoonController_GetGoonType(self) == 1 || CGoonController_GetGoonType(self) == 5) {
                runParams.pos.Copy(gWorld->player->GetPos());
            }
            Actor_AddController(self->ent, 0x1b, &runParams, self);
            self->last.Copy(runParams.pos);
            self->moved = 0;
            ControllerParams_Dtor(&runParams);
        }
    }
}
