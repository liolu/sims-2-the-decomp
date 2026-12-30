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

struct MsgD {
    u8 base[0x10];
    Vec3 pos;
    Fx32 scale;
};

extern "C" {
void CCoreStateControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CMoveToControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void CAttachedObjAnimControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void ModelAnim_Freeze(void *);
void ModelAnim_Stop(void *);
void Actor_PushController(void *, s32, void *, void *);
void ControllerParams_Dtor(void *);

/* Queues the reading sequence for the Sim (sim): approach, take the letter self in hand, play animation 0x50, then
 * send 0x36 which shows the text. */
s32 CLetterController_StartReading(u8 *self, u8 *sim) {
    u8 params[0x128];

    CCoreStateControllerParams_Ctor(params + 0x0);
    CAnimationControllerParams_Ctor(params + 0x1c);
    CMessageControllerParams_Ctor(params + 0x58);
    CMoveToControllerParams_Ctor(params + 0x74);
    CAttachObjectControllerParams_Ctor(params + 0xa0);
    CAttachedObjAnimControllerParams_Ctor(params + 0xc4);
    CWaitForControllerParams_Ctor(params + 0xdc);
    ModelAnim_Freeze((u8 *) &((CActor *) sim)->model);
    ModelAnim_Stop((u8 *) &((CActor *) sim)->model);
    ((CAttachObjectControllerParams *) (params + 0xA0))->unk_14 = 0;
    Actor_PushController(sim, 0x22, params + 0xa0, self);
    ((CMessageControllerParams *) (params + 0x58))->recipient = (s32) ((CLetterController *) self)->actor;
    ((CMessageControllerParams *) (params + 0x58))->message   = 0x20;
    *(u8 **) (params + 0x70)                                  = sim;
    Actor_PushController(sim, 0x21, params + 0x58, self);
    ((CWaitForControllerParams *) (params + 0xDC))->waitAnim = 0x2c;
    ((CWaitForControllerParams *) (params + 0xDC))->duration = 0;
    ((CWaitForControllerParams *) (params + 0xDC))->exitKeys = 0;
    Actor_PushController(sim, 8, params + 0xdc, self);
    ((CMessageControllerParams *) (params + 0x58))->recipient = (s32) ((CLetterController *) self)->actor;
    ((CMessageControllerParams *) (params + 0x58))->message   = 0x36;
    *(u8 **) (params + 0x70)                                  = sim;
    Actor_PushController(sim, 0x21, params + 0x58, self);
    ((CAnimationControllerParams *) (params + 0x1C))->animId  = 0x50;
    ((CAnimationControllerParams *) (params + 0x1C))->looping = 0;
    Actor_PushController(sim, 3, params + 0x1c, self);
    ((CAttachObjectControllerParams *) (params + 0xA0))->unk_14 = (s32) ((CLetterController *) self)->actor;
    Actor_PushController(sim, 0x22, params + 0xa0, self);
    ((MsgD *) (params + 0x74))->scale = Fx32(0x1000);
    ((MsgD *) (params + 0x74))->pos   = ((Actor *) ((CLetterController *) self)->actor)->GetPos();
    Actor_PushController(sim, 6, params + 0x74, self);
    ControllerParams_Dtor(params + 0xdc);
    ControllerParams_Dtor(params + 0xc4);
    ControllerParams_Dtor(params + 0xa0);
    ControllerParams_Dtor(params + 0x74);
    ControllerParams_Dtor(params + 0x58);
    ControllerParams_Dtor(params + 0x1c);
    ControllerParams_Dtor(params + 0x0);
    return 0;
}
}
