/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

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
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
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
        return Vec3(x.v - b.x.v, (y - b.y).v, (z - b.z).v);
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
    u8 pad8[0xa - 8];
    u16 id;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[3];
    u8 queue[4];

    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
};

/* animation event: built by CAnimationControllerParams_Ctor */
struct AnimEvt {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x20 - 0x14];
    Ent *target;
    u8 pad24[0x2c - 0x24];
    Fx32 speed;
    u16 anim;
    u8 pad32[0x3c - 0x32];
};

/* attach event: built by CBlurControllerParams_Ctor */
struct AttachEvt {
    u8 pad0[0x10];
    Ent *target;
    Vec3 ofs;
    Fx32 f20;
};

/* built by CKillControllerParams_Ctor */
struct LinkEvt {
    u8 pad0[0x10];
    Ent *target;
    u8 f14;
};

/* built by CActorFlagControllerParams_Ctor */
struct HoldEvt {
    u8 pad0[0x10];
    Ent *target;
    s32 f14;
    u8 f18;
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

struct Game {
    u8 pad0[0xf8];
    Ent *active;
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x48 - 8];
    s16 delay;
};

extern "C" {
extern Game *gWorld;
s32 CControllerManager_IsControllerActive(void *, s32, s32);
s32 CControllerManager_HasController(void *, s32, s32);
void CControllerManager_KillChildren(void *, Act *);
void *CAnimationControllerParams_Ctor(AnimEvt *);
void *CBlurControllerParams_Ctor(AttachEvt *);
void *CKillControllerParams_Ctor(LinkEvt *);
void *CActorFlagControllerParams_Ctor(HoldEvt *);
void *CMoveToControllerParams_Ctor(WalkEvt *);
void ControllerParams_Dtor(void *);
s32 CGoonController_GetSound(Act *, s32);
void Actor_PushController(Ent *, s32, void *, Act *);
void Actor_AddController(Ent *, s32, void *, Act *);
Ent *Mem_New(s32, s32, s32);
Ent *CActorObject_CtorFromId(Ent *, s32);
void Actor_FaceActor(Ent *, Ent *, s32);
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

/* Laser shot at the player: creates the beam (object 0x124) and the impact (0x125), plays 0xB9, sets a 150-frame
 * delay and probably lowers a player gauge. */
extern "C" void CGoonController_ShootLaserAtPlayer(Act *self) {
    if (!CControllerManager_IsControllerActive(gWorld->active->queue, 7, 0) &&
        !CControllerManager_IsControllerActive(gWorld->active->queue, 0x32, 0)) {
        return;
    }
    if (CControllerManager_HasController(gWorld->active->queue, 8, 0)) {
        return;
    }
    if (self->delay != 0) {
        return;
    }
    CControllerManager_KillChildren(self->ent->queue, self);
    self->delay = 0x96;

    AnimEvt animParams;
    CAnimationControllerParams_Ctor(&animParams);
    animParams.anim = 0xb9;
    animParams.f10  = CGoonController_GetSound(self, 4);
    Actor_PushController(self->ent, 3, &animParams, self);

    Ent *a = Mem_New(0x214, 0, 4);
    if (a != 0) {
        a = CActorObject_CtorFromId(a, 0x125);
    }
    AttachEvt blurParams;
    CBlurControllerParams_Ctor(&blurParams);
    blurParams.f20    = Fx32(0x4000);
    blurParams.ofs    = Vec3(0, 0x8000, 0);
    blurParams.target = gWorld->active;
    Actor_AddController(a, 0x45, &blurParams, 0);
    a->flags &= ~1;

    Ent *beam = Mem_New(0x214, 0, 4);
    if (beam != 0) {
        beam = CActorObject_CtorFromId(beam, 0x124);
    }
    Move(beam, self->ent->GetPos());
    beam->flags &= ~4;
    beam->flags &= ~0x20000;

    LinkEvt killParams;
    CKillControllerParams_Ctor(&killParams);
    Actor_AddController(beam, 0x1e, &killParams, 0);
    killParams.target = a;
    Actor_PushController(beam, 0x1e, &killParams, 0);
    animParams.anim   = 0xc0;
    animParams.f10    = 0x117;
    animParams.target = a;
    Actor_PushController(beam, 3, &animParams, 0);

    HoldEvt flagParams;
    CActorFlagControllerParams_Ctor(&flagParams);
    flagParams.target = a;
    flagParams.f14    = 1;
    flagParams.f18    = 1;
    Actor_PushController(beam, 0x36, &flagParams, 0);
    flagParams.target = beam;
    flagParams.f18    = 0;
    Actor_PushController(beam, 0x36, &flagParams, 0);

    WalkEvt moveParams;
    CMoveToControllerParams_Ctor(&moveParams);
    moveParams.f20  = Fx32(0x1000);
    moveParams.f1c  = Fx32(0x2000);
    moveParams.f27  = 0;
    moveParams.pos  = gWorld->active->GetPos() - Vec3(0, 0x3000, 0);
    moveParams.anim = 0xba;
    Actor_PushController(beam, 6, &moveParams, 0);

    Actor_FaceActor(self->ent, gWorld->active, 0);
    Actor_FaceActor(gWorld->active, self->ent, 0);

    Fx32 d(-0xf000);
    if (self->ent->id == 0x28) {
        d = Fx32(-0x2d000);
    }
    animParams.target = gWorld->active;
    animParams.anim   = 0x13;
    animParams.f10    = -1;
    animParams.speed  = d / Fx32(0x28000);
    Actor_PushController(gWorld->active, 3, &animParams, 0);
    Actor_PushController(gWorld->active, 3, &animParams, 0);
    Actor_PushController(gWorld->active, 3, &animParams, 0);
    Actor_PushController(gWorld->active, 3, &animParams, 0);
    ControllerParams_Dtor(&moveParams);
    ControllerParams_Dtor(&flagParams);
    ControllerParams_Dtor(&killParams);
    ControllerParams_Dtor(&blurParams);
    ControllerParams_Dtor(&animParams);
}
