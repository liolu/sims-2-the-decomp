/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CVacuumController_UpdateSuction();

/* Runs the vacuum if the controls are free (+0x2C = 0), otherwise cancels the player's vertical velocity. */
void CVacuumController_Update(CVacuumController *self) {
    volatile s32 sp0[3];

    if (self->inputLocked == 0) {
        CVacuumController_UpdateSuction();
        return;
    }
    sp0[0]                  = 0;
    sp0[1]                  = 0;
    self->actor->velocity.y = 0;
}
