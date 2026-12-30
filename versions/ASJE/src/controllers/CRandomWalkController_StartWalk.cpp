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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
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
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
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
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Mtx44;

extern "C" {
void MTX_Identity44_(Mtx44 *);
void MTX_ScaleApply44(Mtx44 *, Mtx44 *, s32, s32, s32);
void Mtx_SetRotation(Mtx44 *, Vec3 *);
Vec3 Mtx_TransformPoint44(Mtx44 *, const Vec3 &);
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        MTX_Identity44_(this);
    }
    void Scale(const Vec3 &s) {
        MTX_ScaleApply44(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Vec3 *r) {
        Mtx_SetRotation(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 kind;
    u8 pade[0x78 - 0xe];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;
    u8 paddd[3];
    u8 queue[4];

    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    Mtx44 *GetMtx() {
        if (dirty == 1) {
            dirty = 0;
            mtx.Identity();
            mtx.Scale(GetScale());
            mtx.Rotate(&rot);
            mtx.SetTrans(GetPos());
        }
        return &mtx;
    }
    void SetRotY(Fx32 y) {
        Vec3 r(rot.x, y, rot.z);
        if (r == rot) {
            return;
        }
        rot.Copy(r);
        dirty = 1;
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

/* look event: built by CGradualLookAtControllerParams_Ctor */
struct LookEvt {
    u8 pad0[0x10];
    Vec3 pos;
    u8 pad1c[0x30 - 0x1c];
};

struct Game {
    u8 pad0[0xf8];
    Ent *active;
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x28 - 8];
    Vec3 dest;
    Fx32 f34;
    Fx32 f38;
    u8 f3c;
    u8 f3d;
};

extern "C" {
extern Game *gWorld;
s32 Random_GetRange(s32, s32);
s32 CControllerManager_HasController(void *, s32, Act *);
void CControllerManager_KillByType(void *, s32, s32);
void *CMoveToControllerParams_Ctor(WalkEvt *);
void *CGradualLookAtControllerParams_Ctor(LookEvt *);
void Actor_PushController(Ent *, s32, WalkEvt *, Act *);
void Actor_AddController(Ent *, s32, WalkEvt *, Act *);
void ControllerParams_Dtor(void *);
}

static inline Fx32 FromInt(s32 i) {
    return Fx32(i << 12);
}

/* Draws a random direction and distance around the actor, then adds a CMoveToController (type 6) toward that
 * point. */
extern "C" void CRandomWalkController_StartWalk(Act *self) {
    Fx32 offsetX   = FromInt(Random_GetRange(-100, 100)) * Fx32(0xcc);
    Fx32 offsetZ   = FromInt(Random_GetRange(-100, 100)) * Fx32(0xcc);
    Fx32 magnitude = FromInt(Random_GetRange(1, 100)) * Fx32(0x199);
    if (CControllerManager_HasController(self->ent->queue, 1, self)) {
        CControllerManager_KillByType(self->ent->queue, 1, 1);
    }
    Vec3 d(offsetX.v, 0, offsetZ.v);
    WalkEvt moveParams;
    LookEvt lookParams;
    d *= magnitude;
    CMoveToControllerParams_Ctor(&moveParams);
    self->dest = Mtx_TransformPoint44(self->ent->GetMtx(), d);
    moveParams.pos.Copy(self->dest);
    moveParams.f20 = self->f38;
    moveParams.f1c = self->f34;
    moveParams.f27 = self->f3c;
    if (self->f3d) {
        moveParams.anim = 3;
    }
    if (self->ent->kind == 0xb && self->ent->id == 0x105) {
        Actor_PushController(self->ent, 6, &moveParams, self);
    } else {
        Actor_AddController(self->ent, 6, &moveParams, self);
    }
    CGradualLookAtControllerParams_Ctor(&lookParams);
    lookParams.pos.Copy(gWorld->active->GetPos());
    self->ent->SetRotY(self->ent->rot.y + Fx32(0x199));
    ControllerParams_Dtor(&lookParams);
    ControllerParams_Dtor(&moveParams);
}
