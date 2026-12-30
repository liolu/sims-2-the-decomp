/* compiler: 1.2/sp2p3 */
/* CGhostController_HauntSocial: the first call (flag 0x54 clear) computes a rotated offset position; later calls only refresh
 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 v;
} Fx;

typedef struct {
    s32 a, b, c;
} T78;

extern void CWaitForControllerParams_Ctor(void *);
extern s32 Random_GetRange(s32, s32);
extern u8 *CControllerManager_GetParamsOfType(u8 *, s32, s32);
extern void CControllerManager_KillByType(u8 *, s32, s32);
extern void Actor_PushController(void *, s32, void *, void *);
extern void CMoveToControllerParams_Ctor(void *);
extern void Vec3_RotateY(void *, void *);
extern void ControllerParams_Dtor(void *);
extern void CAnimationControllerParams_Ctor(void *);
extern void SocialGame_AddMeter(void *, Fx, s32);

extern GameWorld *gWorld;
extern s32 gAngle45Deg;

/* During a player encounter, moves next to the player's interlocutor, plays animation 0xB2 and lowers an encounter
 * meter by 10.0. */
void CGhostController_HauntSocial(CGhostController *self) {
    u8 paramsBuf[0x148];
    T78 *otherPos;
    T78 *playerPos;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 coord;

    CWaitForControllerParams_Ctor(paramsBuf + 0xFC);
    ((CWaitForControllerParams *) (paramsBuf + 0xFC))->waitAnim     = 0;
    ((CWaitForControllerParams *) (paramsBuf + 0xFC))->variantAnimA = 1;
    ((CWaitForControllerParams *) (paramsBuf + 0xFC))->duration     = Random_GetRange(0x3C, 0x78);
    if (self->haunting == 0) {
        self->socialGame = *(u8 **) (CControllerManager_GetParamsOfType(((u8 *) gWorld->player) + 0xE0, 0xD, 0) + 0x10);
        CControllerManager_KillByType(((u8 *) self->actor) + 0xE0, 10, 1);
        ((CWaitForControllerParams *) (paramsBuf + 0xFC))->lookTarget = *(void **) (self->socialGame + 0x20);
        Actor_PushController(self->actor, 8, paramsBuf + 0xFC, 0);
        otherPos                    = (T78 *) (*(u8 **) (self->socialGame + 0x20) + 0x78);
        playerPos                   = (T78 *) &gWorld->player->pos.x;
        z                           = otherPos->c;
        *(s32 *) (paramsBuf + 0x38) = z;
        dz                          = playerPos->c - z;
        y                           = otherPos->b;
        *(s32 *) (paramsBuf + 0x3C) = y;
        dy                          = playerPos->b - y;
        x                           = otherPos->a;
        *(s32 *) (paramsBuf + 0x40) = x;
        dx                          = playerPos->a - x;
        *(s32 *) (paramsBuf + 0x50) = dx;
        *(s32 *) (paramsBuf + 0x54) = dy;
        *(s32 *) (paramsBuf + 0x58) = dz;
        CMoveToControllerParams_Ctor(paramsBuf + 0x5C);
        CMoveToControllerParams_Ctor(paramsBuf + 0x88);
        *(s32 *) (paramsBuf + 0x0) = -gAngle45Deg;
        Vec3_RotateY(paramsBuf + 0x50, paramsBuf + 0x0);
        otherPos                                                    = (T78 *) (*(u8 **) (self->socialGame + 0x20) + 0x78);
        dz                                                          = *(s32 *) (paramsBuf + 0x58);
        *(s32 *) (paramsBuf + 0x44)                                 = dz;
        dy                                                          = *(s32 *) (paramsBuf + 0x54);
        *(s32 *) (paramsBuf + 0x48)                                 = dy;
        dx                                                          = *(s32 *) (paramsBuf + 0x50);
        *(s32 *) (paramsBuf + 0x4C)                                 = dx;
        x                                                           = otherPos->a + dx;
        ((CAnimationControllerParams *) (paramsBuf + 0xB4))->unk_3C = x;
        ((CAnimationControllerParams *) (paramsBuf + 0xB4))->unk_40 = otherPos->b + dy;
        ((CAnimationControllerParams *) (paramsBuf + 0xB4))->unk_44 = otherPos->c + dz;
        self->targetX                                               = x;
        coord                       = ((CAnimationControllerParams *) (paramsBuf + 0xB4))->unk_40;
        *(s32 *) (paramsBuf + 0x18) = coord;
        self->targetY               = coord;
        coord                       = ((CAnimationControllerParams *) (paramsBuf + 0xB4))->unk_44;
        *(s32 *) (paramsBuf + 0x1C) = coord;
        self->targetZ               = coord;
        ((CMoveToControllerParams *) (paramsBuf + 0x88))->teleport = 1;
        coord                                                      = self->targetX;
        *(s32 *) (paramsBuf + 0x20)                                = coord;
        ((CMoveToControllerParams *) (paramsBuf + 0x88))->targetX  = coord;
        coord                                                      = self->targetY;
        *(s32 *) (paramsBuf + 0x24)                                = coord;
        ((CMoveToControllerParams *) (paramsBuf + 0x88))->targetY  = coord;
        coord                                                      = self->targetZ;
        *(s32 *) (paramsBuf + 0x28)                                = coord;
        ((CMoveToControllerParams *) (paramsBuf + 0x88))->targetZ  = coord;
        Actor_PushController(self->actor, 6, paramsBuf + 0x88, 0);
        ((CMoveToControllerParams *) (paramsBuf + 0x5C))->useCharacterAnims = 0;
        *(s32 *) (paramsBuf + 0x4)                                          = 0x1000;
        *(s32 *) (paramsBuf + 0x10)                                         = 0x1000;
        ((CMoveToControllerParams *) (paramsBuf + 0x5C))->stopDistance      = 0x1000;
        *(s32 *) (paramsBuf + 0x8)                                          = 0x800;
        *(s32 *) (paramsBuf + 0x14)                                         = 0x800;
        ((CMoveToControllerParams *) (paramsBuf + 0x5C))->speed             = 0x800;
        coord                                                               = self->targetX;
        *(s32 *) (paramsBuf + 0x2C)                                         = coord;
        ((CMoveToControllerParams *) (paramsBuf + 0x5C))->targetX           = coord;
        coord                                                               = self->targetY;
        *(s32 *) (paramsBuf + 0x30)                                         = coord;
        ((CMoveToControllerParams *) (paramsBuf + 0x5C))->targetY           = coord;
        coord                                                               = self->targetZ;
        *(s32 *) (paramsBuf + 0x34)                                         = coord;
        ((CMoveToControllerParams *) (paramsBuf + 0x5C))->targetZ           = coord;
        Actor_PushController(self->actor, 6, paramsBuf + 0x5C, 0);
        self->haunting = 1;
        ControllerParams_Dtor(paramsBuf + 0x88);
        ControllerParams_Dtor(paramsBuf + 0x5C);
        ControllerParams_Dtor(paramsBuf + 0xFC);
        return;
    }
    ((CWaitForControllerParams *) (paramsBuf + 0xFC))->lookTarget = *(void **) (self->socialGame + 0x20);
    Actor_PushController(self->actor, 8, paramsBuf + 0xFC, 0);
    CAnimationControllerParams_Ctor(paramsBuf + 0xB4);
    ((CAnimationControllerParams *) (paramsBuf + 0xB4))->animId     = 0xB2;
    ((CAnimationControllerParams *) (paramsBuf + 0xB4))->faceTarget = *(void **) (self->socialGame + 0x20);
    ((CAnimationControllerParams *) (paramsBuf + 0xB4))->looping    = 0;
    ((CAnimationControllerParams *) (paramsBuf + 0xB4))->soundId    = 0x7F;
    Actor_PushController(self->actor, 3, paramsBuf + 0xB4, 0);
    *(s32 *) (paramsBuf + 0xC) = -0xA000;
    SocialGame_AddMeter(self->socialGame, *(Fx *) (paramsBuf + 0xC), 1);
    ControllerParams_Dtor(paramsBuf + 0xB4);
    ControllerParams_Dtor(paramsBuf + 0xFC);
}
