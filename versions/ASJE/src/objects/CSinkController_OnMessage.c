/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CCoreStateControllerParams_Ctor();
void Actor_PushController();
void CSFXControllerParams_Ctor();
void CAnimationControllerParams_Ctor();
void CGradualLookAtControllerParams_Ctor();
u8 *Actor_FindNearestUsePoint();
void CWaypointControllerParams_Ctor();
void ControllerParams_Dtor();
extern s32 data_0213e420;

/* Message 10: the Sim sim goes to the sink, turns toward it and plays animation 0xB0 with sound 0xF2, which is cut
 * at the end. */
s32 CSinkController_OnMessage(CSinkController *self, s32 message, s32 sim) {
    u8 paramsBuffer[0x110];
    u8 *target;
    u8 *sinkPos;
    s32 zero;
    s32 posX;
    s32 posY;
    s32 posZ;

    if (message != 0xA) {
        return 0;
    }
    CCoreStateControllerParams_Ctor(paramsBuffer + 0x2c);
    zero                                                              = 0;
    ((CCoreStateControllerParams *) (paramsBuffer + 0x2C))->menuState = zero;
    Actor_PushController(sim, 0x26, paramsBuffer + 0x2c, self);
    CSFXControllerParams_Ctor(paramsBuffer + 0x48);
    ((CSFXControllerParams *) (paramsBuffer + 0x48))->handlePtr = (u8 *) self + 0x28;
    Actor_PushController(sim, 0x2D, paramsBuffer + 0x48, self);
    CAnimationControllerParams_Ctor(paramsBuffer + 0x70);
    ((CAnimationControllerParams *) (paramsBuffer + 0x70))->animId = 0xB0;
    ((CAnimationControllerParams *) (paramsBuffer + 0x70))->unk_2C = data_0213e420;
    *(s32 *) (paramsBuffer + 0x8c)                                 = *(s32 *) (((u8 *) self) + 4);
    Actor_PushController(sim, 3, paramsBuffer + 0x70, self);
    ((CSFXControllerParams *) (paramsBuffer + 0x48))->soundId = 0xF2;
    target                                                    = *(u8 **) (((u8 *) self) + 4);
    sinkPos                                                   = target + 0x78;
    posX                                                      = ((s32 *) sinkPos)[0];
    *(s32 *) ((paramsBuffer + 0x8) + 0)                       = posX;
    *(s32 *) ((paramsBuffer + 0x60) + 0)                      = posX;
    posY                                                      = ((s32 *) sinkPos)[1];
    *(s32 *) ((paramsBuffer + 0x8) + 4)                       = posY;
    *(s32 *) ((paramsBuffer + 0x60) + 4)                      = posY;
    posZ                                                      = ((s32 *) sinkPos)[2];
    *(s32 *) ((paramsBuffer + 0x8) + 8)                       = posZ;
    *(s32 *) ((paramsBuffer + 0x60) + 8)                      = posZ;
    Actor_PushController(sim, 0x2D, paramsBuffer + 0x48, self);
    CGradualLookAtControllerParams_Ctor(paramsBuffer + 0xac);
    target                               = *(u8 **) (((u8 *) self) + 4);
    sinkPos                              = target + 0x78;
    posX                                 = ((s32 *) sinkPos)[0];
    *(s32 *) ((paramsBuffer + 0x14) + 0) = posX;
    *(s32 *) ((paramsBuffer + 0xbc) + 0) = posX;
    posY                                 = ((s32 *) sinkPos)[1];
    *(s32 *) ((paramsBuffer + 0x14) + 4) = posY;
    *(s32 *) ((paramsBuffer + 0xbc) + 4) = posY;
    posZ                                 = ((s32 *) sinkPos)[2];
    *(s32 *) ((paramsBuffer + 0x14) + 8) = posZ;
    *(s32 *) ((paramsBuffer + 0xbc) + 8) = posZ;
    Actor_PushController(sim, 0x10, paramsBuffer + 0xac, self);
    target = Actor_FindNearestUsePoint(self->actor, sim + 0x78);
    CWaypointControllerParams_Ctor(paramsBuffer + 0xdc);
    posX                                                                 = 0x1000;
    *(s32 *) (paramsBuffer + 0)                                          = posX;
    *(s32 *) (paramsBuffer + 4)                                          = posX;
    ((CWaypointControllerParams *) (paramsBuffer + 0xDC))->arrivalRadius = posX;
    posX                                                                 = ((s32 *) (target + 4))[0];
    *(s32 *) ((paramsBuffer + 0x20) + 0)                                 = posX;
    *(s32 *) ((paramsBuffer + 0xec) + 0)                                 = posX;
    posY                                                                 = ((s32 *) (target + 4))[1];
    *(s32 *) ((paramsBuffer + 0x20) + 4)                                 = posY;
    *(s32 *) ((paramsBuffer + 0xec) + 4)                                 = posY;
    posZ                                                                 = ((s32 *) (target + 4))[2];
    *(s32 *) ((paramsBuffer + 0x20) + 8)                                 = posZ;
    *(s32 *) ((paramsBuffer + 0xec) + 8)                                 = posZ;
    Actor_PushController(sim, 0x1B, paramsBuffer + 0xdc, self);
    ControllerParams_Dtor(paramsBuffer + 0xdc);
    ControllerParams_Dtor(paramsBuffer + 0xac);
    ControllerParams_Dtor(paramsBuffer + 0x70);
    ControllerParams_Dtor(paramsBuffer + 0x48);
    ControllerParams_Dtor(paramsBuffer + 0x2c);
    return 0;
}
