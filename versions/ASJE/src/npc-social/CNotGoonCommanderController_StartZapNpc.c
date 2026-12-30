/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CControllerManager_KillByType(u8 *, s32, s32);
extern void CControllerManager_KillChildren(u8 *, void *);
extern void Actor_PushController();
extern void ControllerParams_Dtor(u8 *);
extern void CGradualLookAtControllerParams_Ctor(u8 *);
extern void CWaypointControllerParams_Ctor(u8 *);
extern void CAnimationControllerParams_Ctor(u8 *);
extern void CAttachObjectControllerParams_Ctor(u8 *);
extern void CAttachedObjAnimControllerParams_Ctor(u8 *);
extern void CMessageControllerParams_Ctor(u8 *);
extern u8 *World_FindNearestActor();
extern u8 *gWorld;
extern u8 *gState;

/* Targets the closest available NPC, removes its controller 5, walks up and shoots it with the laser pistol
 * (objects 0x122 and 0x123, animation 0xB3). */
void CNotGoonCommanderController_StartZapNpc(CNotGoonCommanderController *self) {
    u8 params[0x104];
    CActor *target;
    s32 npcState;

    *(s32 *) (params + 0) = 0x015F9000;
    ((u8 *) target)       = World_FindNearestActor(gWorld, *(u8 **) (((u8 *) self) + 4), 2, -1, 0x015F9000, -1, 1);
    if (target == 0) {
        return;
    }
    npcState = *(s32 *) (gState + target->id * 0x2C + 0x21EC);
    if (npcState != 3 && npcState != 5 && npcState != 0 && npcState != 0xA && npcState != 1) {
        return;
    }
    self->victim = target;
    if (self->victim == 0) {
        return;
    }
    CWaypointControllerParams_Ctor(params + 12);
    CAnimationControllerParams_Ctor(params + 64);
    CGradualLookAtControllerParams_Ctor(params + 124);
    CAttachObjectControllerParams_Ctor(params + 172);
    CAttachedObjAnimControllerParams_Ctor(params + 208);
    CControllerManager_KillByType(((u8 *) self->victim) + 0xE0, 5, 1);
    CControllerManager_KillChildren(((u8 *) self->actor) + 0xE0, self);
    CMessageControllerParams_Ctor(params + 232);
    *(u8 **) (params + 256) = *(u8 **) (((u8 *) self) + 0x34);
    *(u8 **) (params + 248) = *(u8 **) (((u8 *) self) + 4);
    Actor_PushController(self->actor, 0x22, params + 172, self);
    ((CAnimationControllerParams *) (params + 0x40))->animId  = 0xB3;
    ((CAnimationControllerParams *) (params + 0x40))->soundId = 0x24D;
    Actor_PushController(self->actor, 3, params + 64, self);
    ((CAttachedObjAnimControllerParams *) (params + 0xD0))->animId = 0xB3;
    Actor_PushController(self->actor, 0x23, params + 208, self);
    ((CAttachObjectControllerParams *) (params + 0xAC))->unk_12 = 0x122;
    ((CAttachObjectControllerParams *) (params + 0xAC))->unk_10 = 0x123;
    Actor_PushController(self->actor, 0x22, params + 172, self);
    ((CMessageControllerParams *) (params + 0xE8))->message = 0x24;
    Actor_PushController(self->actor, 0x21, params + 232, self);
    ((CGradualLookAtControllerParams *) (params + 0x7C))->turnAnim = 0x135;
    *(u8 **) (params + 164)                                        = *(u8 **) (((u8 *) self) + 0x34);
    Actor_PushController(self->actor, 0x10, params + 124, self);
    ((CWaypointControllerParams *) (params + 0xC))->walkAnim      = 3;
    *(s32 *) (params + 4)                                         = 0xC000;
    *(s32 *) (params + 8)                                         = 0xC000;
    ((CWaypointControllerParams *) (params + 0xC))->arrivalRadius = 0xC000;
    *(u8 **) (params + 40)                                        = *(u8 **) (((u8 *) self) + 0x34);
    Actor_PushController(self->actor, 0x1B, params + 12, self);
    ((CAnimationControllerParams *) (params + 0x40))->animId  = 0;
    ((CAnimationControllerParams *) (params + 0x40))->soundId = -1;
    ((CAnimationControllerParams *) (params + 0x40))->looping = 1;
    Actor_PushController(self->victim, 3, params + 64, 0);
    ControllerParams_Dtor(params + 232);
    ControllerParams_Dtor(params + 208);
    ControllerParams_Dtor(params + 172);
    ControllerParams_Dtor(params + 124);
    ControllerParams_Dtor(params + 64);
    ControllerParams_Dtor(params + 12);
}
