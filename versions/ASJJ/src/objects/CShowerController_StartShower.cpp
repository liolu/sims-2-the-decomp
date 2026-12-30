/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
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
    u8 pad0[0xA];
    u16 id;
    u8 padC[0x6C];
    Vec3 pos;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Ent {
    u8 pad0[4];
    Vec3 pos;
};

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x20];
    u8 f28[4];
};

struct Msg2d {
    u8 base[0x10];
    u16 f10;
    u16 kind;
    u8 pad14[4];
    Vec3 pos;
    void *src;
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
};

extern "C" {
void CWaitForControllerParams_Ctor(void *);
void Actor_PushController(Actor *, s32, void *, s32);
void CSFXControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CActorFlagControllerParams_Ctor(void *);
void CClothingControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
Ent *Actor_FindNearestUsePoint(Actor *, const Vec3 *);
void CWaypointControllerParams_Ctor(void *);
extern GameState *gState;

/* Makes the Sim sim get into the shower: approach, outfit 5, opening, looping sound 0xF7 and animated wait 0x3D
 * until the second call. */
void CShowerController_StartShower(Obj *self, Actor *sim) {
    u8 params[0x148];
    s32 objectId;
    Ent *usePoint;

    CWaitForControllerParams_Ctor(params + 0x100);
    objectId                                                     = self->owner->id;
    ((CWaitForControllerParams *) (params + 0x100))->urgeToClear = 3;
    ((CWaitForControllerParams *) (params + 0x100))->unk_24      = 3;
    if (objectId >= 0xC5 && objectId <= 0xCF) {
        ((CWaitForControllerParams *) (params + 0x100))->unk_28 = 2;
    }
    if ((objectId - 0xB9) & 1) {
        ((CWaitForControllerParams *) (params + 0x100))->unk_28 = 0;
    }
    ((CWaitForControllerParams *) (params + 0x100))->waitAnim          = 0x3D;
    ((CWaitForControllerParams *) (params + 0x100))->duration          = 0x1FE;
    ((CWaitForControllerParams *) (params + 0x100))->triggerMenuAction = 1;
    Actor_PushController(sim, 8, params + 0x100, 0);
    CSFXControllerParams_Ctor(params + 0x0);
    ((Msg2d *) (params + 0x0))->src  = self->f28;
    ((Msg2d *) (params + 0x0))->kind = 0xF7;
    ((Msg2d *) (params + 0x0))->pos  = sim->GetPos();
    Actor_PushController(sim, 0x2D, params + 0x0, 0);
    CAnimationControllerParams_Ctor(params + 0x28);
    ((CAnimationControllerParams *) (params + 0x28))->animId  = 0x29;
    *(Actor **) (params + 0x48)                               = self->owner;
    ((CAnimationControllerParams *) (params + 0x28))->looping = 1;
    Actor_PushController(sim, 3, params + 0x28, 0);
    ((CAnimationControllerParams *) (params + 0x28))->animId = 0xC8;
    Actor_PushController(sim, 3, params + 0x28, 0);
    ((CAnimationControllerParams *) (params + 0x28))->animId  = 0x3C;
    *(Actor **) (params + 0x48)                               = sim;
    ((CAnimationControllerParams *) (params + 0x28))->looping = 0;
    Actor_PushController(sim, 3, params + 0x28, 0);
    ((CAnimationControllerParams *) (params + 0x28))->animId  = 0x28;
    *(Actor **) (params + 0x48)                               = self->owner;
    ((CAnimationControllerParams *) (params + 0x28))->looping = 1;
    Actor_PushController(sim, 3, params + 0x28, 0);
    CActorFlagControllerParams_Ctor(params + 0x64);
    ((CActorFlagControllerParams *) (params + 0x64))->flagMask = 0x800000;
    *(Actor **) (params + 0x74)                                = sim;
    ((CActorFlagControllerParams *) (params + 0x64))->setMode  = 0;
    Actor_PushController(sim, 0x36, params + 0x64, 0);
    if (gState->unk_12 != 5) {
        CClothingControllerParams_Ctor(params + 0x80);
        ((CClothingControllerParams *) (params + 0x80))->desiredOutfit = 5;
        Actor_PushController(sim, 0x3D, params + 0x80, 0);
        ControllerParams_Dtor(params + 0x80);
    }
    CGradualLookAtControllerParams_Ctor(params + 0x9C);
    ((Msg10 *) (params + 0x9C))->pos = self->owner->GetPos();
    Actor_PushController(sim, 0x10, params + 0x9C, 0);
    usePoint = Actor_FindNearestUsePoint(self->owner, &sim->pos);
    CWaypointControllerParams_Ctor(params + 0xCC);
    ((Msg1b *) (params + 0xCC))->speed = Fx32(0x1000);
    ((Msg1b *) (params + 0xCC))->pos   = usePoint->pos;
    ((Msg1b *) (params + 0xCC))->flag  = 1;
    Actor_PushController(sim, 0x1B, params + 0xCC, 0);
    ControllerParams_Dtor(params + 0xCC);
    ControllerParams_Dtor(params + 0x9C);
    ControllerParams_Dtor(params + 0x64);
    ControllerParams_Dtor(params + 0x28);
    ControllerParams_Dtor(params + 0x0);
    ControllerParams_Dtor(params + 0x100);
}
}
