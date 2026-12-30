/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CAnimationControllerParams_Ctor(u8 *);
void CMessageControllerParams_Ctor(u8 *);
void CWeatherControllerParams_Ctor(u8 *);
void CSFXControllerParams_Ctor(u8 *);
void CWaitForControllerParams_Ctor(u8 *);
void *Mem_New(s32, s32, s32);
void *CActorObject_CtorFromId(void *, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void Actor_PushController(void *, s32, u8 *, s32);
void ControllerParams_Dtor(u8 *);

/* Message 0x4C: makes the grim cowboy appear (object 0x11C), changes the weather, plays animation 0x83 then
 * continues with message 0x4D. */
void CFailureController_ShowGrimCowboy(CFailureController *self) {
    u8 paramsBuffer[0xF0];
    void *cowboy;
    CActor *hero;

    CAnimationControllerParams_Ctor(paramsBuffer + 0x8);
    CMessageControllerParams_Ctor(paramsBuffer + 0x44);
    CWeatherControllerParams_Ctor(paramsBuffer + 0x60);
    CSFXControllerParams_Ctor(paramsBuffer + 0x7C);
    CWaitForControllerParams_Ctor(paramsBuffer + 0xA4);
    cowboy = Mem_New(0x214, 0, 4);
    if (cowboy != 0) {
        cowboy = CActorObject_CtorFromId(cowboy, 0x11C);
    }
    hero         = self->actor;
    hero->unk_1C = cowboy;
    Actor_PlayAnim(cowboy, 0x83, 0, 1, 0);
    ((CMessageControllerParams *) (paramsBuffer + 0x44))->message = 0x4D;
    *(u8 **) (paramsBuffer + 0x54)                                = *(u8 **) (((u8 *) self) + 0x4);
    Actor_PushController(self->actor, 0x21, paramsBuffer + 0x44, 0);
    *(void **) (paramsBuffer + 0x28)                              = cowboy;
    ((CAnimationControllerParams *) (paramsBuffer + 0x8))->animId = 0x83;
    Actor_PushController(self->actor, 3, paramsBuffer + 0x8, 0);
    ((CSFXControllerParams *) (paramsBuffer + 0x7C))->musicId = 0x1E;
    Actor_PushController(self->actor, 0x2D, paramsBuffer + 0x7C, 0);
    ((CWeatherControllerParams *) (paramsBuffer + 0x60))->targetType = 9;
    *(s32 *) (paramsBuffer + 0x0)                                    = 0x88;
    *(s32 *) (paramsBuffer + 0x4)                                    = 0x88;
    ((CWeatherControllerParams *) (paramsBuffer + 0x60))->speed      = 0x88;
    Actor_PushController(self->actor, 0x34, paramsBuffer + 0x60, 0);
    hero                                                      = self->actor;
    hero->flags                                               = hero->flags & ~0x800000;
    ((CSFXControllerParams *) (paramsBuffer + 0x7C))->soundId = 0x26D;
    Actor_PushController(cowboy, 0x2D, paramsBuffer + 0x7C, 0);
    ((CWaitForControllerParams *) (paramsBuffer + 0xA4))->duration = 0x3C;
    Actor_PushController(cowboy, 8, paramsBuffer + 0xA4, 0);
    ControllerParams_Dtor(paramsBuffer + 0xA4);
    ControllerParams_Dtor(paramsBuffer + 0x7C);
    ControllerParams_Dtor(paramsBuffer + 0x60);
    ControllerParams_Dtor(paramsBuffer + 0x44);
    ControllerParams_Dtor(paramsBuffer + 0x8);
}
