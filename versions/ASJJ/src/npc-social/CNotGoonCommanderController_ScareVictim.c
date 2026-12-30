/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CAnimationControllerParams_Ctor(void *p);
extern void CGradualLookAtControllerParams_Ctor(void *p);
extern void Actor_PushController(s32 a, s32 b, void *c, s32 d);
extern void ControllerParams_Dtor(void *p);

/* Message 0x24: makes the victim victim play animations 0x12 then 0x13 and turns it toward Xizzle; returns 0. */
s32 CNotGoonCommanderController_ScareVictim(CNotGoonCommanderController *self, s32 victim) {
    u8 buf0[0x3C];
    u8 buf1[0x30];

    CAnimationControllerParams_Ctor(buf0);
    CGradualLookAtControllerParams_Ctor(buf1);
    ((CAnimationControllerParams *) buf0)->animId  = 0x13;
    ((CAnimationControllerParams *) buf0)->looping = 1;
    Actor_PushController(victim, 3, buf0, 0);
    ((CAnimationControllerParams *) buf0)->animId = 0x12;
    Actor_PushController(victim, 3, buf0, 0);
    ((CGradualLookAtControllerParams *) buf1)->targetActor = (s32) self->actor;
    ((CGradualLookAtControllerParams *) buf1)->turnAnim    = 0x135;
    Actor_PushController(victim, 0x10, buf1, 0);
    ControllerParams_Dtor(buf1);
    ControllerParams_Dtor(buf0);
    return 0;
}
