/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameState *gState;

void Player_AddSkillPoint(s32, s32);
void CCoreStateControllerParams_Ctor(void *);
void Actor_PushController(s32, s32, void *, void *);
void CAnimationControllerParams_Ctor(void *);
void CSFXControllerParams_Ctor(void *);
void CKillControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);

/* Message 0x21: picks up skill point skill (objects 0x47 to 0x4B), raises its counter at State+0x5B..0x5F (maximum
 * 10) and plays animation 0xAA. */
s32 CBasePlayerController_PickUpSkillpoint(CBasePlayerController *self, CActor *skill) {
    u8 paramsBuffer[0x9C];

    Player_AddSkillPoint(((s32) gState) + 0x18, *(u16 *) (((u8 *) skill) + 0xA) - 0x47);
    CCoreStateControllerParams_Ctor(paramsBuffer + 0x0);
    ((CCoreStateControllerParams *) paramsBuffer)->menuState = 0;
    Actor_PushController((s32) self->actor, 0x26, paramsBuffer + 0x0, self);
    CAnimationControllerParams_Ctor(paramsBuffer + 0x1C);
    ((CAnimationControllerParams *) (paramsBuffer + 0x1C))->animId = 0xAA;
    Actor_PushController((s32) self->actor, 3, paramsBuffer + 0x1C, self);
    CSFXControllerParams_Ctor(paramsBuffer + 0x58);
    ((CSFXControllerParams *) (paramsBuffer + 0x58))->soundId  = 0x18;
    ((CSFXControllerParams *) (paramsBuffer + 0x58))->isJingle = 1;
    Actor_PushController((s32) self->actor, 0x2D, paramsBuffer + 0x58, self);
    CKillControllerParams_Ctor(paramsBuffer + 0x80);
    ((CKillControllerParams *) (paramsBuffer + 0x80))->victim = skill;
    Actor_PushController((s32) self->actor, 0x1E, paramsBuffer + 0x80, self);
    ((CAnimationControllerParams *) (paramsBuffer + 0x1C))->animId  = 0x52;
    ((CAnimationControllerParams *) (paramsBuffer + 0x1C))->soundId = 0x16E;
    Actor_PushController((s32) self->actor, 3, paramsBuffer + 0x1C, self);
    ControllerParams_Dtor(paramsBuffer + 0x80);
    ControllerParams_Dtor(paramsBuffer + 0x58);
    ControllerParams_Dtor(paramsBuffer + 0x1C);
    ControllerParams_Dtor(paramsBuffer + 0x0);
    return 2;
}
