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
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x78 - 8];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[0x1f8 - 0xdd];
    u16 f1f8;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Act {
    u8 pad0[4];
    Ent *ent;
};

/* event 0x21: built by CMessageControllerParams_Ctor */
struct Evt21 {
    u8 base[0x10];
    Ent *src;
    u16 kind;
    Ent *target;
};

/* event 0x10: built by CGradualLookAtControllerParams_Ctor */
struct Evt10 {
    u8 base[0x10];
    u8 pad10[0x25 - 0x10];
    u8 f25;
    u8 pad26[2];
    Ent *target;
    Ent *src;
};

/* event 0x1b: built by CWaypointControllerParams_Ctor */
struct Evt1b {
    u8 base[0x10];
    Vec3 pos;
    Ent *f1c;
    Ent *f20;
    Fx32 dist;
    Fx32 speed;
    u16 anim;
    u8 f2e;
    u8 f2f;
    u8 pad30[4];
};

/* event 0x1e: built by CKillControllerParams_Ctor */
struct Evt1e {
    u8 base[0x10];
    Ent *target;
    u8 pad14[4];
};

/* event 0x22: built by CAttachObjectControllerParams_Ctor */
struct Evt22 {
    u8 base[0x10];
    u8 pad10[4];
    Ent *src;
    u8 pad18[8];
    Ent *target;
};

/* event 3: built by CAnimationControllerParams_Ctor */
struct Evt3 {
    u8 base[0x10];
    s32 sound;
    u8 pad14[0x30 - 0x14];
    u16 anim;
    u8 pad32;
    u8 f33;
    u8 pad34[8];
};

/* event 8: built by CWaitForControllerParams_Ctor */
struct Evt8 {
    u8 base[0x10];
    u8 pad10[0x1c - 0x10];
    u16 time;
    u8 pad1e[0x4c - 0x1e];
};

struct World;

extern "C" {
extern World *gWorld;
void *Mem_New(s32, s32, s32);
Ent *CActorObject_CtorFromId(void *, s32);
void Npc_PlaceAtSpawnPoint(Ent *, s32, s32);
void World_PlaceOnGround(World *, Ent *);
void CMessageControllerParams_Ctor(Evt21 *);
void CWaitForControllerParams_Ctor(Evt8 *);
void CGradualLookAtControllerParams_Ctor(Evt10 *);
void CWaypointControllerParams_Ctor(Evt1b *);
void CKillControllerParams_Ctor(Evt1e *);
void CAttachObjectControllerParams_Ctor(Evt22 *);
void CAnimationControllerParams_Ctor(Evt3 *);
void Actor_PushController(Ent *, s32, void *, Act *);
void Room_GetRandomSpawnPoint(Vec3 *);
s32 CGoonController_GetSound(Act *, s32);
void ControllerParams_Dtor(void *);

/* Escape of bandits 0x1C to 0x1F: creates a cart (object 0x11A), pushes it, climbs in and disappears with it. */
void CGoonController_EscapeWithCart(Act *self) {
    Evt21 msgParams;
    Evt10 lookParams;
    Evt1b walkParams;
    Evt1e killParams;
    Evt22 attachParams;
    Evt3 animParams;
    Evt8 waitParams;
    Ent *cart;

    cart = (Ent *) Mem_New(0x214, 3, 4);
    if (cart != 0) {
        cart = CActorObject_CtorFromId(cart, 0x11a);
    }
    cart->f1f8 &= ~0x40;
    cart->flags &= ~0x20000;
    cart->SetPos(self->ent->GetPos());
    Npc_PlaceAtSpawnPoint(cart, 0, -1);
    World_PlaceOnGround(gWorld, cart);
    self->ent->f1f8 &= ~0x40;
    self->ent->flags &= ~0x800000;
    CMessageControllerParams_Ctor(&msgParams);
    CWaitForControllerParams_Ctor(&waitParams);
    msgParams.src    = self->ent;
    msgParams.kind   = 0x27;
    msgParams.target = cart;
    Actor_PushController(cart, 0x21, &msgParams, 0);
    waitParams.time = 600;
    Actor_PushController(cart, 8, &waitParams, 0);
    CGradualLookAtControllerParams_Ctor(&lookParams);
    CWaypointControllerParams_Ctor(&walkParams);
    CKillControllerParams_Ctor(&killParams);
    CAttachObjectControllerParams_Ctor(&attachParams);
    CAnimationControllerParams_Ctor(&animParams);
    Actor_PushController(self->ent, 0x1e, &killParams, self);
    killParams.target = cart;
    Actor_PushController(self->ent, 0x1e, &killParams, self);
    walkParams.f20 = cart;
    walkParams.speed *= Fx32(0x6000);
    walkParams.anim = 3;
    walkParams.dist = Fx32(0xa000);
    Room_GetRandomSpawnPoint(&walkParams.pos);
    Actor_PushController(self->ent, 0x1b, &walkParams, self);
    attachParams.src    = self->ent;
    attachParams.target = cart;
    Actor_PushController(self->ent, 0x22, &attachParams, self);
    animParams.anim  = 0x7c;
    animParams.f33   = 1;
    animParams.sound = -1;
    Actor_PushController(self->ent, 3, &animParams, self);
    animParams.f33   = 0;
    animParams.anim  = 0x7b;
    animParams.sound = CGoonController_GetSound(self, 2);
    Actor_PushController(self->ent, 3, &animParams, self);
    lookParams.target = cart;
    lookParams.src    = self->ent;
    lookParams.f25    = 1;
    Actor_PushController(self->ent, 0x10, &lookParams, self);
    walkParams.f20 = 0;
    walkParams.f1c = cart;
    walkParams.f2f = 1;
    walkParams.f2e = 1;
    walkParams.speed *= Fx32(0x400);
    walkParams.anim = 0x3f;
    walkParams.dist = Fx32(0x4000);
    Actor_PushController(self->ent, 0x1b, &walkParams, self);
    walkParams.f2f  = 0;
    walkParams.f2e  = 0;
    walkParams.dist = Fx32(0xf000);
    walkParams.f20  = cart;
    walkParams.speed *= Fx32(0x6000);
    walkParams.anim = 3;
    walkParams.f1c  = self->ent;
    Actor_PushController(self->ent, 0x1b, &walkParams, self);
    animParams.anim  = 0x7a;
    animParams.f33   = 1;
    animParams.sound = -1;
    Actor_PushController(self->ent, 3, &animParams, self);
    animParams.f33   = 0;
    animParams.sound = CGoonController_GetSound(self, 3);
    animParams.anim  = 0x79;
    Actor_PushController(self->ent, 3, &animParams, self);
    ControllerParams_Dtor(&animParams);
    ControllerParams_Dtor(&attachParams);
    ControllerParams_Dtor(&killParams);
    ControllerParams_Dtor(&walkParams);
    ControllerParams_Dtor(&lookParams);
    ControllerParams_Dtor(&waitParams);
    ControllerParams_Dtor(&msgParams);
}
}
