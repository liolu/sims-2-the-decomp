/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CControllerManager_KillChildren(s32, void *);
void *CAnimationControllerParams_Ctor(void *);
void *CAttachedObjAnimControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void Actor_PushController(s32, s32, void *, void *);
s32 CGoonController_GetSound(void *, s32);
u32 CGoonController_GetGoonType(void *);
void ControllerParams_Dtor(void *);

/* Message 0x45: enemy stunned, attaches the effect of its gang (objects 0x10F to 0x113) and plays animation 0x78
 * several times. */
s32 CGoonController_OnStunned(CGoonController *self) {
    u8 params[0x78];
    u32 goonType;

    CControllerManager_KillChildren((s32) self->actor + 0xE0, self);
    CAnimationControllerParams_Ctor(params);
    CAttachedObjAnimControllerParams_Ctor(params + 0x3C);
    CAttachObjectControllerParams_Ctor(params + 0x54);
    Actor_PushController((s32) self->actor, 0x22, params + 0x54, 0);
    ((CAnimationControllerParams *) params)->unk_34 = 1;
    ((CAnimationControllerParams *) params)->animId = 0x78;
    Actor_PushController((s32) self->actor, 3, params, self);
    ((CAnimationControllerParams *) params)->animId = 0x78;
    Actor_PushController((s32) self->actor, 3, params, self);
    ((CAnimationControllerParams *) params)->animId = 0x78;
    Actor_PushController((s32) self->actor, 3, params, self);
    ((CAnimationControllerParams *) params)->animId = 0x78;
    Actor_PushController((s32) self->actor, 3, params, self);
    ((CAnimationControllerParams *) params)->animId  = 0x78;
    ((CAnimationControllerParams *) params)->soundId = CGoonController_GetSound(self, 6);
    Actor_PushController((s32) self->actor, 3, params, self);
    self->isStunned                                                 = 1;
    ((CAttachedObjAnimControllerParams *) (params + 0x3C))->looping = 1;
    ((CAttachedObjAnimControllerParams *) (params + 0x3C))->animId  = 0x7F;
    Actor_PushController((s32) self->actor, 0x23, params + 0x3C, 0);
    goonType = CGoonController_GetGoonType(self);
    switch (goonType) {
        case 2:
            ((CAttachObjectControllerParams *) (params + 0x54))->unk_10 = 0x110;
            break;
        case 1:
        case 5:
            ((CAttachObjectControllerParams *) (params + 0x54))->unk_10 = 0x111;
            break;
        case 3:
            ((CAttachObjectControllerParams *) (params + 0x54))->unk_10 = 0x113;
            break;
        default:
        case 0:
        case 4:
            ((CAttachObjectControllerParams *) (params + 0x54))->unk_10 = 0x10F;
            break;
    }
    ((CAttachObjectControllerParams *) (params + 0x54))->animId = 0xC8;
    Actor_PushController((s32) self->actor, 0x22, params + 0x54, 0);
    ControllerParams_Dtor(params + 0x54);
    ControllerParams_Dtor(params + 0x3C);
    ControllerParams_Dtor(params);
    return 0;
}
