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
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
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
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    u8 paddd[0x14c - 0xdd];
    u8 anim[4];

    const Vec3 &GetPos() const {
        return pos;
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

struct World {
    u8 pad0[0xf8];
    Ent *player;
};

struct Game {
    u8 pad0[0x12];
    u8 f12;
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x20];
    u16 kind;
    u8 pad32[3];
    u8 f35;
    u8 pad36[6];
};

struct Msg21 {
    u8 base[0x10];
    Ent *who;
    u16 kind;
    s32 arg;
};

struct Msg22 {
    u8 base[0x10];
    u16 snd[2];
    u8 pad14[8];
    u16 f1c;
    u8 f1e;
    u8 pad1f[5];
};

struct Msg23 {
    u8 base[0x10];
    u8 pad10[2];
    u16 f12;
    u8 f14;
    u8 pad15[3];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 pad14[4];
    Vec3 pos;
    s32 *src;
};

struct Msg45 {
    u8 base[0x10];
    Ent *who;
    Vec3 pos;
    s32 f20;
};

struct Msg26 {
    u8 base[0x10];
    s32 f10;
    u8 pad14[8];
};

struct Msg3d {
    u8 base[0x10];
    s32 f10;
    u8 pad14[8];
};

struct Msg36 {
    u8 base[0x10];
    Ent *who;
    s32 f14;
    u8 f18;
};

struct Msg3e {
    u8 base[0x10];
    Ent *who;
    u16 f14;
    s8 f16;
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    u8 f24;
    u8 pad25[0xb];
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0xc];
    u16 f1c;
    s8 f1e;
    u8 pad1f[5];
    s32 f24;
    s32 f28;
    s32 f2c;
    u16 f30;
    u16 f32;
    u16 f34;
    u8 f36;
    u8 pad37;
    u8 f38;
    u8 pad39[0xf];
};

struct Self {
    void *vt;
    Ent *owner;
    u8 pad8[0x3c - 8];
    u8 f3c;
    u8 pad3d;
    u8 f3e;
    u8 f3f;
    u8 f40;
    u8 f41;
    s8 f42;
    u8 pad43;
    s32 f44;
    s32 f48;
    u8 room;
    s8 f4d;
    u16 f4e;
    u16 f50;
    u16 f52;
    u16 f54;
    u16 f56;
    u16 f58;
    u8 pad5a[2];
    Ent *target;
    u16 snd[2];
    u16 f64;
    u16 f66;
    u16 f68;
    u16 f6a;
    u16 f6c;
    u8 f6e;
    u8 f6f;
    u8 pad70[0x8c - 0x70];
    s32 f8c;
    Ent *prop;
};

