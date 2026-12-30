/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CWaypointControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
s32 CActor_GetBasicAnim(void *, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);

/* Sends the NPC to the target object (+0x44) at speed/distance value 10.0, turns it toward it and plays animation
 * 0x56. */
void CGuisseppiController_StartLookAtObject(CGuisseppiController *self) {
    u8 params[0xc4];
    CActor *object;
    u8 *objectPos;
    s32 x;
    s32 v;
    s32 w;
    s32 basicAnim;
    u32 c;
    s32 *objectPos2;

    CWaypointControllerParams_Ctor(params + 0x20);
    object                                                         = self->targetObject;
    x                                                              = object->pos.x;
    objectPos                                                      = (u8 *) &object->pos.x;
    *(s32 *) (params + 0x8)                                        = x;
    ((CWaypointControllerParams *) (params + 0x20))->unk_10        = x;
    v                                                              = *(s32 *) (objectPos + 0x4);
    *(s32 *) (params + 0xc)                                        = v;
    ((CWaypointControllerParams *) (params + 0x20))->unk_14        = v;
    c                                                              = 0xa000;
    w                                                              = *(s32 *) (objectPos + 0x8);
    *(s32 *) (params + 0x10)                                       = w;
    ((CWaypointControllerParams *) (params + 0x20))->unk_18        = w;
    *(u32 *) (params + 0x0)                                        = c;
    *(u32 *) (params + 0x4)                                        = c;
    ((CWaypointControllerParams *) (params + 0x20))->arrivalRadius = c;
    CAnimationControllerParams_Ctor(params + 0x54);
    CGradualLookAtControllerParams_Ctor(params + 0x90);

    object                                                        = self->targetObject;
    objectPos2                                                    = (s32 *) &object->pos.x;
    x                                                             = object->pos.x;
    *(s32 *) (params + 0x14)                                      = x;
    ((CGradualLookAtControllerParams *) (params + 0x90))->targetX = x;
    v                                                             = objectPos2[1];
    *(s32 *) (params + 0x18)                                      = v;
    ((CGradualLookAtControllerParams *) (params + 0x90))->targetY = v;
    w                                                             = objectPos2[2];
    *(s32 *) (params + 0x1c)                                      = w;
    ((CGradualLookAtControllerParams *) (params + 0x90))->targetZ = w;
    ((CAnimationControllerParams *) (params + 0x54))->animId      = 0x56;
    Actor_PushController(self->actor, 3, params + 0x54, self);
    Actor_PushController(self->actor, 0x10, params + 0x90, self);
    Actor_PushController(self->actor, 0x1b, params + 0x20, self);
    basicAnim = CActor_GetBasicAnim(self->actor, 0);
    Actor_PlayAnim(self->actor, basicAnim, 0, 1, 0);
    ControllerParams_Dtor(params + 0x90);
    ControllerParams_Dtor(params + 0x54);
    ControllerParams_Dtor(params + 0x20);
}
