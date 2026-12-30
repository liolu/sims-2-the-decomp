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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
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

/* walk event: built by CMoveToControllerParams_Ctor */
struct WalkEvt {
    u8 pad0[0x10];
    Vec3 pos;
    Fx32 f1c;
    Fx32 f20;
    u8 pad24[2];
    u8 f26;
    u8 f27;
    u16 anim;
    u8 f2a;
};

/* idle event: built by CIdleControllerParams_Ctor */
struct IdleEvt {
    u8 pad0[0x10];
    u8 f10;
    u8 f11;
    s32 f14;
    s32 f18;
};

struct Ent {
    u8 pad0[0x10];
    Vec3 f10;
    u8 pad1c[0x78 - 0x1c];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x14c - 0xe0];
    u8 f14c[0x1f8 - 0x14c];
    u16 f1f8 : 1;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x28 - 8];
    Ent *target;
    Fx32 radius;
};

extern "C" {
Fx32 Vec3_LengthSq(const Vec3 *);
s32 CControllerManager_HasController(void *, s32, Act *);
s32 CControllerManager_IsControllerActive(void *, s32, Act *);
void CControllerManager_KillByType(void *, s32, s32);
void *CMoveToControllerParams_Ctor(WalkEvt *);
void *CIdleControllerParams_Ctor(IdleEvt *);
void Actor_AddController(Ent *, s32, void *, Act *);
void ControllerParams_Dtor(void *);
void ModelAnim_Freeze(void *);
void ModelAnim_Stop(void *);
void Actor_PlayAnim(Ent *, s32, s32, s32, s32);
}

/* Keeps the actor near its target (+0x28): walks to it (controller 6) beyond distance +0x2C, otherwise goes idle
 * (controller 1). */
extern "C" void CFollowController_Update(Act *self) {
    Vec3 d    = self->ent->GetPos() - self->target->GetPos();
    Fx32 dist = Vec3_LengthSq(&d);
    if (dist < Fx32(0)) {
        dist *= Fx32(-0x1000);
    }
    if (dist >= self->radius * self->radius) {
        if (CControllerManager_HasController(self->ent->queue, 1, self)) {
            CControllerManager_KillByType(self->ent->queue, 1, 1);
        }
        if (CControllerManager_HasController(self->ent->queue, 6, self)) {
            if (CControllerManager_IsControllerActive(self->ent->queue, 6, self)) {
                return;
            }
            CControllerManager_KillByType(self->ent->queue, 6, 1);
            WalkEvt walk;
            CMoveToControllerParams_Ctor(&walk);
            walk.pos.Copy(self->target->GetPos());
            walk.f1c = self->radius;
            walk.f26 = 1;
            Actor_AddController(self->ent, 6, &walk, self);
            ControllerParams_Dtor(&walk);
        } else {
            WalkEvt walk;
            CMoveToControllerParams_Ctor(&walk);
            walk.pos.Copy(self->target->GetPos());
            walk.f1c = self->radius;
            walk.f26 = 1;
            Actor_AddController(self->ent, 6, &walk, self);
            ControllerParams_Dtor(&walk);
        }
    } else {
        if (!CControllerManager_HasController(self->ent->queue, 1, self)) {
            if (CControllerManager_HasController(self->ent->queue, 6, self)) {
                CControllerManager_KillByType(self->ent->queue, 6, 1);
            }
            if (self->ent->f1f8 != 1) {
                ModelAnim_Freeze(self->ent->f14c);
                ModelAnim_Stop(self->ent->f14c);
                Actor_PlayAnim(self->ent, 0, 0, 1, 0);
            }
            self->ent->f10 = Vec3(0, 0, 0);
            IdleEvt idle;
            CIdleControllerParams_Ctor(&idle);
            Actor_AddController(self->ent, 1, &idle, self);
            ControllerParams_Dtor(&idle);
        } else {
            if (CControllerManager_IsControllerActive(self->ent->queue, 1, self)) {
                return;
            }
            CControllerManager_KillByType(self->ent->queue, 1, 1);
            if (CControllerManager_HasController(self->ent->queue, 6, self)) {
                CControllerManager_KillByType(self->ent->queue, 6, 1);
            }
            if (self->ent->f1f8 != 1) {
                ModelAnim_Freeze(self->ent->f14c);
                ModelAnim_Stop(self->ent->f14c);
                Actor_PlayAnim(self->ent, 0, 0, 1, 0);
            }
            self->ent->f10 = Vec3(0, 0, 0);
            IdleEvt idle;
            CIdleControllerParams_Ctor(&idle);
            Actor_AddController(self->ent, 1, &idle, self);
            ControllerParams_Dtor(&idle);
        }
    }
}