extern "C" {
extern World *gWorld;
extern Game *gState;
void CAnimationControllerParams_Ctor(Msg03 *);
void CMessageControllerParams_Ctor(Msg21 *);
void CAttachObjectControllerParams_Ctor(Msg22 *);
void CAttachedObjAnimControllerParams_Ctor(Msg23 *);
void CSFXControllerParams_Ctor(Msg2d *);
void CBlurControllerParams_Ctor(Msg45 *);
void CCoreStateControllerParams_Ctor(Msg26 *);
void CClothingControllerParams_Ctor(Msg3d *);
void CActorFlagControllerParams_Ctor(Msg36 *);
void CSetDirtyControllerParams_Ctor(Msg3e *);
void CWaitForControllerParams_Ctor(Msg08 *);
void CGradualLookAtControllerParams_Ctor(Msg10 *);
void ModelAnim_Stop(void *);
void *Mem_New(s32, s32, s32);
Ent *CActorObject_CtorFromId(void *, s32);
void Actor_PlayAnim(Ent *, s32, s32, s32, s32);
void Actor_PushController(Ent *, s32, void *, Self *);
void ControllerParams_Dtor(void *);

/* Queues the whole use sequence of an object: facing, outfit, props, entry, loop, exit, sounds, dirty state and
 * blur; mirrorMode = 1 mirrors the model. */
void CUseObjectController_QueueSequence(Self *self, s32 mirrorMode) {
    Ent *target   = self->target;
    bool hasProps = false;
    bool needsOutfit;
    s32 i;
    Msg03 animParams;
    Msg21 msgParams;
    Msg22 attachParams;
    Msg23 objAnimParams;
    Msg2d sfxParams;

    CAnimationControllerParams_Ctor(&animParams);
    CMessageControllerParams_Ctor(&msgParams);
    CAttachObjectControllerParams_Ctor(&attachParams);
    CAttachedObjAnimControllerParams_Ctor(&objAnimParams);
    CSFXControllerParams_Ctor(&sfxParams);
    ModelAnim_Stop(self->owner->anim);
    self->f8c = -1;
    if (self->room != 6 && self->owner == gWorld->player && self->room != gState->f12) {
        needsOutfit = true;
    } else {
        needsOutfit = false;
    }
    for (i = 0; i < 2; i++) {
        if (self->snd[i] != 0x14b) {
            hasProps = true;
        }
    }
    if (self->f6f) {
        Vec3 v(0, 0x4000, -0x4000);
        Msg45 m45;
        CBlurControllerParams_Ctor(&m45);
        if (target->id == 0x44) {
            v.z = Fx32(0);
        }
        Ent *p = (Ent *) Mem_New(0x214, 0, 4);
        if (p != NULL) {
            p = CActorObject_CtorFromId(p, 0x149);
        }
        self->prop = p;
        Actor_PlayAnim(self->prop, 0xc8, 1, 1, 0);
        self->prop->flags &= ~1;
        m45.pos = v;
        m45.who = target;
        Actor_PushController(self->prop, 0x45, &m45, 0);
        ControllerParams_Dtor(&m45);
    }
    if (self->f3f) {
        Msg26 m26;
        CCoreStateControllerParams_Ctor(&m26);
        m26.f10 = 0;
        Actor_PushController(self->owner, 0x26, &m26, self);
        ControllerParams_Dtor(&m26);
    }
    if (needsOutfit) {
        Msg3d m3d;
        CClothingControllerParams_Ctor(&m3d);
        m3d.f10 = gState->f12;
        Actor_PushController(self->owner, 0x3d, &m3d, 0);
        ControllerParams_Dtor(&m3d);
    }
    if (hasProps) {
        Actor_PushController(self->owner, 0x22, &attachParams, self);
    }
    if (self->f3e) {
        msgParams.who  = self->owner;
        msgParams.kind = 0x2a;
        Actor_PushController(self->owner, 0x21, &msgParams, self);
    }
    if (self->f40) {
        Msg36 m36;
        CActorFlagControllerParams_Ctor(&m36);
        m36.f14 = 0x800000;
        m36.f18 = 1;
        Actor_PushController(self->owner, 0x36, &m36, 0);
        ControllerParams_Dtor(&m36);
    }
    if (mirrorMode == 1) {
        msgParams.kind = 0x2e;
        msgParams.who  = self->owner;
        Actor_PushController(self->owner, 0x21, &msgParams, self);
    }
    if (self->f6c != 0x135) {
        animParams.kind = self->f6c;
        animParams.f35  = 1;
        Actor_PushController(self->owner, 3, &animParams, self);
        if (hasProps) {
            objAnimParams.f12 = self->f6c;
            objAnimParams.f14 = 0;
            Actor_PushController(self->owner, 0x23, &objAnimParams, self);
        }
    }
    if (self->f3e) {
        msgParams.who  = self->owner;
        msgParams.kind = 0x2d;
        Actor_PushController(self->owner, 0x21, &msgParams, self);
    }
    if (self->f58 != 0x2a0) {
        sfxParams.kind = self->f58;
        sfxParams.src  = 0;
        Actor_PushController(self->owner, 0x2d, &sfxParams, self);
    }
    if (self->f6f) {
        Msg36 m36;
        CActorFlagControllerParams_Ctor(&m36);
        m36.who = self->prop;
        m36.f14 = 0x82;
        m36.f18 = 1;
        Actor_PushController(self->owner, 0x36, &m36, self);
        ControllerParams_Dtor(&m36);
    }
    if (self->f4d >= 0) {
        Msg3e m3e;
        CSetDirtyControllerParams_Ctor(&m3e);
        m3e.who = self->target;
        m3e.f16 = self->f4d;
        m3e.f14 = self->f4e;
        Actor_PushController(self->owner, 0x3e, &m3e, self);
        ControllerParams_Dtor(&m3e);
    }
    if (self->f56 != 0x2a0) {
        sfxParams.kind = 0x2a0;
        sfxParams.src  = &self->f8c;
        Actor_PushController(self->owner, 0x2d, &sfxParams, self);
    }
    if (self->f66 != 0x135) {
        Msg08 m8;
        CWaitForControllerParams_Ctor(&m8);
        m8.f1c = self->f50;
        m8.f38 = self->f41 != 0;
        m8.f2c = self->f52;
        m8.f30 = self->f66;
        m8.f32 = self->f68;
        m8.f34 = self->f6a;
        m8.f36 = self->f6e;
        m8.f1e = self->f42;
        m8.f24 = self->f44;
        m8.f28 = self->f48;
        Actor_PushController(self->owner, 8, &m8, self);
        if (hasProps) {
            objAnimParams.f12 = self->f66;
            objAnimParams.f14 = 1;
            Actor_PushController(self->owner, 0x23, &objAnimParams, self);
        }
        ControllerParams_Dtor(&m8);
    }
    if (self->f3e) {
        msgParams.who  = self->owner;
        msgParams.kind = 0x2c;
        Actor_PushController(self->owner, 0x21, &msgParams, self);
    }
    if (self->f56 != 0x2a0) {
        sfxParams.kind = self->f56;
        sfxParams.pos  = self->target->GetPos();
        sfxParams.src  = &self->f8c;
        Actor_PushController(self->owner, 0x2d, &sfxParams, self);
    }
    if (self->f6f) {
        Msg36 m36;
        CActorFlagControllerParams_Ctor(&m36);
        m36.who = self->prop;
        m36.f14 = 1;
        m36.f18 = 1;
        Actor_PushController(self->owner, 0x36, &m36, self);
        ControllerParams_Dtor(&m36);
    }
    if (self->f64 != 0x135) {
        animParams.kind = self->f64;
        animParams.f35  = 0;
        Actor_PushController(self->owner, 3, &animParams, self);
    }
    if (mirrorMode == 1) {
        msgParams.kind = 0x2e;
        msgParams.who  = self->owner;
        Actor_PushController(self->owner, 0x21, &msgParams, self);
    }
    if (self->f3e) {
        msgParams.who  = self->owner;
        msgParams.kind = 0x2b;
        Actor_PushController(self->owner, 0x21, &msgParams, self);
    }
    if (self->f54 != 0x2a0) {
        sfxParams.kind = self->f54;
        sfxParams.src  = 0;
        Actor_PushController(self->owner, 0x2d, &sfxParams, self);
    }
    if (hasProps) {
        for (i = 0; i < 2; i++) {
            attachParams.snd[i] = self->snd[i];
        }
        if (self->f64 != 0x135) {
            attachParams.f1c = self->f64;
            attachParams.f1e = 0;
        }
        Actor_PushController(self->owner, 0x22, &attachParams, self);
    }
    if (self->f40) {
        Msg36 m36;
        CActorFlagControllerParams_Ctor(&m36);
        m36.f14 = 0x800000;
        m36.f18 = 0;
        Actor_PushController(self->owner, 0x36, &m36, 0);
        ControllerParams_Dtor(&m36);
    }
    if (needsOutfit) {
        Msg3d m3d;
        CClothingControllerParams_Ctor(&m3d);
        m3d.f10 = self->room;
        Actor_PushController(self->owner, 0x3d, &m3d, 0);
        ControllerParams_Dtor(&m3d);
    }
    Msg10 m10;
    CGradualLookAtControllerParams_Ctor(&m10);
    m10.pos = target->GetPos();
    m10.f24 = self->f3c;
    self->owner->SetRotY(self->owner->rot.y + Fx32(0x199));
    Actor_PushController(self->owner, 0x10, &m10, self);
    ControllerParams_Dtor(&m10);
    ControllerParams_Dtor(&sfxParams);
    ControllerParams_Dtor(&objAnimParams);
    ControllerParams_Dtor(&attachParams);
    ControllerParams_Dtor(&msgParams);
    ControllerParams_Dtor(&animParams);
}
}
