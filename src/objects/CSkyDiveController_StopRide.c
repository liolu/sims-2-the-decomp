/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern void CControllerManager_KillByType(void *p, s32 a, s32 b);
extern void CCoreStateControllerParams_Ctor(void *p);
extern void Actor_PushController(void *o, s32 id, void *buf, void *x);
extern void CActorFlagControllerParams_Ctor(void *p);
extern void CAnimationControllerParams_Ctor(void *p);
extern void CSFXControllerParams_Ctor(void *p);
extern void ControllerParams_Dtor(void *p);

/* Ends the flight of the Sim sim: removes its wait, cuts the sound, plays exit animation 0x3B, animates the
 * machine (0x27) and restores the shadow. */
void CSkyDiveController_StopRide(CSkyDiveController *self, u8 *sim) {
    u8 coreParams[0x1C];
    u8 flagParams[0x1C];
    u8 animParams[0x3C];
    u8 sfxParams[0x28];

    CControllerManager_KillByType(sim + 0xE0, 8, 1);
    CCoreStateControllerParams_Ctor(coreParams);
    ((CCoreStateControllerParams *) coreParams)->menuState = 0;
    Actor_PushController(sim, 0x26, coreParams, self);
    CActorFlagControllerParams_Ctor(flagParams);
    ((CActorFlagControllerParams *) flagParams)->flagMask = 0x800000;
    Actor_PushController(sim, 0x36, flagParams, 0);
    CAnimationControllerParams_Ctor(animParams);
    ((CAnimationControllerParams *) animParams)->animId      = 0x27;
    ((CAnimationControllerParams *) animParams)->targetActor = (s32) self->actor;
    ((CAnimationControllerParams *) animParams)->looping     = 0;
    Actor_PushController(sim, 3, animParams, 0);
    ((CAnimationControllerParams *) animParams)->animId      = 0x3B;
    ((CAnimationControllerParams *) animParams)->targetActor = 0;
    ((CAnimationControllerParams *) animParams)->looping     = 0;
    Actor_PushController(sim, 3, animParams, 0);
    CSFXControllerParams_Ctor(sfxParams);
    ((CSFXControllerParams *) sfxParams)->soundId = 0xDB;
    Actor_PushController(sim, 0x2D, sfxParams, 0);
    ((CSFXControllerParams *) sfxParams)->soundId   = 0x2A0;
    ((CSFXControllerParams *) sfxParams)->handlePtr = (u8 *) self + 0x28;
    Actor_PushController(sim, 0x2D, sfxParams, 0);
    ((CAnimationControllerParams *) animParams)->animId      = 0x2A;
    ((CAnimationControllerParams *) animParams)->targetActor = (s32) self->actor;
    ((CAnimationControllerParams *) animParams)->looping     = 1;
    Actor_PushController(sim, 3, animParams, 0);
    ControllerParams_Dtor(sfxParams);
    ControllerParams_Dtor(animParams);
    ControllerParams_Dtor(flagParams);
    ControllerParams_Dtor(coreParams);
}
