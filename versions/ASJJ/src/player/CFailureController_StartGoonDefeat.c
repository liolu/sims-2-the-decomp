/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern s32 CActorHero_GetVoiceSound(s32, s32);
extern void Actor_PushController(s32, s32, void *, s32);
extern void ControllerParams_Dtor(void *);
extern void CAnimationControllerParams_Ctor(void *);
extern void CMessageControllerParams_Ctor(void *);
extern void CFailureController_PlayFailureAnim(void *);
extern GameWorld *gWorld;

/* Failure 8, started when a goon beats the player: collapse, animation 0x6B with voice 0xE, then sends the player
 * to destination +0x2C. */
void CFailureController_StartGoonDefeat(CFailureController *self) {
    u8 paramsBuffer[88];

    CAnimationControllerParams_Ctor(paramsBuffer + 0);
    CMessageControllerParams_Ctor(paramsBuffer + 60);
    ((CMessageControllerParams *) (paramsBuffer + 0x3C))->message   = 0x4B;
    ((CMessageControllerParams *) (paramsBuffer + 0x3C))->recipient = (s32) self->actor;
    ((CMessageControllerParams *) (paramsBuffer + 0x3C))->argument  = self->destination;
    Actor_PushController((s32) self->actor, 0x21, paramsBuffer + 60, 0);
    ((CAnimationControllerParams *) paramsBuffer)->animId  = 0x6B;
    ((CAnimationControllerParams *) paramsBuffer)->looping = 0;
    ((CAnimationControllerParams *) paramsBuffer)->soundId = CActorHero_GetVoiceSound((s32) gWorld->player, 0xE);
    Actor_PushController((s32) self->actor, 3, paramsBuffer + 0, 0);
    CFailureController_PlayFailureAnim(self);
    ControllerParams_Dtor(paramsBuffer + 60);
    ControllerParams_Dtor(paramsBuffer + 0);
}
