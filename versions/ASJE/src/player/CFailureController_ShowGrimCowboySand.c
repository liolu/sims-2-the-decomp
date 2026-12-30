/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CAnimationControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CWeatherControllerParams_Ctor(void *);
void *Mem_New(s32, s32, s32);
void *CActorObject_CtorFromId(void *, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void Actor_PushController(void *, s32, void *, s32);
void Sound_Play(s32);
void ControllerParams_Dtor(void *);

/* Message 0x4D: creates the grim cowboy sand effect (object 0x11D), sound 0xC9, fades the player over 40 frames,
 * then sends them to destination +0x2C. */
void CFailureController_ShowGrimCowboySand(CFailureController *self) {
    u8 animParams[0x3C];
    u8 attachParams[0x24];
    u8 msgParams[0x1C];
    u8 weatherParams[0x1C];
    void *sand;
    s32 cowboy;

    CAnimationControllerParams_Ctor(animParams);
    CAttachObjectControllerParams_Ctor(attachParams);
    CMessageControllerParams_Ctor(msgParams);
    CWeatherControllerParams_Ctor(weatherParams);
    sand = Mem_New(0x214, 0, 4);
    if (sand != 0) {
        sand = CActorObject_CtorFromId(sand, 0x11D);
    }
    self->actor->unk_20 = sand;
    Actor_PlayAnim(sand, 0x85, 0, 1, 0);
    Actor_PlayAnim(sand, 0xC8, 0, 1, 0);
    Actor_PlayAnim(sand, 0xC9, 0, 1, 0);
    ((CMessageControllerParams *) msgParams)->message        = 0x4B;
    ((CMessageControllerParams *) msgParams)->recipient      = (s32) self->actor;
    ((CMessageControllerParams *) msgParams)->argument       = self->destination;
    cowboy                                                   = (s32) self->actor->unk_1C;
    ((CAnimationControllerParams *) animParams)->animId      = 0x84;
    ((CAnimationControllerParams *) animParams)->targetActor = cowboy;
    Actor_PushController((void *) cowboy, 0x34, weatherParams, 0);
    Actor_PushController((void *) cowboy, 0x21, msgParams, 0);
    Actor_PushController((void *) cowboy, 3, animParams, 0);
    Sound_Play(0xC9);
    self->isFading  = 1;
    self->fadeAlpha = 0x28;
    ControllerParams_Dtor(weatherParams);
    ControllerParams_Dtor(msgParams);
    ControllerParams_Dtor(attachParams);
    ControllerParams_Dtor(animParams);
}
