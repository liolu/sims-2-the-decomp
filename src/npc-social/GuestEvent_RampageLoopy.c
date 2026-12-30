/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Call from a deranged guest (text 0x8BC): another guest is wrecking the hotel; sets the angry mood (1) on NPC
 * target, the one complained about. */
void GuestEvent_RampageLoopy(s32 caller, s32 target) {
    Npc_SetMood((target * 0x2C) + (((s32) gState) + 0x21DC), 1, 0);
}
