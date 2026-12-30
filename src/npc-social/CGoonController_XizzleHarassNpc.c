/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CWaypointControllerParams_Ctor(void *);
M2C_UNK CAnimationControllerParams_Ctor(void *);
M2C_UNK CGradualLookAtControllerParams_Ctor(void *);
M2C_UNK CAttachObjectControllerParams_Ctor(void *);
M2C_UNK CAttachedObjAnimControllerParams_Ctor(void *);
M2C_UNK CControllerManager_KillByType(void *, s32, s32);
M2C_UNK CControllerManager_KillChildren(void *, void *);
M2C_UNK CMessageControllerParams_Ctor(void *);
M2C_UNK Actor_PushController();
M2C_UNK ControllerParams_Dtor(void *);
s32 CGoonController_GetSound(void *, s32);

/* Xizzle version of the NPC attack: takes out the laser pistol (objects 0x122 and 0x123), plays animation 0xB3,
 * then releases the victim. */
void CGoonController_XizzleHarassNpc(CGoonController *self, s32 target) {
    u8 params[0x104];
    s32 sound;

    CWaypointControllerParams_Ctor(params + 0x08);
    CAnimationControllerParams_Ctor(params + 0x3C);
    CGradualLookAtControllerParams_Ctor(params + 0x78);
    CAttachObjectControllerParams_Ctor(params + 0xA8);
    CAttachedObjAnimControllerParams_Ctor(params + 0xCC);
    *(s32 *) ((u8 *) ((CController *) self) + 0x44) = target;
    CControllerManager_KillByType((void *) (target + 0xE0), 5, 1);
    CControllerManager_KillChildren(((u8 *) self->actor) + 0xE0, self);
    CMessageControllerParams_Ctor(params + 0xE4);
    ((CMessageControllerParams *) (params + 0xE4))->argument  = target;
    ((CMessageControllerParams *) (params + 0xE4))->recipient = (s32) self->actor;
    ((CMessageControllerParams *) (params + 0xE4))->message   = 0x23;
    Actor_PushController((s32) self->actor, 0x21, params + 0xE4, self);
    Actor_PushController((s32) self->actor, 0x22, params + 0xA8, self);
    ((CAnimationControllerParams *) (params + 0x3C))->animId  = 0xB3;
    sound                                                     = CGoonController_GetSound(self, 1);
    ((CAnimationControllerParams *) (params + 0x3C))->soundId = sound;
    Actor_PushController((s32) self->actor, 3, params + 0x3C, self);
    ((CAttachedObjAnimControllerParams *) (params + 0xCC))->animId = 0xB3;
    Actor_PushController((s32) self->actor, 0x23, params + 0xCC, self);
    ((CAttachObjectControllerParams *) (params + 0xA8))->unk_12 = 0x122;
    ((CAttachObjectControllerParams *) (params + 0xA8))->unk_10 = 0x123;
    Actor_PushController((s32) self->actor, 0x22, params + 0xA8, self);
    ((CMessageControllerParams *) (params + 0xE4))->message = 0x24;
    Actor_PushController((s32) self->actor, 0x21, params + 0xE4, self);
    ((CGradualLookAtControllerParams *) (params + 0x78))->targetActor = target;
    ((CGradualLookAtControllerParams *) (params + 0x78))->turnAnim    = 0x135;
    Actor_PushController((s32) self->actor, 0x10, params + 0x78, self);
    ((CWaypointControllerParams *) (params + 0x8))->walkAnim      = 3;
    ((CWaypointControllerParams *) (params + 0x8))->unk_1C        = target;
    *(s32 *) (params + 0x00)                                      = 0xC000;
    *(s32 *) (params + 0x04)                                      = 0xC000;
    ((CWaypointControllerParams *) (params + 0x8))->arrivalRadius = 0xC000;
    Actor_PushController((s32) self->actor, 0x1B, params + 0x08, self);
    ((CAnimationControllerParams *) (params + 0x3C))->soundId = -1;
    ((CAnimationControllerParams *) (params + 0x3C))->animId  = 0;
    ((CAnimationControllerParams *) (params + 0x3C))->looping = 1;
    Actor_PushController(target, 3, params + 0x3C, 0);
    ControllerParams_Dtor(params + 0xE4);
    ControllerParams_Dtor(params + 0xCC);
    ControllerParams_Dtor(params + 0xA8);
    ControllerParams_Dtor(params + 0x78);
    ControllerParams_Dtor(params + 0x3C);
    ControllerParams_Dtor(params + 0x08);
}
