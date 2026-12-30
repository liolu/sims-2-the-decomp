/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CCoreStateControllerParams_Ctor(u8 *a, s32 b);
void Actor_PushController(s32 ctx, s32 id, u8 *obj, s32 owner);
void CWaitForControllerParams_Ctor(u8 *a);
void CAnimationControllerParams_Ctor(u8 *a);
void CSFXControllerParams_Ctor(u8 *a);
void CActorFlagControllerParams_Ctor(u8 *a);
void CGradualLookAtControllerParams_Ctor(u8 *a);
u8 *Actor_FindNearestUsePoint(u8 *a, s32 b);
void CWaypointControllerParams_Ctor(u8 *a);
void ControllerParams_Dtor(u8 *a);

/* Puts the Sim sim into the skydiving machine: approach, shadow removed, entry animation 0x37, looping sound 0xFA,
 * animated flight 0x38. */
void CSkyDiveController_StartRide(u8 *self, s32 sim) {
    u8 paramsBuffer[0x168];
    s32 zero;
    CActor *p1;
    u8 *srcPos;
    s32 posX;
    s32 posY;
    s32 posZ;

    CCoreStateControllerParams_Ctor(paramsBuffer + 0x20, sim);
    zero                           = 0;
    *(s32 *) (paramsBuffer + 0x30) = zero;
    Actor_PushController(sim, 0x26, paramsBuffer + 0x20, (s32) self);
    CWaitForControllerParams_Ctor(paramsBuffer + 0x120);
    ((CWaitForControllerParams *) (paramsBuffer + 0x120))->waitAnim = 0x38;
    ((CWaitForControllerParams *) (paramsBuffer + 0x120))->duration = zero;
    ((CWaitForControllerParams *) (paramsBuffer + 0x120))->unk_24   = 5;
    Actor_PushController(sim, 8, paramsBuffer + 0x120, zero);
    CAnimationControllerParams_Ctor(paramsBuffer + 0x3c);
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->animId      = 0x29;
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->targetActor = (s32) ((CSkyDiveController *) self)->actor;
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->looping     = 1;
    Actor_PushController(sim, 3, paramsBuffer + 0x3c, zero);
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->animId      = 0x37;
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->targetActor = zero;
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->looping     = zero;
    Actor_PushController(sim, 3, paramsBuffer + 0x3c, zero);
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->animId      = 0x28;
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->targetActor = (s32) ((CSkyDiveController *) self)->actor;
    ((CAnimationControllerParams *) (paramsBuffer + 0x3C))->looping     = 1;
    Actor_PushController(sim, 3, paramsBuffer + 0x3c, zero);
    CSFXControllerParams_Ctor(paramsBuffer + 0x78);
    ((CSFXControllerParams *) (paramsBuffer + 0x78))->soundId = 0xfa;
    *(s32 *) (paramsBuffer + 0x9c)                            = (s32) (self + 0x28);
    Actor_PushController(sim, 0x2d, paramsBuffer + 0x78, zero);
    ((CSFXControllerParams *) (paramsBuffer + 0x78))->soundId = 0xdc;
    *(s32 *) (paramsBuffer + 0x9c)                            = zero;
    Actor_PushController(sim, 0x2d, paramsBuffer + 0x78, zero);
    CActorFlagControllerParams_Ctor(paramsBuffer + 0xa0);
    ((CActorFlagControllerParams *) (paramsBuffer + 0xA0))->flagMask = 0x800000;
    ((CActorFlagControllerParams *) (paramsBuffer + 0xA0))->setMode  = zero;
    Actor_PushController(sim, 0x36, paramsBuffer + 0xa0, zero);
    CGradualLookAtControllerParams_Ctor(paramsBuffer + 0xbc);
    p1                                                                  = ((CSkyDiveController *) self)->actor;
    srcPos                                                              = (u8 *) &p1->pos.x;
    posX                                                                = p1->pos.x;
    *(s32 *) (paramsBuffer + 0x8)                                       = posX;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0xBC))->targetX = posX;
    posY                                                                = *(s32 *) (srcPos + 0x4);
    *(s32 *) (paramsBuffer + 0xc)                                       = posY;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0xBC))->targetY = posY;
    posZ                                                                = *(s32 *) (srcPos + 0x8);
    *(s32 *) (paramsBuffer + 0x10)                                      = posZ;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0xBC))->targetZ = posZ;
    Actor_PushController(sim, 0x10, paramsBuffer + 0xbc, (s32) self);
    srcPos = Actor_FindNearestUsePoint(*(u8 **) (self + 4), sim + 0x78);
    CWaypointControllerParams_Ctor(paramsBuffer + 0xec);
    *(s32 *) (paramsBuffer + 0x0)                                        = 0x1000;
    *(s32 *) (paramsBuffer + 0x4)                                        = 0x1000;
    ((CWaypointControllerParams *) (paramsBuffer + 0xEC))->arrivalRadius = 0x1000;
    posX                                                                 = *(s32 *) (srcPos + 0x4);
    *(s32 *) (paramsBuffer + 0x14)                                       = posX;
    ((CWaypointControllerParams *) (paramsBuffer + 0xEC))->unk_10        = posX;
    posY                                                                 = *(s32 *) (srcPos + 0x8);
    *(s32 *) (paramsBuffer + 0x18)                                       = posY;
    ((CWaypointControllerParams *) (paramsBuffer + 0xEC))->unk_14        = posY;
    posZ                                                                 = *(s32 *) (srcPos + 0xc);
    *(s32 *) (paramsBuffer + 0x1c)                                       = posZ;
    ((CWaypointControllerParams *) (paramsBuffer + 0xEC))->unk_18        = posZ;
    Actor_PushController(sim, 0x1b, paramsBuffer + 0xec, (s32) self);
    ControllerParams_Dtor(paramsBuffer + 0xec);
    ControllerParams_Dtor(paramsBuffer + 0xbc);
    ControllerParams_Dtor(paramsBuffer + 0xa0);
    ControllerParams_Dtor(paramsBuffer + 0x78);
    ControllerParams_Dtor(paramsBuffer + 0x3c);
    ControllerParams_Dtor(paramsBuffer + 0x120);
    ControllerParams_Dtor(paramsBuffer + 0x20);
}
