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
    u8 pad[0x78];
    Vec3 pos;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct MsgPos {
    u8 base[0x10];
    Vec3 pos;
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    s32 f1c;
    s32 f20;
    Fx32 a;
};

extern "C" {
void CWaypointControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CKillControllerParams_Ctor(void *);
void CFadeControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
s32 CActor_GetBasicAnim(void *, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);

/* Makes the NPC vandalize a piece of furniture: walks up, plays animation 0x55, then oldObject fades out while
 * newObject appears. */
void CGuisseppiController_StartVandalize(u8 *self, Actor *oldObject, Actor *newObject) {
    u8 params[0x144];

    CWaypointControllerParams_Ctor(params + 0x0);
    CAnimationControllerParams_Ctor(params + 0x34);
    CGradualLookAtControllerParams_Ctor(params + 0x70);
    CKillControllerParams_Ctor(params + 0xa0);
    CFadeControllerParams_Ctor(params + 0xb8);
    CWaitForControllerParams_Ctor(params + 0xf8);
    CMessageControllerParams_Ctor(params + 0xdc);
    ((CFadeControllerParams *) (params + 0xB8))->duration = 0x3c;
    ((CFadeControllerParams *) (params + 0xB8))->reverse  = 1;
    Actor_PushController(newObject, 0x46, params + 0xb8, 0);
    ((CWaitForControllerParams *) (params + 0xF8))->duration = 0x5a;
    Actor_PushController(newObject, 9, params + 0xf8, 0);
    ((CWaitForControllerParams *) (params + 0xF8))->duration = 0;
    Actor_PushController(newObject, 8, params + 0xf8, 0);
    *(Actor **) (params + 0xb0) = oldObject;
    Actor_PushController(oldObject, 0x1e, params + 0xa0, 0);
    ((CFadeControllerParams *) (params + 0xB8))->reverse = 0;
    Actor_PushController(oldObject, 0x46, params + 0xb8, 0);
    ((CWaitForControllerParams *) (params + 0xF8))->duration = 0x5a;
    Actor_PushController(oldObject, 9, params + 0xf8, 0);
    ((CWaitForControllerParams *) (params + 0xF8))->duration = 0;
    Actor_PushController(oldObject, 8, params + 0xf8, 0);
    ((CAnimationControllerParams *) (params + 0x34))->animId = 0x55;
    Actor_PushController((void *) ((CGuisseppiController *) self)->actor, 3, params + 0x34, self);
    *(Actor **) (params + 0xec)                             = oldObject;
    ((CMessageControllerParams *) (params + 0xDC))->message = 2;
    Actor_PushController((void *) ((CGuisseppiController *) self)->actor, 0x21, params + 0xdc, self);
    *(Actor **) (params + 0xec) = newObject;
    Actor_PushController((void *) ((CGuisseppiController *) self)->actor, 0x21, params + 0xdc, self);
    ((MsgPos *) (params + 0x70))->pos = ((Actor *) ((CGuisseppiController *) self)->targetObject)->GetPos();
    Actor_PushController((void *) ((CGuisseppiController *) self)->actor, 0x10, params + 0x70, self);
    ((Msg1b *) (params + 0x0))->pos = oldObject->GetPos();
    ((Msg1b *) (params + 0x0))->a   = Fx32(0xf000);
    Actor_PushController((void *) ((CGuisseppiController *) self)->actor, 0x1b, params + 0x0, self);
    Actor_PlayAnim((void *) ((CGuisseppiController *) self)->actor,
                   CActor_GetBasicAnim((void *) ((CGuisseppiController *) self)->actor, 0), 0, 1, 0);
    ControllerParams_Dtor(params + 0xdc);
    ControllerParams_Dtor(params + 0xf8);
    ControllerParams_Dtor(params + 0xb8);
    ControllerParams_Dtor(params + 0xa0);
    ControllerParams_Dtor(params + 0x70);
    ControllerParams_Dtor(params + 0x34);
    ControllerParams_Dtor(params + 0x0);
}
}
