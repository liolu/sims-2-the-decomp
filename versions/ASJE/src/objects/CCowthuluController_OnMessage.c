/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_PushController();
void ControllerParams_Dtor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void CKillControllerParams_Ctor(void *);
void CCoreStateControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void State_SetFlag(void *, s32, s32);
extern u8 *gState;

/* Message 10: the Sim (sim) comes over, holds the branding iron (object 0x26), brandishes it, then Cowthulu is
 * removed; message 0x39 sets State flag 0x24. */
s32 CCowthuluController_OnMessage(CCowthuluController *self, s32 message, u8 *sim) {
    volatile s32 tempPos[6];
    u8 pathParams[0x34];
    u8 lookParams[0x30];
    u8 animParams[0x3c];
    u8 attachParams[0x24];
    u8 killParams[0x18];
    u8 stateParams[0x1c];
    u8 msgParams[0x20];
    s32 coord;
    CActor *statue;
    u8 *posPtr;

    switch (message) {
        case 0xa:
            CWaypointControllerParams_Ctor(pathParams);
            CGradualLookAtControllerParams_Ctor(lookParams);
            CAnimationControllerParams_Ctor(animParams);
            CAttachObjectControllerParams_Ctor(attachParams);
            CKillControllerParams_Ctor(killParams);
            CCoreStateControllerParams_Ctor(stateParams);
            CMessageControllerParams_Ctor(msgParams);
            ((CKillControllerParams *) killParams)->victim = self->actor;
            Actor_PushController(sim, 0x1e, killParams, 0);
            ((CMessageControllerParams *) msgParams)->message = 0x39;
            *(u8 **) (msgParams + 0x10)                       = *(u8 **) (((u8 *) self) + 4);
            *(u8 **) (msgParams + 0x18)                       = sim;
            Actor_PushController(sim, 0x21, msgParams, 0);
            ((CAttachObjectControllerParams *) attachParams)->unk_10 = 0x14b;
            Actor_PushController(sim, 0x22, attachParams, 0);
            ((CAnimationControllerParams *) animParams)->animId = 0x2c;
            Actor_PushController(sim, 3, animParams, 0);
            ((CAttachObjectControllerParams *) attachParams)->unk_10 = 0x26;
            Actor_PushController(sim, 0x22, attachParams, 0);
            statue                                                    = self->actor;
            posPtr                                                    = (u8 *) &statue->pos.x;
            coord                                                     = statue->pos.x;
            tempPos[0]                                                = coord;
            ((CGradualLookAtControllerParams *) lookParams)->targetX  = coord;
            coord                                                     = *(s32 *) (posPtr + 4);
            tempPos[1]                                                = coord;
            ((CGradualLookAtControllerParams *) lookParams)->targetY  = coord;
            coord                                                     = *(s32 *) (posPtr + 8);
            tempPos[2]                                                = coord;
            ((CGradualLookAtControllerParams *) lookParams)->targetZ  = coord;
            ((CGradualLookAtControllerParams *) lookParams)->turnAnim = 7;
            Actor_PushController(sim, 0x10, lookParams, 0);
            posPtr                                             = sim + 0x78;
            coord                                              = *(s32 *) (sim + 0x78);
            tempPos[3]                                         = coord;
            ((CWaypointControllerParams *) pathParams)->unk_10 = coord;
            coord                                              = *(s32 *) (posPtr + 4);
            tempPos[4]                                         = coord;
            ((CWaypointControllerParams *) pathParams)->unk_14 = coord;
            coord                                              = *(s32 *) (posPtr + 8);
            tempPos[5]                                         = coord;
            ((CWaypointControllerParams *) pathParams)->unk_18 = coord;
            Actor_PushController(sim, 0x1b, pathParams, 0);
            ControllerParams_Dtor(msgParams);
            ControllerParams_Dtor(stateParams);
            ControllerParams_Dtor(killParams);
            ControllerParams_Dtor(attachParams);
            ControllerParams_Dtor(animParams);
            ControllerParams_Dtor(lookParams);
            ControllerParams_Dtor(pathParams);
            return 2;
        case 0x39:
            Actor_PlayAnim(sim, 0, 1, 1, 0);
            State_SetFlag(gState, 0x24, 1);
            return 2;
        default:
            return 0;
    }
}
