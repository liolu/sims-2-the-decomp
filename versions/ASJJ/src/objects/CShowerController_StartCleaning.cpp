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
    u8 pad0[0x78];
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
void CMessageControllerParams_Ctor(void *);
void Actor_PushController(Actor *, s32, void *, s32);
void CAnimationControllerParams_Ctor(void *);
void CActorFlagControllerParams_Ctor(void *);
void CSetDirtyControllerParams_Ctor(void *);
void CSFXControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
Ent *Actor_FindNearestUsePoint(Actor *, const Vec3 *);
void CWaypointControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);
extern GameState *gState;

/* Makes the Sim sim clean the shower for 120 - 6 x mechanical skill (State+0x67) frames, sound 5, then removes the
 * dirty state. */
void CShowerController_StartCleaning(Obj *self, Actor *sim) {
    u8 params[0x160];
    Ent *usePoint;

    CMessageControllerParams_Ctor(params + 0x0);
    ((CMessageControllerParams *) params)->message = 0x15;
    *(Actor **) (params + 0x10)                    = self->owner;
    Actor_PushController(sim, 0x21, params + 0x0, 0);
    CAnimationControllerParams_Ctor(params + 0x1C);
    ((CAnimationControllerParams *) (params + 0x1C))->animId  = 0x27;
    *(Actor **) (params + 0x3C)                               = self->owner;
    ((CAnimationControllerParams *) (params + 0x1C))->looping = 1;
    Actor_PushController(sim, 3, params + 0x1C, 0);
    CActorFlagControllerParams_Ctor(params + 0x58);
    ((CActorFlagControllerParams *) (params + 0x58))->flagMask = 0x800000;
    *(Actor **) (params + 0x68)                                = sim;
    Actor_PushController(sim, 0x36, params + 0x58, 0);
    ((CAnimationControllerParams *) (params + 0x1C))->animId  = 0x3E;
    *(Actor **) (params + 0x3C)                               = sim;
    ((CAnimationControllerParams *) (params + 0x1C))->looping = 0;
    Actor_PushController(sim, 3, params + 0x1C, 0);
    ((CAnimationControllerParams *) (params + 0x1C))->animId  = 0x2A;
    *(Actor **) (params + 0x3C)                               = self->owner;
    ((CAnimationControllerParams *) (params + 0x1C))->looping = 1;
    Actor_PushController(sim, 3, params + 0x1C, 0);
    CSetDirtyControllerParams_Ctor(params + 0x74);
    ((CSetDirtyControllerParams *) (params + 0x74))->target    = self->owner;
    ((CSetDirtyControllerParams *) (params + 0x74))->makeDirty = 0;
    ((CSetDirtyControllerParams *) (params + 0x74))->cleanId   = 0xB9;
    Actor_PushController(sim, 0x3E, params + 0x74, 0);
    CSFXControllerParams_Ctor(params + 0x8C);
    ((Msg2d *) (params + 0x8C))->src = self->f28;
    Actor_PushController(sim, 0x2D, params + 0x8C, 0);
    CWaitForControllerParams_Ctor(params + 0x118);
    ((CWaitForControllerParams *) (params + 0x118))->waitAnim = 0x3D;
    ((CWaitForControllerParams *) (params + 0x118))->duration = 0x78 - gState->mechanical * 6;
    Actor_PushController(sim, 8, params + 0x118, 0);
    ((Msg2d *) (params + 0x8C))->kind = 5;
    ((Msg2d *) (params + 0x8C))->pos  = sim->GetPos();
    Actor_PushController(sim, 0x2D, params + 0x8C, 0);
    ((CAnimationControllerParams *) (params + 0x1C))->animId  = 0x27;
    *(Actor **) (params + 0x3C)                               = self->owner;
    ((CAnimationControllerParams *) (params + 0x1C))->looping = 1;
    Actor_PushController(sim, 3, params + 0x1C, 0);
    ((CAnimationControllerParams *) (params + 0x1C))->animId  = 0x3C;
    *(Actor **) (params + 0x3C)                               = sim;
    ((CAnimationControllerParams *) (params + 0x1C))->looping = 0;
    Actor_PushController(sim, 3, params + 0x1C, 0);
    ((CAnimationControllerParams *) (params + 0x1C))->animId  = 0x28;
    *(Actor **) (params + 0x3C)                               = self->owner;
    ((CAnimationControllerParams *) (params + 0x1C))->looping = 1;
    Actor_PushController(sim, 3, params + 0x1C, 0);
    ((CActorFlagControllerParams *) (params + 0x58))->flagMask = 0x800000;
    *(Actor **) (params + 0x68)                                = sim;
    ((CActorFlagControllerParams *) (params + 0x58))->setMode  = 0;
    Actor_PushController(sim, 0x36, params + 0x58, 0);
    CGradualLookAtControllerParams_Ctor(params + 0xB4);
    ((Msg10 *) (params + 0xB4))->pos = self->owner->GetPos();
    Actor_PushController(sim, 0x10, params + 0xB4, 0);
    usePoint = Actor_FindNearestUsePoint(self->owner, &sim->pos);
    CWaypointControllerParams_Ctor(params + 0xE4);
    ((Msg1b *) (params + 0xE4))->speed = Fx32(0x1000);
    ((Msg1b *) (params + 0xE4))->pos   = usePoint->pos;
    ((Msg1b *) (params + 0xE4))->flag  = 1;
    Actor_PushController(sim, 0x1B, params + 0xE4, 0);
    ControllerParams_Dtor(params + 0xE4);
    ControllerParams_Dtor(params + 0xB4);
    ControllerParams_Dtor(params + 0x118);
    ControllerParams_Dtor(params + 0x8C);
    ControllerParams_Dtor(params + 0x74);
    ControllerParams_Dtor(params + 0x58);
    ControllerParams_Dtor(params + 0x1C);
    ControllerParams_Dtor(params + 0x0);
}
}
