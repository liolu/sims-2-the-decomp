/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

u8 *CObjBgCollision_GetShape();
void Actor_PushController();
void ControllerParams_Dtor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CMoveToControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CCoreStateControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CClothingControllerParams_Ctor(void *);
void ModelAnim_StopExtras(void *);
extern GameState *gState;

typedef struct {
    s32 v;
} Fx;

/* Message 10: the Sim (sim) comes over, puts on outfit 5, gets into the hot tub then puts their outfit back on;
 * 43, 45 and 42 handle the object animation. */
s32 CBubblerController_OnMessage(CBubblerController *self, s32 message, u8 *sim) {
    Fx f00;
    Fx f01;
    Fx f02;
    Fx f03;
    Fx f04;
    Fx f05;
    Fx f06;
    Fx f07;
    Fx f08;
    Fx f09;
    Fx f10;
    Fx f11;
    Fx f12;
    Fx f13;
    Fx f14;
    Fx f15;
    Fx f16;
    Fx f17;
    Fx f18;
    u8 msgParams[0x1c];
    u8 animParams[0x3c];
    u8 lookParams[0x30];
    u8 pathParams[0x34];
    u8 moveParams[0x2c];
    u8 stateParams[0x1c];
    u8 dressParams[0x1c];
    u8 swimParams[0x1c];
    u8 tubAnimParams[0x3c];
    u8 stopParams[0x3c];
    u8 waitParams[0x4c];
    u8 *point;
    u8 *pointPos;

    switch (message) {
        case 10:
            CWaitForControllerParams_Ctor(waitParams);
            CMessageControllerParams_Ctor(msgParams);
            CAnimationControllerParams_Ctor(animParams);
            CGradualLookAtControllerParams_Ctor(lookParams);
            CWaypointControllerParams_Ctor(pathParams);
            CMoveToControllerParams_Ctor(moveParams);
            CCoreStateControllerParams_Ctor(stateParams);
            ((CCoreStateControllerParams *) stateParams)->menuState = 0;
            Actor_PushController(sim, 0x26, stateParams, self);
            ((CMessageControllerParams *) msgParams)->message = 0x2a;
            *(u8 **) (msgParams + 0x10)                       = *(u8 **) (((u8 *) self) + 4);
            Actor_PushController(sim, 0x21, msgParams, 0);
            self->unk_28 = gState->unk_12;
            if (self->unk_28 != 5) {
                CClothingControllerParams_Ctor(dressParams);
                ((CClothingControllerParams *) dressParams)->desiredOutfit = self->unk_28;
                Actor_PushController(sim, 0x3d, dressParams, 0);
                ControllerParams_Dtor(dressParams);
            }
            point                                                  = CObjBgCollision_GetShape(((u8 *) self->actor) + 0x24, 1);
            pointPos                                               = point + 4;
            f04.v                                                  = *(s32 *) (point + 4);
            *(Fx *) (moveParams + 0x10)                            = f04;
            f05.v                                                  = *(s32 *) (pointPos + 4);
            *(Fx *) (moveParams + 0x14)                            = f05;
            f06.v                                                  = *(s32 *) (pointPos + 8);
            *(Fx *) (moveParams + 0x18)                            = f06;
            f00.v                                                  = 0x800;
            f02                                                    = f00;
            ((CMoveToControllerParams *) moveParams)->stopDistance = f02.v;
            Actor_PushController(sim, 6, moveParams, 0);
            ((CWaitForControllerParams *) waitParams)->duration = 0x1e;
            ((CWaitForControllerParams *) waitParams)->waitAnim = 0;
            Actor_PushController(sim, 8, waitParams, 0);
            ((CMessageControllerParams *) msgParams)->message = 0x2d;
            *(u8 **) (msgParams + 0x10)                       = *(u8 **) (((u8 *) self) + 4);
            Actor_PushController(sim, 0x21, msgParams, 0);
            ((CAnimationControllerParams *) animParams)->animId  = 6;
            ((CAnimationControllerParams *) animParams)->looping = 0;
            Actor_PushController(sim, 3, animParams, 0);
            ((CCoreStateControllerParams *) stateParams)->menuState = 2;
            Actor_PushController(sim, 0x26, stateParams, self);
            ((CWaitForControllerParams *) waitParams)->duration = 0;
            ((CWaitForControllerParams *) waitParams)->waitAnim = 5;
            ((CWaitForControllerParams *) waitParams)->unk_24   = 5;
            Actor_PushController(sim, 8, waitParams, 0);
            ((CAnimationControllerParams *) animParams)->animId  = 4;
            ((CAnimationControllerParams *) animParams)->looping = 0;
            Actor_PushController(sim, 3, animParams, 0);
            point                                                     = *(u8 **) (((u8 *) self) + 4);
            pointPos                                                  = point + 0x78;
            f07.v                                                     = *(s32 *) (point + 0x78);
            *(Fx *) (lookParams + 0x10)                               = f07;
            f08.v                                                     = *(s32 *) (pointPos + 4);
            *(Fx *) (lookParams + 0x14)                               = f08;
            f09.v                                                     = *(s32 *) (pointPos + 8);
            *(Fx *) (lookParams + 0x18)                               = f09;
            ((CGradualLookAtControllerParams *) lookParams)->turnAnim = 7;
            ((CGradualLookAtControllerParams *) lookParams)->faceAway = 1;
            Actor_PushController(sim, 0x10, lookParams, 0);
            point                       = CObjBgCollision_GetShape(((u8 *) self->actor) + 0x24, 2);
            pointPos                    = point + 4;
            f10.v                       = *(s32 *) (point + 4);
            *(Fx *) (moveParams + 0x10) = f10;
            f11.v                       = *(s32 *) (pointPos + 4);
            *(Fx *) (moveParams + 0x14) = f11;
            f12.v                       = *(s32 *) (pointPos + 8);
            *(Fx *) (moveParams + 0x18) = f12;
            Actor_PushController(sim, 6, moveParams, 0);
            ((CWaitForControllerParams *) waitParams)->duration = 0x14;
            ((CWaitForControllerParams *) waitParams)->waitAnim = 0;
            ((CWaitForControllerParams *) waitParams)->unk_24   = -1;
            Actor_PushController(sim, 9, waitParams, 0);
            *(u8 **) (msgParams + 0x10)                       = *(u8 **) (((u8 *) self) + 4);
            ((CMessageControllerParams *) msgParams)->message = 0x2b;
            Actor_PushController(sim, 0x21, msgParams, 0);
            if (self->unk_28 != 5) {
                CClothingControllerParams_Ctor(swimParams);
                ((CClothingControllerParams *) swimParams)->desiredOutfit = 5;
                Actor_PushController(sim, 0x3d, swimParams, 0);
                ControllerParams_Dtor(swimParams);
            }
            point                                                     = *(u8 **) (((u8 *) self) + 4);
            pointPos                                                  = point + 0x78;
            f13.v                                                     = *(s32 *) (point + 0x78);
            *(Fx *) (lookParams + 0x10)                               = f13;
            f14.v                                                     = *(s32 *) (pointPos + 4);
            *(Fx *) (lookParams + 0x14)                               = f14;
            f15.v                                                     = *(s32 *) (pointPos + 8);
            *(Fx *) (lookParams + 0x18)                               = f15;
            ((CGradualLookAtControllerParams *) lookParams)->turnAnim = 7;
            ((CGradualLookAtControllerParams *) lookParams)->faceAway = 0;
            Actor_PushController(sim, 0x10, lookParams, 0);
            ((CWaypointControllerParams *) pathParams)->unk_2E        = 1;
            f01.v                                                     = 0x1000;
            f03                                                       = f01;
            ((CWaypointControllerParams *) pathParams)->arrivalRadius = f03.v;
            point                                                     = CObjBgCollision_GetShape(((u8 *) self->actor) + 0x24);
            pointPos                                                  = point + 4;
            f16.v                                                     = *(s32 *) (point + 4);
            *(Fx *) (pathParams + 0x10)                               = f16;
            f17.v                                                     = *(s32 *) (pointPos + 4);
            *(Fx *) (pathParams + 0x14)                               = f17;
            f18.v                                                     = *(s32 *) (pointPos + 8);
            *(Fx *) (pathParams + 0x18)                               = f18;
            Actor_PushController(sim, 0x1b, pathParams, 0);
            ControllerParams_Dtor(stateParams);
            ControllerParams_Dtor(moveParams);
            ControllerParams_Dtor(pathParams);
            ControllerParams_Dtor(lookParams);
            ControllerParams_Dtor(animParams);
            ControllerParams_Dtor(msgParams);
            ControllerParams_Dtor(waitParams);
            return 2;
        case 43:
            CAnimationControllerParams_Ctor(tubAnimParams);
            ((CAnimationControllerParams *) tubAnimParams)->animId  = 0x29;
            ((CAnimationControllerParams *) tubAnimParams)->looping = 1;
            Actor_PushController(self->actor, 3, tubAnimParams, 0);
            ((CAnimationControllerParams *) tubAnimParams)->animId = 0xc8;
            Actor_PushController(self->actor, 3, tubAnimParams, 0);
            ((CAnimationControllerParams *) tubAnimParams)->animId  = 0x28;
            ((CAnimationControllerParams *) tubAnimParams)->looping = 0;
            Actor_PushController(self->actor, 3, tubAnimParams, 0);
            point                = *(u8 **) (((u8 *) self) + 4);
            *(s32 *) (point + 4) = *(s32 *) (point + 4) & ~4;
            ControllerParams_Dtor(tubAnimParams);
            return 2;
        case 45:
            CAnimationControllerParams_Ctor(stopParams);
            ModelAnim_StopExtras((u8 *) &self->actor->model);
            ((CAnimationControllerParams *) stopParams)->animId = 0x2a;
            Actor_PushController(self->actor, 3, stopParams, 0);
            ControllerParams_Dtor(stopParams);
            return 2;
        case 42:
            point                = *(u8 **) (((u8 *) self) + 4);
            *(s32 *) (point + 4) = *(s32 *) (point + 4) | 4;
            return 2;
        default:
            return 0;
    }
}
