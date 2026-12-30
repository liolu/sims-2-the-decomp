/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CAnimationControllerParams_Ctor(void *);
extern void CAttachObjectControllerParams_Ctor(void *);
extern void CAttachedObjAnimControllerParams_Ctor(void *);
extern void CKillControllerParams_Ctor(void *);
extern void CMoveToControllerParams_Ctor(void *);
extern void ControllerParams_Dtor(void *);
extern void Actor_PushController();
extern s16 CGoonController_GetSound(void *, s32);

/* Alien escape: teleport effect (object 0x116), animations 0x79, 0x7A, 0x81 and 0x82, then removes the enemy. */
void CGoonController_EscapeByTeleport(CGoonController *self) {
    u8 animParams[0x3C];
    u8 attachParams[0x24];
    u8 objAnimParams[0x18];
    u8 killParams[0x18];
    u8 moveParams[0x30];

    CAnimationControllerParams_Ctor(animParams);
    CAttachObjectControllerParams_Ctor(attachParams);
    CAttachedObjAnimControllerParams_Ctor(objAnimParams);
    CKillControllerParams_Ctor(killParams);
    CMoveToControllerParams_Ctor(moveParams);
    Actor_PushController(self->actor, 0x1E, killParams, 0);
    Actor_PushController(self->actor, 0x22, attachParams, 0);
    ((CAnimationControllerParams *) animParams)->animId = 0x82;
    ((CAnimationControllerParams *) animParams)->animId = CGoonController_GetSound(self, 2);
    Actor_PushController(self->actor, 3, animParams, 0);
    ((CAttachedObjAnimControllerParams *) objAnimParams)->animId = 0x82;
    Actor_PushController(self->actor, 0x23, objAnimParams, 0);
    ((CAttachedObjAnimControllerParams *) objAnimParams)->animId  = 0xC9;
    ((CAttachedObjAnimControllerParams *) objAnimParams)->looping = 1;
    Actor_PushController(self->actor, 0x23, objAnimParams, 0);
    ((CAnimationControllerParams *) animParams)->soundId = -1;
    ((CAnimationControllerParams *) animParams)->animId  = 0x81;
    Actor_PushController(self->actor, 3, animParams, 0);
    ((CAttachedObjAnimControllerParams *) objAnimParams)->animId = 0xC8;
    Actor_PushController(self->actor, 0x23, objAnimParams, 0);
    ((CAttachObjectControllerParams *) attachParams)->unk_10 = 0x116;
    ((CAttachObjectControllerParams *) attachParams)->animId = 0x81;
    Actor_PushController(self->actor, 0x22, attachParams, 0);
    ((CAnimationControllerParams *) animParams)->soundId = -1;
    ((CAnimationControllerParams *) animParams)->animId  = 0x7A;
    Actor_PushController(self->actor, 3, animParams, 0);
    ((CAnimationControllerParams *) animParams)->soundId = (s32) CGoonController_GetSound(self, 3);
    ((CAnimationControllerParams *) animParams)->animId  = 0x79;
    Actor_PushController(self->actor, 3, animParams, 0);
    ControllerParams_Dtor(moveParams);
    ControllerParams_Dtor(killParams);
    ControllerParams_Dtor(objAnimParams);
    ControllerParams_Dtor(attachParams);
    ControllerParams_Dtor(animParams);
}
