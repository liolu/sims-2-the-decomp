/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CNPCControllerParams_Ctor(void *);
void Actor_AddController(void *, s32, void *, s32);
void Npc_SetMood(void *, s32, s32);
void ControllerParams_Dtor(void *);
void CControllerManager_KillChildren(void *, void *);
void CAnimationControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void CMoveToControllerParams_Ctor(void *);
s32 CGoonController_GetSound(void *, s32);
extern u8 *gState;
extern GameWorld *gWorld;

/* Message 0x44: enemy hit, releases its victim (+0x44), sets +0x3E and makes it run away from the player. */
s32 CGoonController_OnHit(CGoonController *self) {
    u8 params[0xe4];
    CActor *victim;
    CActor *goon;
    s32 *goonPos;
    CActor *hero;
    s32 *heroPos;
    s32 r;
    s32 x;
    s32 y;
    s32 z;
    s32 deltaX;
    s32 deltaY;
    s32 deltaZ;
    s32 targetX;
    s32 targetY;
    s32 targetZ;
    s32 v;

    if (self->isEscaping == 0) {
        victim = self->victim;
        if (victim != NULL) {
            CNPCControllerParams_Ctor(params + 0xc4);
            Actor_AddController(victim, 5, params + 0xc4, 0);
            Npc_SetMood(gState + 0x21dc + victim->id * 0x2c, 3, 0);
            ControllerParams_Dtor(params + 0xc4);
            self->victim = NULL;
        }
        self->isHit = 1;
        CControllerManager_KillChildren(((u8 *) self->actor) + 0xe0, self);
        CAnimationControllerParams_Ctor(params + 0x44);
        ((CAnimationControllerParams *) (params + 0x44))->animId = 0x77;
        Actor_PushController(self->actor, 3, params + 0x44, self);
        CMoveToControllerParams_Ctor(params + 0x80);
        ((CMoveToControllerParams *) (params + 0x80))->useCharacterAnims = 0;
        *(s32 *) (params + 0x0)                                          = 0x2000;
        *(s32 *) (params + 0x8)                                          = 0x2000;
        r = (s32) (((s64) * (s32 *) (params + 0xa0) * *(s32 *) (params + 0x8) + 0x800) >> 12);
        ((CMoveToControllerParams *) (params + 0x80))->walkAnim     = 0x3f;
        *(s32 *) (params + 0xc)                                     = r;
        *(s32 *) (params + 0x14)                                    = r;
        ((CMoveToControllerParams *) (params + 0x80))->speed        = r;
        goon                                                        = self->actor;
        goonPos                                                     = (s32 *) &goon->pos.x;
        hero                                                        = gWorld->player;
        heroPos                                                     = (s32 *) &hero->pos.x;
        z                                                           = goonPos[2];
        *(s32 *) (params + 0x2c)                                    = z;
        y                                                           = goonPos[1];
        *(s32 *) (params + 0x30)                                    = y;
        x                                                           = goonPos[0];
        *(s32 *) (params + 0x34)                                    = x;
        deltaX                                                      = heroPos[0] - x;
        ((CMoveToControllerParams *) (params + 0x80))->velocityX    = deltaX;
        deltaY                                                      = heroPos[1] - y;
        ((CMoveToControllerParams *) (params + 0x80))->velocityY    = deltaY;
        deltaZ                                                      = heroPos[2] - z;
        ((CMoveToControllerParams *) (params + 0x80))->velocityZ    = deltaZ;
        *(s32 *) (params + 0x38)                                    = deltaZ;
        *(s32 *) (params + 0x3c)                                    = deltaY;
        *(s32 *) (params + 0x40)                                    = deltaX;
        targetX                                                     = goon->pos.x - deltaX;
        ((CMoveToControllerParams *) (params + 0x80))->framesLeft   = targetX;
        targetY                                                     = goonPos[1] - deltaY;
        ((CMoveToControllerParams *) (params + 0x80))->unk_3C       = targetY;
        targetZ                                                     = goonPos[2] - deltaZ;
        ((CMoveToControllerParams *) (params + 0x80))->targetX      = targetX;
        *(s32 *) (params + 0x18)                                    = targetY;
        ((CMoveToControllerParams *) (params + 0x80))->targetY      = targetY;
        *(s32 *) (params + 0x4)                                     = 0x4000;
        *(s32 *) (params + 0x10)                                    = 0x4000;
        ((CMoveToControllerParams *) (params + 0x80))->stopDistance = 0x4000;
        ((CMoveToControllerParams *) (params + 0x80))->unk_40       = targetZ;
        *(s32 *) (params + 0x1c)                                    = targetZ;
        ((CMoveToControllerParams *) (params + 0x80))->targetZ      = targetZ;
        Actor_PushController(self->actor, 6, params + 0x80, self);
        v                                                         = ((CMoveToControllerParams *) (params + 0x80))->targetX;
        *(s32 *) (params + 0x20)                                  = v;
        self->fleeX                                               = v;
        v                                                         = ((CMoveToControllerParams *) (params + 0x80))->targetY;
        *(s32 *) (params + 0x24)                                  = v;
        self->fleeY                                               = v;
        v                                                         = ((CMoveToControllerParams *) (params + 0x80))->targetZ;
        *(s32 *) (params + 0x28)                                  = v;
        self->fleeZ                                               = v;
        ((CAnimationControllerParams *) (params + 0x44))->animId  = 0x77;
        ((CAnimationControllerParams *) (params + 0x44))->soundId = CGoonController_GetSound(self, 5);
        Actor_PushController(self->actor, 3, params + 0x44, self);
        ControllerParams_Dtor(params + 0x80);
        ControllerParams_Dtor(params + 0x44);
    }
    return 0;
}
