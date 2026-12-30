/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct MsgH {
    u8 base[0x10];
    Fx32 a;
    s32 b;
};

extern "C" {
void CAnimationControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void CAttachedObjAnimControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CWeatherControllerParams_Ctor(void *);
void CSFXControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
s32 CActorHero_GetVoiceSound(void *, s32);
void CFailureController_PlayFailureAnim(u8 *);
void ControllerParams_Dtor(void *);
extern GameWorld *gWorld;
extern GameState *gState;

/* Failure 0: abduction by alien beam (object 0x11E, sound 0x254), sends the player to destination +0x2C, then
 * slowed walk for 60 seconds (State+0x3C). */
void CFailureController_StartAbduction(u8 *self) {
    u8 paramsBuffer[0xd8];

    CAnimationControllerParams_Ctor(paramsBuffer + 0x0);
    CAttachObjectControllerParams_Ctor(paramsBuffer + 0x3c);
    CAttachedObjAnimControllerParams_Ctor(paramsBuffer + 0x60);
    CMessageControllerParams_Ctor(paramsBuffer + 0x78);
    CWeatherControllerParams_Ctor(paramsBuffer + 0x94);
    CSFXControllerParams_Ctor(paramsBuffer + 0xb0);
    Actor_PushController((void *) ((CFailureController *) self)->actor, 0x34, paramsBuffer + 0x94, 0);
    ((CMessageControllerParams *) (paramsBuffer + 0x78))->message   = 0x4b;
    ((CMessageControllerParams *) (paramsBuffer + 0x78))->recipient = (s32) ((CFailureController *) self)->actor;
    ((CMessageControllerParams *) (paramsBuffer + 0x78))->argument  = ((CFailureController *) self)->destination;
    Actor_PushController((void *) ((CFailureController *) self)->actor, 0x21, paramsBuffer + 0x78, 0);
    ((CAnimationControllerParams *) paramsBuffer)->animId     = 0x69;
    ((CAnimationControllerParams *) paramsBuffer)->soundId    = CActorHero_GetVoiceSound((void *) gWorld->player, 5);
    ((CAnimationControllerParams *) paramsBuffer)->soundDelay = 0x3c;
    Actor_PushController((void *) ((CFailureController *) self)->actor, 3, paramsBuffer + 0x0, 0);
    ((CAttachedObjAnimControllerParams *) (paramsBuffer + 0x60))->hand   = 0;
    ((CAttachedObjAnimControllerParams *) (paramsBuffer + 0x60))->animId = 0xc8;
    Actor_PushController((void *) ((CFailureController *) self)->actor, 0x23, paramsBuffer + 0x60, 0);
    ((CAttachObjectControllerParams *) (paramsBuffer + 0x3C))->unk_10 = 0x11e;
    ((CAttachObjectControllerParams *) (paramsBuffer + 0x3C))->animId = 0x86;
    Actor_PushController((void *) ((CFailureController *) self)->actor, 0x22, paramsBuffer + 0x3c, 0);
    ((CSFXControllerParams *) (paramsBuffer + 0xB0))->musicId = 0x1d;
    Actor_PushController((void *) ((CFailureController *) self)->actor, 0x2d, paramsBuffer + 0xb0, 0);
    ((CSFXControllerParams *) (paramsBuffer + 0xB0))->soundId = 0x254;
    Actor_PushController((void *) ((CFailureController *) self)->actor, 0x2d, paramsBuffer + 0xb0, 0);
    ((MsgH *) (paramsBuffer + 0x94))->b = 9;
    ((MsgH *) (paramsBuffer + 0x94))->a = Fx32(0x88);
    Actor_PushController((void *) ((CFailureController *) self)->actor, 0x34, paramsBuffer + 0x94, 0);
    CFailureController_PlayFailureAnim(self);
    gState->unk_3C = gState->now + 0x3c;
    ControllerParams_Dtor(paramsBuffer + 0xb0);
    ControllerParams_Dtor(paramsBuffer + 0x94);
    ControllerParams_Dtor(paramsBuffer + 0x78);
    ControllerParams_Dtor(paramsBuffer + 0x60);
    ControllerParams_Dtor(paramsBuffer + 0x3c);
    ControllerParams_Dtor(paramsBuffer + 0x0);
}
}
