/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CAnimationControllerParams_Ctor(void *);
void CCoreStateControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CControllerManager_PushController(s32, s32, void *, void *);
void Actor_PushController(s32, s32, void *, void *);
void *Actor_FindNearestUsePoint(void *, s32);
void ControllerParams_Dtor(void *);

/* Message 0x54: the player walks to object object, looks at it, sends it 0x2F (pay 1 simoleon) and stays in
 * animation 0x2C during the scratch game. */
s32 CBasePlayerController_ScratchLotteryTicket(CBasePlayerController *self, void *object) {
    u8 paramsBuffer[0x144];
    void *usePoint;
    s32 coord;
    u8 *srcPos;

    CAnimationControllerParams_Ctor(paramsBuffer + 0x20);
    CCoreStateControllerParams_Ctor(paramsBuffer + 0x5C);
    CMessageControllerParams_Ctor(paramsBuffer + 0x78);
    CWaitForControllerParams_Ctor(paramsBuffer + 0xF8);
    CGradualLookAtControllerParams_Ctor(paramsBuffer + 0x94);
    CWaypointControllerParams_Ctor(paramsBuffer + 0xC4);
    ((CWaitForControllerParams *) (paramsBuffer + 0xF8))->waitAnim = 0x2C;
    ((CWaitForControllerParams *) (paramsBuffer + 0xF8))->exitKeys = 0;
    ((CWaitForControllerParams *) (paramsBuffer + 0xF8))->duration = 0;
    CControllerManager_PushController((s32) self->actor + 0xE0, 8, paramsBuffer + 0xF8, 0);
    ((CAnimationControllerParams *) (paramsBuffer + 0x20))->faceTarget = object;
    ((CAnimationControllerParams *) (paramsBuffer + 0x20))->animId     = 0x2C;
    CControllerManager_PushController((s32) self->actor + 0xE0, 3, paramsBuffer + 0x20, 0);
    ((CAnimationControllerParams *) (paramsBuffer + 0x20))->faceTarget = object;
    ((CAnimationControllerParams *) (paramsBuffer + 0x20))->animId     = 0x2B;
    CControllerManager_PushController((s32) self->actor + 0xE0, 3, paramsBuffer + 0x20, 0);
    *(void **) (paramsBuffer + 0x88)                              = object;
    ((CMessageControllerParams *) (paramsBuffer + 0x78))->message = 0x2F;
    CControllerManager_PushController((s32) self->actor + 0xE0, 0x21, paramsBuffer + 0x78, 0);
    ((CAnimationControllerParams *) (paramsBuffer + 0x20))->faceTarget = object;
    ((CAnimationControllerParams *) (paramsBuffer + 0x20))->animId     = 0x52;
    CControllerManager_PushController((s32) self->actor + 0xE0, 3, paramsBuffer + 0x20, 0);
    srcPos                                                              = (u8 *) object + 0x78;
    coord                                                               = *(s32 *) srcPos;
    *(s32 *) (paramsBuffer + 0x8)                                       = coord;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0x94))->targetX = coord;
    coord                                                               = *(s32 *) (srcPos + 4);
    *(s32 *) (paramsBuffer + 0xC)                                       = coord;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0x94))->targetY = coord;
    coord                                                               = *(s32 *) (srcPos + 8);
    *(s32 *) (paramsBuffer + 0x10)                                      = coord;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0x94))->targetZ = coord;
    Actor_PushController((s32) self->actor, 0x10, paramsBuffer + 0x94, 0);
    usePoint                       = Actor_FindNearestUsePoint(object, (s32) self->actor + 0x78);
    coord                          = *(s32 *) ((u8 *) usePoint + 4);
    *(s32 *) (paramsBuffer + 0x14) = coord;
    ((CWaypointControllerParams *) (paramsBuffer + 0xC4))->unk_10        = coord;
    coord                                                                = *(s32 *) ((u8 *) usePoint + 8);
    *(s32 *) (paramsBuffer + 0x18)                                       = coord;
    ((CWaypointControllerParams *) (paramsBuffer + 0xC4))->unk_14        = coord;
    coord                                                                = *(s32 *) ((u8 *) usePoint + 0xC);
    *(s32 *) (paramsBuffer + 0x1C)                                       = coord;
    ((CWaypointControllerParams *) (paramsBuffer + 0xC4))->unk_18        = coord;
    *(s32 *) (paramsBuffer + 0x0)                                        = 0x1000;
    *(s32 *) (paramsBuffer + 0x4)                                        = 0x1000;
    ((CWaypointControllerParams *) (paramsBuffer + 0xC4))->arrivalRadius = 0x1000;
    ((CWaypointControllerParams *) (paramsBuffer + 0xC4))->unk_2E        = 1;
    Actor_PushController((s32) self->actor, 0x1B, paramsBuffer + 0xC4, 0);
    ControllerParams_Dtor(paramsBuffer + 0xC4);
    ControllerParams_Dtor(paramsBuffer + 0x94);
    ControllerParams_Dtor(paramsBuffer + 0xF8);
    ControllerParams_Dtor(paramsBuffer + 0x78);
    ControllerParams_Dtor(paramsBuffer + 0x5C);
    ControllerParams_Dtor(paramsBuffer + 0x20);
    return 2;
}
