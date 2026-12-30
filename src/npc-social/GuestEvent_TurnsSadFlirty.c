/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Call from a flirty guest (text 0x8DC), who compares to a fir without needles; the function changes the mood to
 * sad (3). */
void GuestEvent_TurnsSadFlirty(s32 caller) {
    Npc_SetMood((0x2C * caller) + (((s32) gState) + 0x21DC), 3, 0);
}
