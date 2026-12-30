/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CWatergunController_UpdateShooting();

/* Runs the water gun mode if +0x30 is 0, otherwise cancels the player's vertical velocity. */
void CWatergunController_Update(CWatergunController *self) {
    volatile s32 sp0[3];

    if (self->inputLocked == 0) {
        CWatergunController_UpdateShooting();
        return;
    }
    sp0[0]                  = 0;
    sp0[1]                  = 0;
    self->actor->velocity.y = 0;
}
