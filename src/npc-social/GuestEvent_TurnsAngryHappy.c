/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Call from a happy guest (text 0x85E), who announces having to leave town; the function only changes the mood to
 * angry (1), without making the guest leave. */
void GuestEvent_TurnsAngryHappy(s32 caller) {
    Npc_SetMood((0x2C * caller) + (((s32) gState) + 0x21DC), 1, 0);
}
