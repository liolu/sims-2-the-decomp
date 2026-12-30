/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Call from a sad guest (text 0x87F), who wants company; the function changes the mood to "in the mood" (2). */
void GuestEvent_TurnsInTheMoodSad(s32 caller) {
    Npc_SetMood((0x2C * caller) + (((s32) gState) + 0x21DC), 2, 0);
}
