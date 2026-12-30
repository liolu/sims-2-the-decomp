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
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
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
    Vec3(const Vec3 &b) {
        Copy(b);
    }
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

struct Box {
    s32 v[6];
};

/* sweep result: t == 2.0 means nothing was hit */
struct Hit {
    s32 f0;
    s32 f4;
    Fx32 t;
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 kind;
    u8 pade[2];
    Vec3 f10;
    u8 pad1c[0x78 - 0x1c];
    Vec3 pos;
    u8 pad84[0xe0 - 0x84];
    u8 queue[0x48];
    u8 f128[4];
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Slot {
    u8 pad0[0x24];
    s32 f24;
    u8 flags;
    u8 pad29[3];
};

struct Game {
    u8 pad0[0x21e4];
    Slot slots[57];
    u8 pad2ba8[0x41f8 - 0x2ba8];
    u8 f41f8[4];
};

struct Room {
    u8 pad0[0x38];
    void *grid;
};

struct World {
    u8 pad0[0xfc];
    Room *room;
};

/* idle event: built by CIdleControllerParams_Ctor */
struct IdleEvt {
    u8 pad0[0x10];
    u8 f10;
    u8 f11;
    s32 f14;
    s32 f18;
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x13 - 8];
    u8 f13;
    u8 pad14[0x3c - 0x14];
    u8 f3c;
    u8 f3d;
    u8 pad3e[0x4c - 0x3e];
    s32 timer;
    u8 pad50[4];
    Vec3 last;
    Ent *near;
};

extern "C" {
extern Game *gState;
extern World *gWorld;
s32 CControllerManager_HasController(void *, s32, s32);
s32 Hotel_IsStatueOfferingActive(void *);
s32 State_GetFlag(Game *, s32);
Ent *World_FindNearestActor(World *, Ent *, s32, s32, Fx32, s32, s32);
s32 Random_GetRange(s32, s32);
void Box_FromCenter(Box *, const Vec3 &, const Vec3 &);
void Collision_SweepBox(void *, Box *, Vec3 *, Hit *);
void CControllerManager_SendMessage(void *, s32, Ent *, s32);
Fx32 Vec3_LengthSq(const Vec3 &);
void CControllerManager_KillChildren(void *, Act *);
s32 Random_GetUpTo(s32);
s32 CActor_GetBasicAnim(Ent *, s32);
void Actor_PlayAnim(Ent *, s32, s32, s32, s32);
void *CIdleControllerParams_Ctor(IdleEvt *);
void Actor_PushController(Ent *, s32, IdleEvt *, Act *);
void Actor_AddController(Ent *, s32, IdleEvt *, Act *);
void ControllerParams_Dtor(void *);
void CRandomWalkController_StartWalk(Act *);

/* Alternates random trips and pauses of 15 to 115 frames. Two nearby NPCs may start chatting (message 0x1E, about
 * one chance in 200). */
void CRandomWalkController_Update(Act *self) {
    if (CControllerManager_HasController(self->ent->queue, 0xc, 0) != 0 && Hotel_IsStatueOfferingActive(gState->f41f8) == 0 &&
        State_GetFlag(gState, 0x26) != 0 && gState->slots[13].f24 != 0) {
        self->f13 = 1;
    }
    self->near = World_FindNearestActor(gWorld, self->ent, -1, -1, 0x384000, -1, 1);
    if (self->near != 0 && self->near->kind == 2 && (gState->slots[self->near->id].flags & 1) == 0) {
        s32 canChat = 0;
        if (CControllerManager_HasController(self->near->queue, 0xc, 0) != 0 &&
            CControllerManager_HasController(self->ent->queue, 0xc, 0) != 0) {
            canChat = 1;
        } else if (CControllerManager_HasController(self->near->queue, 0x2a, 0) != 0 &&
                   CControllerManager_HasController(self->ent->queue, 0x2a, 0) != 0) {
            canChat = 1;
        } else if ((CControllerManager_HasController(self->near->queue, 0x2b, 0) != 0 ||
                    CControllerManager_HasController(self->ent->queue, 0x2b, 0) != 0) &&
                   (CControllerManager_HasController(self->near->queue, 0xc, 0) != 0 ||
                    CControllerManager_HasController(self->ent->queue, 0xc, 0) != 0)) {
            canChat = 1;
        }
        if (canChat != 0) {
            u16 roll = Random_GetRange(0, 200);
            if (roll == 0) {
                Vec3 p(self->ent->GetPos());
                Vec3 d = self->near->GetPos() - self->ent->GetPos();
                Box box;
                Hit hit;
                Box_FromCenter(&box, p, Vec3(0x2000, 0x5000, 0x2000));
                Collision_SweepBox(gWorld->room->grid, &box, &d, &hit);
                if (hit.t == Fx32(0x2000)) {
                    CControllerManager_SendMessage(self->ent->f128, 0x1e, self->near, 2);
                    CControllerManager_SendMessage(self->near->f128, 0x1e, self->ent, 2);
                    return;
                }
            }
        }
    }
    if (self->timer == -1) {
        Vec3 d = self->ent->GetPos() - self->last;
        if (Vec3_LengthSq(d) <= Fx32(0xf5)) {
            if (self->f3d != 0) {
                CControllerManager_KillChildren(self->ent->queue, self);
                self->timer = Random_GetUpTo(100) + 0xf;
                if (self->f3c != 0) {
                    Actor_PlayAnim(self->ent, CActor_GetBasicAnim(self->ent, 1), 0, 1, 0);
                } else {
                    Actor_PlayAnim(self->ent, 0, 0, 1, 0);
                }
                IdleEvt idle;
                CIdleControllerParams_Ctor(&idle);
                idle.f10 = self->f3c;
                if (self->ent->kind == 0xb && self->ent->id == 0x105) {
                    Actor_PushController(self->ent, 1, &idle, self);
                } else {
                    Actor_AddController(self->ent, 1, &idle, self);
                }
                self->ent->f10 = Vec3(0, 0, 0);
                ControllerParams_Dtor(&idle);
            } else {
                self->timer = 0;
            }
        }
        self->last.Copy(self->ent->GetPos());
    }
    if (self->timer > 0) {
        self->timer--;
    } else if (self->timer == 0) {
        CRandomWalkController_StartWalk(self);
        self->timer = -1;
    }
}
}
