/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gState;
extern GameWorld *gWorld;
extern void CAnimationControllerParams_Ctor(void *p);
extern void CAttachedObjAnimControllerParams_Ctor(void *p);
extern void CAttachObjectControllerParams_Ctor(void *p);
extern void CMessageControllerParams_Ctor(void *p);
extern void CWeatherControllerParams_Ctor(void *p);
extern void State_SetFlag(u8 *a, s32 b, s32 c);
extern void Actor_PushController(u8 *o, s32 a, void *p, s32 b);
extern s32 CActorHero_GetVoiceSound(s32 a, s32 b);
extern void CFailureController_PlayFailureAnim(u8 *a);
extern void ControllerParams_Dtor(void *p);

/* Failures 1, 5 and 7, probably an arrest: cage 0x112 ("Surrender Cell"), State flag 0x31 if money reaches 200,
 * else 0x32, then destination +0x2C. */
void CFailureController_StartArrest(CFailureController *self) {
    u8 paramsBuffer[0xb8];
    u8 *state;

    CAnimationControllerParams_Ctor(paramsBuffer + 0x8);
    CAttachedObjAnimControllerParams_Ctor(paramsBuffer + 0x44);
    CAttachObjectControllerParams_Ctor(paramsBuffer + 0x5c);
    CMessageControllerParams_Ctor(paramsBuffer + 0x80);
    CWeatherControllerParams_Ctor(paramsBuffer + 0x9c);
    state = *(u8 **) &gState;
    if (*(s32 *) (state + 0x2f60) >= 200) {
        State_SetFlag(state, 0x31, 1);
    } else {
        State_SetFlag(state, 0x32, 1);
    }
    Actor_PushController(*(u8 **) (((u8 *) self) + 4), 0x34, paramsBuffer + 0x9c, 0);
    ((CMessageControllerParams *) (paramsBuffer + 0x80))->message   = 0x4b;
    ((CMessageControllerParams *) (paramsBuffer + 0x80))->recipient = (s32) self->actor;
    ((CMessageControllerParams *) (paramsBuffer + 0x80))->argument  = self->destination;
    Actor_PushController(*(u8 **) (((u8 *) self) + 4), 0x21, paramsBuffer + 0x80, 0);
    ((CAttachedObjAnimControllerParams *) (paramsBuffer + 0x44))->animId     = 0x7f;
    ((CAttachedObjAnimControllerParams *) (paramsBuffer + 0x44))->hand       = 0;
    ((CAttachedObjAnimControllerParams *) (paramsBuffer + 0x44))->waitForEnd = 1;
    Actor_PushController(*(u8 **) (((u8 *) self) + 4), 0x23, paramsBuffer + 0x44, 0);
    ((CAttachObjectControllerParams *) (paramsBuffer + 0x5C))->unk_10 = 0x112;
    ((CAttachObjectControllerParams *) (paramsBuffer + 0x5C))->animId = 200;
    Actor_PushController(*(u8 **) (((u8 *) self) + 4), 0x22, paramsBuffer + 0x5c, 0);
    if (self->cause != 5) {
        ((CAnimationControllerParams *) (paramsBuffer + 0x8))->animId  = 0x13;
        ((CAnimationControllerParams *) (paramsBuffer + 0x8))->looping = 1;
        Actor_PushController(*(u8 **) (((u8 *) self) + 4), 3, paramsBuffer + 0x8, 0);
        ((CAnimationControllerParams *) (paramsBuffer + 0x8))->animId  = 0x12;
        ((CAnimationControllerParams *) (paramsBuffer + 0x8))->looping = 0;
        ((CAnimationControllerParams *) (paramsBuffer + 0x8))->soundId = CActorHero_GetVoiceSound((s32) gWorld->player, 8);
        Actor_PushController(*(u8 **) (((u8 *) self) + 4), 3, paramsBuffer + 0x8, 0);
    }
    ((CWeatherControllerParams *) (paramsBuffer + 0x9C))->targetType = 9;
    *(s32 *) (paramsBuffer + 0x0)                                    = 0x88;
    *(s32 *) (paramsBuffer + 0x4)                                    = 0x88;
    ((CWeatherControllerParams *) (paramsBuffer + 0x9C))->speed      = 0x88;
    Actor_PushController(*(u8 **) (((u8 *) self) + 4), 0x34, paramsBuffer + 0x9c, 0);
    CFailureController_PlayFailureAnim(((u8 *) self));
    ControllerParams_Dtor(paramsBuffer + 0x9c);
    ControllerParams_Dtor(paramsBuffer + 0x80);
    ControllerParams_Dtor(paramsBuffer + 0x5c);
    ControllerParams_Dtor(paramsBuffer + 0x44);
    ControllerParams_Dtor(paramsBuffer + 0x8);
}
