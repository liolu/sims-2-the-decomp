/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
s32 Goal_IsMissionComplete(void *);
extern u8 *volatile gState;
extern GameWorld *gWorld;

/* Returns 1 in room 0x14 (Penthouse) while mission State+0x2F80 is 1, 2 or an unfinished 3: the furniture is then
 * locked. */
s32 Hotel_IsPenthouseOccupied(void) {
    u8 t;
    u8 *state;
    u8 *goalData;
    if (gWorld->roomId != 0x14) {
        return 0;
    }
    state    = gState;
    goalData = state + 0x2f80;
    t        = state[0x2f80];
    if (t == 0) {
        return 0;
    }
    if ((t == 3) && (Goal_IsMissionComplete(goalData) != 0)) {
        return 0;
    }
    if (gState[0x2f80] == 4) {
        return 0;
    }
    return 1;
}
