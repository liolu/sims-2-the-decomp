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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    void SetFx(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    void Set(s32 ax, s32 ay, s32 az) {
        SetFx(Fx32(ax), Fx32(ay), Fx32(az));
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
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Ent {
    u8 pad0[0x10];
    Vec3 vel;
    u8 pad1c[0x78 - 0x1c];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[0x128 - 0xdd];
    u8 f128[0x14c - 0x128];
    u8 anim[0x1f8 - 0x14c];
    u16 playing : 1;
    u16 f1f8_1 : 15;
    u8 pad1fa[0x1fe - 0x1fa];
    u16 animId;

    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetPosY(Fx32 y) {
        Vec3 p(pos.x, y, pos.z);
        SetPos(p);
    }
};

struct Act {
    u8 pad0[4];
    Ent *ent;
    u8 pad8[0x13 - 8];
    u8 done;
    u8 pad14[0x28 - 0x14];
    Vec3 dest;
    u8 pad34[0x3e - 0x34];
    u8 keepAnim;
    u8 f3f;
    u16 anim;
    u8 warp;
    u8 pad43;
    Vec3 vel;
    u16 delay;
};

extern "C" {
extern void *gWorld;
void World_PlaceOnGround(void *, Ent *);
void Actor_FacePosition(Ent *, Vec3 *, s32);
u32 CActor_GetBasicAnim(Ent *, s32);
void ModelAnim_Queue(void *, u16);
void ModelAnim_Freeze(void *);
void ModelAnim_Stop(void *);
void Actor_PlayAnim(Ent *, s32, s32, s32, u8);
void CControllerManager_SendMessage(void *, s32, Ent *, s32);
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

static inline void MoveY(Ent *e, const Fx32 &y) {
    e->SetPosY(y);
}

/* Applies the velocity until arrival, then stops the actor and sends message 0. If +0x42 is set, teleports the
 * actor straight to the point. */
extern "C" void CMoveToController_Update(Act *self) {
    if (self->warp) {
        Move(self->ent, self->dest);
        MoveY(self->ent, self->ent->pos.y + Fx32(0x4000));
        World_PlaceOnGround(gWorld, self->ent);
        self->done = 1;
        return;
    }
    Actor_FacePosition(self->ent, &self->dest, 0);
    u16 anim = self->anim;
    if (anim == 0x135) {
        if (self->f3f == 0) {
            anim = 3;
        } else {
            anim = CActor_GetBasicAnim(self->ent, 0);
        }
    }
    if (anim != self->ent->animId) {
        self->ent->vel = Vec3(0, self->ent->vel.y.v, 0);
    } else {
        self->vel.y = self->ent->vel.y;
        self->ent->vel.Copy(self->vel);
    }
    if (self->ent->playing == 1 && self->delay != 0) {
        ModelAnim_Queue(self->ent->anim, anim);
    }
    if (self->delay-- != 0) {
        return;
    }
    self->ent->vel.Set(0, 0, 0);
    if (self->keepAnim == 0 && self->ent->playing != 1) {
        ModelAnim_Freeze(self->ent->anim);
        ModelAnim_Stop(self->ent->anim);
        if (self->f3f) {
            Actor_PlayAnim(self->ent, CActor_GetBasicAnim(self->ent, 1), 0, 1, 0);
        } else {
            Actor_PlayAnim(self->ent, 0, 0, 1, 0);
        }
    }
    self->done = 1;
    CControllerManager_SendMessage(self->ent->f128, 0, self->ent, 2);
}
