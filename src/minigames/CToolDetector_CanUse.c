/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "game.h"
#include "m2c.h"

extern GameState *gState;
extern GameWorld *gWorld;

/* Returns 1 only in the desert (room 9) and if the detector has energy left (State+0x41DC positive). */
s32 CToolDetector_CanUse(void) {
    volatile s32 sp0;
    volatile s32 sp4;
    s32 canUse;

    canUse = 0;
    if (gWorld->roomId != 9) {
        return 0;
    }
    sp0 = 0;
    sp4 = 0;
    if (gState->unk_41DC > canUse) {
        canUse = 1;
    }
    return canUse;
}
