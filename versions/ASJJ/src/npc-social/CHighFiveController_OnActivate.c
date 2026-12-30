/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void *CWaitForControllerParams_Ctor(void *a);
void Actor_PushController(void *a, s32 b, void *c, void *d);
void *CAnimationControllerParams_Ctor(void *a);
void ControllerParams_Dtor(void *a);

/* Stops the actor, plays animation 0xF9 toward the partner, then waits for the answer with a CWaitForController. */
void CHighFiveController_OnActivate(CHighFiveController *self) {
    u8 params[0x98];
    CActor *p2;
    u8 *p3;

    ((CAnimationControllerParams *) (params + 0x8))->unk_3C = 0;
    ((CAnimationControllerParams *) (params + 0x8))->unk_40 = 0;
    ((CAnimationControllerParams *) (params + 0x8))->unk_44 = 0;
    p2                                                      = self->actor;
    p2->velocity.x                                          = 0;
    p3                                                      = (u8 *) &p2->velocity.x;
    *(s32 *) (params + 0)                                   = ((CAnimationControllerParams *) (params + 0x8))->unk_40;
    *(s32 *) (p3 + 4)                                       = ((CAnimationControllerParams *) (params + 0x8))->unk_40;
    *(s32 *) (params + 4)                                   = ((CAnimationControllerParams *) (params + 0x8))->unk_44;
    *(s32 *) (p3 + 8)                                       = ((CAnimationControllerParams *) (params + 0x8))->unk_44;
    CWaitForControllerParams_Ctor(params + 0x50);
    *(s32 *) (params + 0x60) = *(s32 *) ((u8 *) ((CController *) self) + 0x28);
    Actor_PushController(self->actor, 8, params + 0x50, self);
    CAnimationControllerParams_Ctor(params + 8);
    ((CAnimationControllerParams *) (params + 0x8))->animId         = 0xF9;
    ((CAnimationControllerParams *) (params + 0x8))->sendEndMessage = 0;
    *(s32 *) (params + 0x24)                                        = *(s32 *) ((u8 *) ((CController *) self) + 0x28);
    Actor_PushController(self->actor, 3, params + 8, self);
    ControllerParams_Dtor(params + 8);
    ControllerParams_Dtor(params + 0x50);
}
