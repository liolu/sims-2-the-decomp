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
};

struct Actor {
    u8 pad0[0x78];
    Vec3 pos;
    u8 pad84[0xC8];
    u8 anim[4];
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Ent {
    u8 pad0[4];
    Vec3 pos;
};

struct World {
    u8 pad0[0xF8];
    Actor *player;
};

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x20];
    Actor *target;
    u8 state;
    u8 pad2d[3];
    u8 f30[4];
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x14];
    s32 f24;
    u8 pad28[8];
    u16 kind;
    u8 pad32[3];
    u8 f35;
    u8 pad36[6];
};

struct Msg21 {
    u8 base[0x10];
    Actor *who;
    u16 kind;
    u8 pad16[2];
    s32 arg;
};

struct Msg22 {
    u8 base[0x10];
    u16 f10;
    u16 f12;
    u8 pad14[0x10];
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[0x14];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 pad28[6];
    u8 flag;
    u8 pad2f[5];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 pad14[4];
    Vec3 pos;
    void *src;
};

struct Msg08 {
    u8 base[0x10];
    u8 pad10[0xC];
    u16 f1c;
    u8 f1e;
    u8 pad1f[5];
    s32 f24;
    u8 pad28[4];
    s32 f2c;
    u16 f30;
    u8 pad32[0x1A];
};

extern "C" {
void CAnimationControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CSFXControllerParams_Ctor(void *);
void ModelAnim_Stop(void *);
void ModelAnim_Freeze(void *);
void Actor_PushController(Actor *, s32, void *, void *);
Ent *Actor_FindNearestUsePoint(Actor *, const Vec3 *);
void ControllerParams_Dtor(void *);
extern World *gWorld;

/* The character goes to the fridge (+0x28) and eats with plate 0x108 and fork 0x107 (mode 0) or drinks a can 0x106
 * (mode 1). */
void CUseFridgeController_OnActivate(Obj *self) {
    Msg03 animParams;
    Msg21 msgParams;
    Msg22 attachParams;
    Msg08 waitParams;
    Msg10 lookParams;
    Msg1b walkParams;
    Msg2d sfxParams;

    CAnimationControllerParams_Ctor(&animParams);
    CMessageControllerParams_Ctor(&msgParams);
    CAttachObjectControllerParams_Ctor(&attachParams);
    CWaitForControllerParams_Ctor(&waitParams);
    CGradualLookAtControllerParams_Ctor(&lookParams);
    CWaypointControllerParams_Ctor(&walkParams);
    CSFXControllerParams_Ctor(&sfxParams);
    ModelAnim_Stop(self->owner->anim);
    ModelAnim_Freeze(self->owner->anim);
    msgParams.who  = self->owner;
    msgParams.kind = 0x2D;
    msgParams.arg  = 0;
    Actor_PushController(self->owner, 0x21, &msgParams, 0);
    msgParams.who  = self->target;
    msgParams.kind = 0x20;
    msgParams.arg  = 0x88;
    Actor_PushController(self->owner, 0x21, &msgParams, 0);
    attachParams.f10 = 0x14B;
    attachParams.f12 = 0x14B;
    Actor_PushController(self->owner, 0x22, &attachParams, 0);
    switch (self->state) {
        case 0:
            animParams.f35  = 0;
            animParams.kind = 0x11;
            Actor_PushController(self->owner, 3, &animParams, 0);
            sfxParams.kind = 0x2A0;
            sfxParams.src  = self->f30;
            Actor_PushController(self->owner, 0x2D, &sfxParams, 0);
            waitParams.f1c = 0x3C;
            waitParams.f2c = 0;
            waitParams.f30 = 0x10;
            waitParams.f1e = 1;
            waitParams.f24 = 1;
            Actor_PushController(self->owner, 8, &waitParams, self);
            sfxParams.pos  = self->owner->GetPos();
            sfxParams.kind = 1;
            Actor_PushController(self->owner, 0x2D, &sfxParams, 0);
            animParams.kind = 0xF;
            Actor_PushController(self->owner, 3, &animParams, 0);
            attachParams.f10 = 0x108;
            attachParams.f12 = 0x107;
            Actor_PushController(self->owner, 0x22, &attachParams, 0);
            break;
        case 1:
            animParams.f35  = 0;
            animParams.f24  = 0;
            animParams.kind = 0x53;
            Actor_PushController(self->owner, 3, &animParams, 0);
            if (self->owner == gWorld->player) {
                msgParams.who  = self->owner;
                msgParams.kind = 0x2C;
                msgParams.arg  = 0;
                Actor_PushController(self->owner, 0x21, &msgParams, 0);
            }
            attachParams.f10 = 0x106;
            Actor_PushController(self->owner, 0x22, &attachParams, 0);
            break;
    }
    animParams.kind = 0x15;
    animParams.f24  = -1;
    Actor_PushController(self->owner, 3, &animParams, 0);
    animParams.kind = 0x52;
    Actor_PushController(self->owner, 3, &animParams, 0);
    msgParams.who  = self->target;
    msgParams.kind = 0x20;
    msgParams.arg  = 0x87;
    Actor_PushController(self->owner, 0x21, &msgParams, 0);
    lookParams.pos = self->target->GetPos();
    Actor_PushController(self->owner, 0x10, &lookParams, self);
    walkParams.speed = Fx32(0x1000);
    walkParams.flag  = 1;
    walkParams.pos   = Actor_FindNearestUsePoint(self->target, &self->owner->pos)->pos;
    Actor_PushController(self->owner, 0x1B, &walkParams, self);
    ControllerParams_Dtor(&sfxParams);
    ControllerParams_Dtor(&walkParams);
    ControllerParams_Dtor(&lookParams);
    ControllerParams_Dtor(&waitParams);
    ControllerParams_Dtor(&attachParams);
    ControllerParams_Dtor(&msgParams);
    ControllerParams_Dtor(&animParams);
}
}
