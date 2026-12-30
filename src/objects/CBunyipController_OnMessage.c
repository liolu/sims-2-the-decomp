/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_PushController();
void ControllerParams_Dtor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CCoreStateControllerParams_Ctor(void *);

/* Message 10: the character walks to the bunyip, turns to it and plays animation 0x52 while the animal plays 0x29. */
s32 CBunyipController_OnMessage(CBunyipController *self, s32 message, u8 *character) {
    volatile s32 tempPos[8];
    u8 animParams[0x3c];
    u8 lookParams[0x30];
    u8 pathParams[0x34];
    u8 stateParams[0x1c];
    s32 coord;
    CActor *pet;
    u8 *petPos;

    switch (message) {
        case 0xa:
            CAnimationControllerParams_Ctor(animParams);
            CGradualLookAtControllerParams_Ctor(lookParams);
            CWaypointControllerParams_Ctor(pathParams);
            CCoreStateControllerParams_Ctor(stateParams);
            ((CCoreStateControllerParams *) stateParams)->menuState = 0;
            Actor_PushController(character, 0x26, stateParams, self);
            *(u8 **) (animParams + 0x20)                         = *(u8 **) (((u8 *) self) + 4);
            ((CAnimationControllerParams *) animParams)->animId  = 0;
            ((CAnimationControllerParams *) animParams)->looping = 1;
            Actor_PushController(character, 3, animParams, 0);
            ((CAnimationControllerParams *) animParams)->animId  = 0x29;
            ((CAnimationControllerParams *) animParams)->looping = 0;
            Actor_PushController(character, 3, animParams, 0);
            ((CAnimationControllerParams *) animParams)->looping     = 1;
            ((CAnimationControllerParams *) animParams)->targetActor = 0;
            ((CAnimationControllerParams *) animParams)->animId      = 0;
            Actor_PushController(character, 3, animParams, 0);
            ((CAnimationControllerParams *) animParams)->animId  = 0x52;
            ((CAnimationControllerParams *) animParams)->looping = 0;
            Actor_PushController(character, 3, animParams, 0);
            pet                                                       = self->actor;
            petPos                                                    = (u8 *) &pet->pos.x;
            coord                                                     = pet->pos.x;
            tempPos[2]                                                = coord;
            ((CGradualLookAtControllerParams *) lookParams)->targetX  = coord;
            coord                                                     = *(s32 *) (petPos + 4);
            tempPos[3]                                                = coord;
            ((CGradualLookAtControllerParams *) lookParams)->targetY  = coord;
            coord                                                     = *(s32 *) (petPos + 8);
            tempPos[4]                                                = coord;
            ((CGradualLookAtControllerParams *) lookParams)->targetZ  = coord;
            ((CGradualLookAtControllerParams *) lookParams)->turnAnim = 7;
            Actor_PushController(character, 0x10, lookParams, 0);
            pet                                                       = self->actor;
            petPos                                                    = (u8 *) &pet->pos.x;
            coord                                                     = pet->pos.x;
            tempPos[5]                                                = coord;
            ((CWaypointControllerParams *) pathParams)->unk_10        = coord;
            coord                                                     = *(s32 *) (petPos + 4);
            tempPos[6]                                                = coord;
            ((CWaypointControllerParams *) pathParams)->unk_14        = coord;
            coord                                                     = *(s32 *) (petPos + 8);
            tempPos[0]                                                = 0xa000;
            tempPos[1]                                                = 0xa000;
            ((CWaypointControllerParams *) pathParams)->arrivalRadius = 0xa000;
            tempPos[7]                                                = coord;
            ((CWaypointControllerParams *) pathParams)->unk_18        = coord;
            Actor_PushController(character, 0x1b, pathParams, 0);
            ControllerParams_Dtor(stateParams);
            ControllerParams_Dtor(pathParams);
            ControllerParams_Dtor(lookParams);
            ControllerParams_Dtor(animParams);
            return 2;
        default:
            return 0;
    }
}
