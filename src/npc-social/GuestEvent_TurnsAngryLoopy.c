/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Call from a deranged guest (text 0x8BA), who is bored; the function changes the mood to angry (1). */
void GuestEvent_TurnsAngryLoopy(s32 caller) {
    Npc_SetMood((0x2C * caller) + (((s32) gState) + 0x21DC), 1, 0);
}
