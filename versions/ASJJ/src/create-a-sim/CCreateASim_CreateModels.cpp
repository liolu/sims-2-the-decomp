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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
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
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Res {
    u8 pad0[0xe];
    u16 off;
};

struct Obj {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x78 - 8];
    Vec3 pos;
    Vec3 rot;
    u8 pad90[0xdc - 0x90];
    u8 dirty;
    u8 paddd[0x14c - 0xdd];
    u8 f14c[0x1a8 - 0x14c];
    Res *res;

    void SetPosX(Fx32 v) {
        Vec3 p(v.v, pos.y.v, pos.z.v);
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPosY(Fx32 v) {
        Vec3 p(pos.x.v, v.v, pos.z.v);
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPosZ(Fx32 v) {
        Vec3 p(pos.x.v, pos.y.v, v.v);
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetRotY(Fx32 y) {
        Vec3 r(rot.x, y, rot.z);
        if (r == rot) {
            return;
        }
        rot   = r;
        dirty = 1;
    }
};

struct Global {
    s32 flags;
    u8 pad4[0x10 - 4];
    u8 f10;
    u8 pad11[0x47b4 - 0x11];
    u8 f47ac[4];
};

struct Self {
    u8 pad0[0x44];
    Obj *obj;
    Obj *things[2];
    u8 pad50[0x74 - 0x50];
    u16 sel;
    u16 cur;
};

extern "C" {
void *Mem_New(s32, s32, s32);
Obj *CModelAnimActor_CtorStandalone(void *);
Obj *CActorHero_Ctor(void *, s32);
void ModelAnim_Load(void *, s32, s32, s32);
void CModelAnimActor_EnableControllers(Obj *, s32);
void NNSi_G3dModifyMatFlag(void *, s32, s32);
void Actor_PlayAnim(Obj *, s32, s32, s32, s32);
void CCreateASim_Threads_GetOutfitLook(s32, s32, s32, void *);
void CActorHero_ApplyLook(Obj *, void *);
void CActorHero_RefreshLook(Obj *);
extern Global *gState;

static inline void *ResData(Res *r) {
    return (u8 *) r + *(s32 *) ((u8 *) r + r->off + 0xc);
}

/* Creates the 3D set (file 0x987) and the two Sims, female 0x39 and male 0x3A, then applies the saved or default
 * look and shows the right one. */
void CCreateASim_CreateModels(Self *self) {
    void *alloc;
    Global *state;

    alloc = Mem_New(0x214, 0, 4);
    if (alloc != NULL) {
        alloc = CModelAnimActor_CtorStandalone(alloc);
    }
    self->obj = (Obj *) alloc;
    ModelAnim_Load(self->obj->f14c, 0x987, 0, 0);
    self->obj->flags &= ~4;
    CModelAnimActor_EnableControllers(self->obj, 0);
    NNSi_G3dModifyMatFlag(ResData(self->obj->res), 1, 0x40);
    NNSi_G3dModifyMatFlag(ResData(self->obj->res), 1, 0x80);
    {
        Fx32 a(-0x1000);
        Obj *o = self->obj;
        o->SetPosX(a);
    }
    {
        Fx32 a(-0x199);
        Obj *o = self->obj;
        o->SetPosY(a);
    }
    {
        Fx32 a(-0x3000);
        Obj *o = self->obj;
        o->SetPosZ(a);
    }
    self->obj->SetRotY(Fx32(-0x114a));
    alloc = Mem_New(0x244, 0, 4);
    if (alloc != NULL) {
        alloc = CActorHero_Ctor(alloc, 0x3a);
    }
    self->things[1] = (Obj *) alloc;
    CModelAnimActor_EnableControllers(self->things[1], 0);
    Actor_PlayAnim(self->things[1], 0, 1, 1, 0);
    self->things[1]->flags &= ~1;
    self->things[1]->flags &= ~4;
    alloc = Mem_New(0x244, 0, 4);
    if (alloc != NULL) {
        alloc = CActorHero_Ctor(alloc, 0x39);
    }
    self->things[0] = (Obj *) alloc;
    CModelAnimActor_EnableControllers(self->things[0], 0);
    Actor_PlayAnim(self->things[0], 0, 1, 1, 0);
    self->things[0]->flags &= ~1;
    self->things[0]->flags &= ~4;
    if (self->sel != 0) {
        state = gState;
        if (state->flags & 1) {
            if (self->sel == 5) {
                CCreateASim_Threads_GetOutfitLook(self->cur, 5, state->f10, state->f47ac);
            }
            CActorHero_ApplyLook(self->things[self->cur], gState->f47ac);
        }
    } else {
        CActorHero_RefreshLook(self->things[1]);
        CActorHero_RefreshLook(self->things[0]);
    }
    self->things[self->cur]->flags |= 1;
}
}
