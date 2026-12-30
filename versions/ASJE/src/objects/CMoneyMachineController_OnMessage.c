/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_PushController();
u8 *Actor_FindNearestUsePoint();
void ControllerParams_Dtor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CWaypointControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CCoreStateControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CSFXControllerParams_Ctor(void *);
s32 Random_Chance(s32);
void Pocket_RemoveItemAt(void *, s32);
u8 *ObjectDef_GetObject();
extern u8 *gGame;
extern GameState *gState;

/* 0xB picks the mode; 0x3C prints 10 simoleons with a Random_Chance(5) of getting caught, or, in mode 1, sells
 * ingots 0x12D-0x12F and chocolate 0x13E at 1.5 times their price. */
s32 CMoneyMachineController_OnMessage(CMoneyMachineController *self, s32 message, u8 *sim) {
    volatile s32 tempPos[8];
    u8 lookParams[0x30];
    u8 pathParams[0x34];
    u8 stateParams[0x1c];
    u8 animParams[0x3c];
    struct {
        u8 a[0x24];
        u8 *p;
    } soDC;
    u8 msgParams[0x1c];
    u8 waitParams[0x4c];
    s32 sold, earnings, slot, count;
    s32 tmp;
    s32 item;
    u8 *state;
    s16 price;
    u8 *ptr;
    u8 *usePoint;
    u8 *posPtr;

    switch (message) {
        case 0xa:
            CGradualLookAtControllerParams_Ctor(lookParams);
            CWaitForControllerParams_Ctor(waitParams);
            CWaypointControllerParams_Ctor(pathParams);
            CCoreStateControllerParams_Ctor(stateParams);
            CAnimationControllerParams_Ctor(animParams);
            CSFXControllerParams_Ctor(soDC.a);
            CMessageControllerParams_Ctor(msgParams);
            Actor_PushController(sim, 0x26, stateParams, 0);
            ((CAnimationControllerParams *) animParams)->animId     = 0;
            ((CAnimationControllerParams *) animParams)->looping    = 1;
            *(u8 **) (animParams + 0x20)                            = *(u8 **) (((u8 *) self) + 4);
            ((CAnimationControllerParams *) animParams)->stopExtras = 1;
            Actor_PushController(sim, 3, animParams, 0);
            *(s16 *) ((u8 *) &soDC.p + 0x18) = 0x3c;
            *(u8 **) (msgParams + 0x10)      = *(u8 **) (((u8 *) self) + 4);
            Actor_PushController(sim, 0x21, msgParams, 0);
            *(s16 *) (soDC.a + 0x12) = 0x172;
            Actor_PushController(sim, 0x2d, soDC.a, 0);
            *(s16 *) (soDC.a + 0x12) = 0x2a0;
            soDC.p                   = (u8 *) self + 0x28;
            Actor_PushController(sim, 0x2d, soDC.a, 0);
            *(u8 **) (waitParams + 0x10)     = *(u8 **) (((u8 *) self) + 4);
            *(s16 *) ((u8 *) &soDC.p + 0x3c) = 0x1e;
            Actor_PushController(sim, 8, waitParams, 0);
            *(s16 *) (soDC.a + 0x12) = 0x10f;
            Actor_PushController(sim, 0x2d, soDC.a, 0);
            ((CAnimationControllerParams *) animParams)->animId     = 0x29;
            ((CAnimationControllerParams *) animParams)->stopExtras = 0;
            Actor_PushController(sim, 3, animParams, 0);
            ((CAnimationControllerParams *) animParams)->animId = 0xc8;
            Actor_PushController(sim, 3, animParams, 0);
            ((CAnimationControllerParams *) animParams)->animId  = 0x18;
            *(u8 **) (animParams + 0x20)                         = sim;
            ((CAnimationControllerParams *) animParams)->looping = 0;
            Actor_PushController(sim, 3, animParams, 0);
            ptr                                                      = *(u8 **) (((u8 *) self) + 4);
            posPtr                                                   = ptr + 0x78;
            tmp                                                      = *(s32 *) (ptr + 0x78);
            tempPos[2]                                               = tmp;
            ((CGradualLookAtControllerParams *) lookParams)->targetX = tmp;
            tmp                                                      = *(s32 *) (posPtr + 4);
            tempPos[3]                                               = tmp;
            ((CGradualLookAtControllerParams *) lookParams)->targetY = tmp;
            tmp                                                      = *(s32 *) (posPtr + 8);
            tempPos[4]                                               = tmp;
            ((CGradualLookAtControllerParams *) lookParams)->targetZ = tmp;
            Actor_PushController(sim, 0x10, lookParams, 0);
            tempPos[0]                                                = 0x1000;
            tempPos[1]                                                = 0x1000;
            ((CWaypointControllerParams *) pathParams)->arrivalRadius = 0x1000;
            usePoint                                                  = Actor_FindNearestUsePoint(self->actor, sim + 0x78);
            tmp                                                       = *(s32 *) (usePoint + 4);
            tempPos[5]                                                = tmp;
            ((CWaypointControllerParams *) pathParams)->unk_10        = tmp;
            posPtr                                                    = usePoint + 4;
            tmp                                                       = *(s32 *) (posPtr + 4);
            tempPos[6]                                                = tmp;
            ((CWaypointControllerParams *) pathParams)->unk_14        = tmp;
            tmp                                                       = *(s32 *) (posPtr + 8);
            tempPos[7]                                                = tmp;
            ((CWaypointControllerParams *) pathParams)->unk_18        = tmp;
            Actor_PushController(sim, 0x1b, pathParams, 0);
            ControllerParams_Dtor(msgParams);
            ControllerParams_Dtor(soDC.a);
            ControllerParams_Dtor(animParams);
            ControllerParams_Dtor(stateParams);
            ControllerParams_Dtor(pathParams);
            ControllerParams_Dtor(waitParams);
            ControllerParams_Dtor(lookParams);
            return 2;
        case 0x3c:
            if (self->sellMode != 0) {
                earnings = 0;
                do {
                    sold  = 0;
                    slot  = 0;
                    count = gState->pocketCount;
                    if (count > 0) {
                        do {
                            item = ((u16 *) gState->pockets)[slot];
                            if ((item >= 0x12d && item <= 0x12f) || item == 0x13e) {
                                price = *(s16 *) (ObjectDef_GetObject() + 0xe);
                                sold  = 1;
                                earnings += price + (price >> 1);
                                Pocket_RemoveItemAt(gState->player, slot);
                                break;
                            }
                            slot += 1;
                        } while (slot < count);
                    }
                } while (sold != 0);
                state                             = ((u8 *) gState);
                ptr                               = state + 0x2f60;
                *(s32 *) (state + 0x2000 + 0xf60) = *(s32 *) (state + 0x2000 + 0xf60) + earnings;
                tmp                               = *(s32 *) (state + 0x2000 + 0xf60);
                if (tmp > 0xf423f) {
                    *(s32 *) ptr = 0xf423f;
                } else if (tmp < 0) {
                    *(s32 *) ptr = 0;
                }
                if (earnings > 0) {
                    ptr[0xc]           = 1;
                    *(s32 *) (ptr + 4) = *(s32 *) (ptr + 4) + earnings;
                    tmp                = *(s32 *) (ptr + 4);
                    if (tmp > 0xf423f || tmp < 0) {
                        *(s32 *) (ptr + 4) = 0xf423f;
                    }
                } else {
                    *(s32 *) (ptr + 8) = *(s32 *) (ptr + 8) - earnings;
                    tmp                = *(s32 *) (ptr + 8);
                    if (tmp > 0xf423f || tmp < 0) {
                        *(s32 *) (ptr + 8) = 0xf423f;
                    }
                }
            } else {
                state                             = ((u8 *) gState);
                ptr                               = state + 0x2f60;
                *(s32 *) (state + 0x2000 + 0xf60) = *(s32 *) (state + 0x2000 + 0xf60) + 10;
                tmp                               = *(s32 *) (state + 0x2000 + 0xf60);
                if (tmp > 0xf423f) {
                    *(s32 *) ptr = 0xf423f;
                } else if (tmp < 0) {
                    *(s32 *) ptr = 0;
                }
                ptr[0xc]           = 1;
                *(s32 *) (ptr + 4) = *(s32 *) (ptr + 4) + 10;
                tmp                = *(s32 *) (ptr + 4);
                if (tmp > 0xf423f || tmp < 0) {
                    *(s32 *) (ptr + 4) = 0xf423f;
                }
                if (Random_Chance(5) != 0) {
                    state                    = gGame;
                    *(s32 *) (state + 0xe38) = 0x985;
                    *(s32 *) (state + 0xe3c) = -1;
                    state[0xe40]             = 0;
                    self->gotCaught          = 1;
                }
            }
            return 2;
        case 0xb:
            if (sim != 0) {
                tmp = 1;
            } else {
                tmp = 0;
            }
            self->sellMode = tmp;
            return 2;
        default:
            return 0;
    }
}
