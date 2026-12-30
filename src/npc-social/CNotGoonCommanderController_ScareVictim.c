/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CAnimationControllerParams_Ctor(void *);
extern void CGradualLookAtControllerParams_Ctor(void *);
extern s32 Actor_PushController(void *, s32, void *, s32);
extern void ControllerParams_Dtor(void *);

/* Message 0x24: makes the victim victim play animations 0x12 then 0x13 and turns it toward Xizzle; returns 0. */
s32 CNotGoonCommanderController_ScareVictim(CNotGoonCommanderController *self, void *victim) {
    u8 animParams[0x3C];
    u8 lookParams[0x30];

    CAnimationControllerParams_Ctor(animParams);
    CGradualLookAtControllerParams_Ctor(lookParams);
    ((CAnimationControllerParams *) animParams)->animId  = 0x13;
    ((CAnimationControllerParams *) animParams)->looping = 1;
    Actor_PushController(victim, 3, animParams, 0);
    ((CAnimationControllerParams *) animParams)->animId = 0x12;
    Actor_PushController(victim, 3, animParams, 0);
    ((CGradualLookAtControllerParams *) lookParams)->targetActor = (s32) self->actor;
    ((CGradualLookAtControllerParams *) lookParams)->turnAnim    = 0x135;
    Actor_PushController(victim, 0x10, lookParams, 0);
    ControllerParams_Dtor(lookParams);
    ControllerParams_Dtor(animParams);
    return 0;
}
