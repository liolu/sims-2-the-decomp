/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CCrimeController_UpdateActive();

/* Runs the minigame if controls are free (+0x2D = 0), otherwise cancels the player's vertical velocity. */
void CCrimeController_Update(CCrimeController *self) {
    volatile s32 scratch[3];

    if (self->suspended == 0) {
        CCrimeController_UpdateActive();
        return;
    }
    scratch[0]              = 0;
    scratch[1]              = 0;
    self->actor->velocity.y = 0;
}
