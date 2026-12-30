/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CWaypointControllerParams_Ctor(void *);
M2C_UNK CAnimationControllerParams_Ctor(void *);
M2C_UNK CGradualLookAtControllerParams_Ctor(void *);
M2C_UNK CControllerManager_KillByType(void *, s32, s32);
M2C_UNK CControllerManager_KillChildren(void *, void *);
M2C_UNK CMessageControllerParams_Ctor(void *);
M2C_UNK Actor_PushController();
M2C_UNK ControllerParams_Dtor(void *);
s32 CGoonController_GetSound(void *, s32);
s32 CGoonController_GetGoonType(void *);
void CGoonController_XizzleHarassNpc(u8 *arg0, s32 arg1);

/* Attacks NPC target: removes its controller 5, walks up to it, scares it (message 0x24), plays 0x75 and 0x76,
 * then releases it (message 0x23). */
void CGoonController_StartHarassNpc(CGoonController *self, s32 target) {
    u8 params[0xC4];
    s32 sound;

    if (CGoonController_GetGoonType(self) == 4) {
        CGoonController_XizzleHarassNpc(((u8 *) self), target);
        return;
    }
    CWaypointControllerParams_Ctor(params + 0x08);
    CAnimationControllerParams_Ctor(params + 0x3C);
    CGradualLookAtControllerParams_Ctor(params + 0x78);
    *(s32 *) (((u8 *) self) + 0x44) = target;
    CControllerManager_KillByType((void *) (target + 0xE0), 5, 1);
    CControllerManager_KillChildren(((u8 *) self->actor) + 0xE0, self);
    CMessageControllerParams_Ctor(params + 0xA8);
    ((CMessageControllerParams *) (params + 0xA8))->argument  = target;
    ((CMessageControllerParams *) (params + 0xA8))->recipient = (s32) self->actor;
    ((CMessageControllerParams *) (params + 0xA8))->message   = 0x23;
    Actor_PushController((s32) self->actor, 0x21, params + 0xA8, self);
    if (CGoonController_GetGoonType(self) != 3) {
        ((CAnimationControllerParams *) (params + 0x3C))->animId  = 0x76;
        sound                                                     = CGoonController_GetSound(self, 0);
        ((CAnimationControllerParams *) (params + 0x3C))->soundId = sound;
        Actor_PushController((s32) self->actor, 3, params + 0x3C, self);
    }
    ((CAnimationControllerParams *) (params + 0x3C))->animId  = 0x75;
    sound                                                     = CGoonController_GetSound(self, 1);
    ((CAnimationControllerParams *) (params + 0x3C))->soundId = sound;
    Actor_PushController((s32) self->actor, 3, params + 0x3C, self);
    ((CMessageControllerParams *) (params + 0xA8))->message = 0x24;
    Actor_PushController((s32) self->actor, 0x21, params + 0xA8, self);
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
    ControllerParams_Dtor(params + 0xA8);
    ControllerParams_Dtor(params + 0x78);
    ControllerParams_Dtor(params + 0x3C);
    ControllerParams_Dtor(params + 0x08);
}
