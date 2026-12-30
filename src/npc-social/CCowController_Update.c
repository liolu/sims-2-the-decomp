/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct T {
    u8 pad[0x20];
    s32 x20;
    u8 b24;
    u8 pad25[3];
} T;
void CRandomWalkControllerParams_Ctor(T *);
s32 CControllerManager_HasController(void *, s32, s32);
void Actor_AddController(s32, s32, T *, void *);
void ControllerParams_Dtor(void *);

/* Counts down +0x38 and restarts the slow random walk if the cow no longer has a 0xA controller and is not busy
 * (+0x36). */
void CCowController_Update(CCowController *self) {
    volatile s32 speed[2];
    T walkParams;
    s32 timer = self->waitTimer;
    if (timer > 0) {
        if (self->isWandering == 0) {
            self->waitTimer = timer - 1;
        }
    }
    self->tipStarted = 0;
    if (self->isBusy != 0) {
        return;
    }
    if (CControllerManager_HasController(((u8 *) self->actor) + 0xe0, 10, 0)) {
        return;
    }
    CRandomWalkControllerParams_Ctor(&walkParams);
    walkParams.b24 = 0;
    speed[0]       = 0x4cc;
    speed[1]       = 0x4cc;
    walkParams.x20 = 0x4cc;
    Actor_AddController((s32) self->actor, 10, &walkParams, self);
    ControllerParams_Dtor(&walkParams);
}
