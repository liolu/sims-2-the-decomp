/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
/* func_0202df6c from sims-2-the/src/auto/func_0202df6c.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
struct VA {
    virtual void f0();
    virtual void f1();
};
extern "C" {
extern void Actor_PushController(...);
extern void ControllerParams_Dtor(...);
extern void CFailureControllerParams_Ctor(...);
extern CPopupManager *gGame;
extern GameWorld *gWorld;

/* If the player got caught (+0x2D) and the message is closed, starts failure 7 to destination 14 and removes the
 * machine interaction. */
void CMoneyMachineController_Update(CMoneyMachineController *self) {
    s32 failParams[8];
    VA *oldMenu;
    s32 failureId;
    s32 b;
    if (self->gotCaught == 0) {
        return;
    }
    if (gGame->popupState != 0) {
        return;
    }
    CFailureControllerParams_Ctor(failParams);
    failureId     = 7;
    b             = 14;
    failParams[4] = failureId;
    failParams[5] = b;
    Actor_PushController((s32) gWorld->player, 0x33, failParams, 0);
    self->finished = 1;
    oldMenu        = *(VA **) ((u8 *) (((u8 *) self->actor)) + 0x130);
    if (oldMenu != ((void *) 0)) {
        if (oldMenu != ((void *) 0)) {
            oldMenu->f1();
        }
    }
    ControllerParams_Dtor(failParams);
}
}
