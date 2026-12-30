/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    volatile s32 a0, a1;
    volatile s32 v1[3];
    volatile s32 v2[3];
    u8 A[0x34];
    u8 B[0x3c];
    u8 C[0x34];
} Fr;

extern s32 gState;
void CWaypointControllerParams_Ctor(u8 *a);
s32 Random_Chance(s32 a);
void Npc_SetMood(u8 *a, u8 b, s32 c);
void *CAnimationControllerParams_Ctor(u8 *a);
void *CGradualLookAtControllerParams_Ctor(u8 *a);
void Actor_PushController(s32 a, s32 b, u8 *c, u8 *d);
s32 CActor_GetBasicAnim(s32 a, s32 b);
void Actor_PlayAnim(s32 a, s32 b, s32 c, s32 d, s32 e);
void ControllerParams_Dtor(u8 *a);

/* Sends the NPC to the target object (+0x44), dirty or annoying, then plays animation 0x128; one chance in four to
 * switch to mood 1. */
void CGuisseppiController_StartReactToMess(CGuisseppiController *self) {
    Fr frame;
    CActor *object;
    u32 *objectPos;
    u32 coord;

    CWaypointControllerParams_Ctor(frame.A);
    if (Random_Chance(0x19) != 0) {
        Npc_SetMood((u8 *) gState + 0x21E4 + self->actor->id * 0x2C, 1, 0);
    }
    object                             = self->targetObject;
    objectPos                          = (u32 *) &object->pos.x;
    coord                              = objectPos[0];
    frame.v1[0]                        = coord;
    *(volatile s32 *) (frame.A + 0x10) = coord;
    coord                              = objectPos[1];
    frame.v1[1]                        = coord;
    *(volatile s32 *) (frame.A + 0x14) = coord;
    coord                              = objectPos[2];
    frame.v1[2]                        = coord;
    *(volatile s32 *) (frame.A + 0x18) = coord;
    frame.a0                           = 0xA000;
    frame.a1                           = 0xA000;
    *(volatile s32 *) (frame.A + 0x24) = 0xA000;
    CAnimationControllerParams_Ctor(frame.B);
    CGradualLookAtControllerParams_Ctor(frame.C);
    object                             = self->targetObject;
    objectPos                          = (u32 *) &object->pos.x;
    coord                              = objectPos[0];
    frame.v2[0]                        = coord;
    *(volatile s32 *) (frame.C + 0x10) = coord;
    coord                              = objectPos[1];
    frame.v2[1]                        = coord;
    *(volatile s32 *) (frame.C + 0x14) = coord;
    coord                              = objectPos[2];
    frame.v2[2]                        = coord;
    *(volatile s32 *) (frame.C + 0x18) = coord;
    *(volatile u16 *) (frame.B + 0x30) = 0x128;
    Actor_PushController((s32) ((CController *) ((u8 *) self))->actor, 3, frame.B, ((u8 *) self));
    Actor_PushController((s32) ((CController *) ((u8 *) self))->actor, 0x10, frame.C, ((u8 *) self));
    Actor_PushController((s32) ((CController *) ((u8 *) self))->actor, 0x1B, frame.A, ((u8 *) self));
    Actor_PlayAnim((s32) self->actor, CActor_GetBasicAnim((s32) self->actor, 0), 0, 1, 0);
    ControllerParams_Dtor(frame.C);
    ControllerParams_Dtor(frame.B);
    ControllerParams_Dtor(frame.A);
}
