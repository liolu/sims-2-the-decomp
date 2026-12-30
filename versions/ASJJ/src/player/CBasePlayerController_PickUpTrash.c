/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CMessageControllerParams_Ctor(void *);
void Actor_PushController(s32, s32, void *, void *);
void CCoreStateControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void *Actor_FindNearestUsePoint(void *, s32);
void ControllerParams_Dtor(void *);

/* Message 0x10: the player walks to trash trash, plays animation 0x52, then sends message 0 which deletes it. */
s32 CBasePlayerController_PickUpTrash(CBasePlayerController *self, void *trash) {
    u8 paramsBuffer[0x104];
    void *usePoint;
    s32 coord;
    u8 *srcPos;

    CMessageControllerParams_Ctor(paramsBuffer + 0x2C);
    *(void **) (paramsBuffer + 0x3C)                              = trash;
    ((CMessageControllerParams *) (paramsBuffer + 0x2C))->message = 0;
    Actor_PushController((s32) self->actor, 0x21, paramsBuffer + 0x2C, self);
    CCoreStateControllerParams_Ctor(paramsBuffer + 0x48);
    ((CCoreStateControllerParams *) (paramsBuffer + 0x48))->menuState = 0;
    Actor_PushController((s32) self->actor, 0x26, paramsBuffer + 0x48, self);
    CAnimationControllerParams_Ctor(paramsBuffer + 0x64);
    ((CAnimationControllerParams *) (paramsBuffer + 0x64))->animId = 0x52;
    Actor_PushController((s32) self->actor, 3, paramsBuffer + 0x64, self);
    CGradualLookAtControllerParams_Ctor(paramsBuffer + 0xA0);
    srcPos                                                               = (u8 *) trash + 0x78;
    coord                                                                = *(s32 *) srcPos;
    *(s32 *) (paramsBuffer + 0x8)                                        = coord;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0xA0))->targetX  = coord;
    coord                                                                = *(s32 *) (srcPos + 4);
    *(s32 *) (paramsBuffer + 0xC)                                        = coord;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0xA0))->targetY  = coord;
    coord                                                                = *(s32 *) (srcPos + 8);
    *(s32 *) (paramsBuffer + 0x10)                                       = coord;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0xA0))->targetZ  = coord;
    ((CGradualLookAtControllerParams *) (paramsBuffer + 0xA0))->turnAnim = 7;
    Actor_PushController((s32) self->actor, 0x10, paramsBuffer + 0xA0, 0);
    CWaypointControllerParams_Ctor(paramsBuffer + 0xD0);
    usePoint = Actor_FindNearestUsePoint(trash, (s32) self->actor + 0x78);
    if (usePoint != NULL) {
        coord                                                         = *(s32 *) ((u8 *) usePoint + 4);
        *(s32 *) (paramsBuffer + 0x14)                                = coord;
        ((CWaypointControllerParams *) (paramsBuffer + 0xD0))->unk_10 = coord;
        coord                                                         = *(s32 *) ((u8 *) usePoint + 8);
        *(s32 *) (paramsBuffer + 0x18)                                = coord;
        ((CWaypointControllerParams *) (paramsBuffer + 0xD0))->unk_14 = coord;
        coord                                                         = *(s32 *) ((u8 *) usePoint + 0xC);
        *(s32 *) (paramsBuffer + 0x1C)                                = coord;
        ((CWaypointControllerParams *) (paramsBuffer + 0xD0))->unk_18 = coord;
    } else {
        srcPos                                                        = (u8 *) trash + 0x78;
        coord                                                         = *(s32 *) srcPos;
        *(s32 *) (paramsBuffer + 0x20)                                = coord;
        ((CWaypointControllerParams *) (paramsBuffer + 0xD0))->unk_10 = coord;
        coord                                                         = *(s32 *) (srcPos + 4);
        *(s32 *) (paramsBuffer + 0x24)                                = coord;
        ((CWaypointControllerParams *) (paramsBuffer + 0xD0))->unk_14 = coord;
        coord                                                         = *(s32 *) (srcPos + 8);
        *(s32 *) (paramsBuffer + 0x28)                                = coord;
        ((CWaypointControllerParams *) (paramsBuffer + 0xD0))->unk_18 = coord;
    }
    *(s32 *) (paramsBuffer + 0x0)                                        = 0xA000;
    *(s32 *) (paramsBuffer + 0x4)                                        = 0xA000;
    ((CWaypointControllerParams *) (paramsBuffer + 0xD0))->arrivalRadius = 0xA000;
    Actor_PushController((s32) self->actor, 0x1B, paramsBuffer + 0xD0, 0);
    ControllerParams_Dtor(paramsBuffer + 0xD0);
    ControllerParams_Dtor(paramsBuffer + 0xA0);
    ControllerParams_Dtor(paramsBuffer + 0x64);
    ControllerParams_Dtor(paramsBuffer + 0x48);
    ControllerParams_Dtor(paramsBuffer + 0x2C);
    return 2;
}
