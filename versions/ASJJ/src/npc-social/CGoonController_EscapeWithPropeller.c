/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CAnimationControllerParams_Ctor(void *);
extern void CAttachObjectControllerParams_Ctor(void *);
extern void CAttachedObjAnimControllerParams_Ctor(void *);
extern void CKillControllerParams_Ctor(void *);
extern void Actor_PushController(s32, s32, void *, void *);
extern s32 CGoonController_GetSound(void *, s32);
extern void ControllerParams_Dtor(void *);

/* Robot escape: takes out a propeller (object 0x11B), plays animations 0x79 to 0x7E and removes the enemy; sets
 * +0x40. */
void CGoonController_EscapeWithPropeller(CGoonController *self) {
    u8 animParams[0x3C];
    u8 attachParams[0x24];
    u8 objAnimParams[0x18];
    u8 killParams[0x18];

    self->isEscaping = 1;
    CAnimationControllerParams_Ctor(animParams);
    CAttachObjectControllerParams_Ctor(attachParams);
    CAttachedObjAnimControllerParams_Ctor(objAnimParams);
    CKillControllerParams_Ctor(killParams);
    Actor_PushController((s32) self->actor, 0x1E, killParams, self);
    Actor_PushController((s32) self->actor, 0x22, attachParams, self);
    ((CAnimationControllerParams *) animParams)->animId      = 0x7E;
    ((CAnimationControllerParams *) animParams)->soundId     = CGoonController_GetSound(self, 2);
    ((CAnimationControllerParams *) animParams)->targetActor = (s32) self->actor;
    Actor_PushController((s32) self->actor, 3, animParams, self);
    ((CAttachedObjAnimControllerParams *) objAnimParams)->looping = 1;
    ((CAttachedObjAnimControllerParams *) objAnimParams)->animId  = 0x7E;
    Actor_PushController((s32) self->actor, 0x23, objAnimParams, self);
    ((CAttachedObjAnimControllerParams *) objAnimParams)->looping = 1;
    ((CAttachedObjAnimControllerParams *) objAnimParams)->animId  = 0xC9;
    Actor_PushController((s32) self->actor, 0x23, objAnimParams, self);
    ((CAnimationControllerParams *) animParams)->soundId = -1;
    ((CAnimationControllerParams *) animParams)->animId  = 0x7D;
    Actor_PushController((s32) self->actor, 3, animParams, self);
    ((CAttachedObjAnimControllerParams *) objAnimParams)->animId  = 0xC8;
    ((CAttachedObjAnimControllerParams *) objAnimParams)->looping = 0;
    Actor_PushController((s32) self->actor, 0x23, objAnimParams, self);
    ((CAttachObjectControllerParams *) attachParams)->unk_10 = 0x11B;
    ((CAttachObjectControllerParams *) attachParams)->animId = 0x7D;
    Actor_PushController((s32) self->actor, 0x22, attachParams, self);
    ((CAnimationControllerParams *) animParams)->soundId = -1;
    ((CAnimationControllerParams *) animParams)->animId  = 0x7A;
    Actor_PushController((s32) self->actor, 3, animParams, self);
    ((CAnimationControllerParams *) animParams)->soundId = CGoonController_GetSound(self, 3);
    ((CAnimationControllerParams *) animParams)->animId  = 0x79;
    Actor_PushController((s32) self->actor, 3, animParams, self);
    ControllerParams_Dtor(killParams);
    ControllerParams_Dtor(objAnimParams);
    ControllerParams_Dtor(attachParams);
    ControllerParams_Dtor(animParams);
}
