/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Call from a flirty guest (text 0x8DB), who is jealous; the function changes the mood to angry (1). */
void GuestEvent_TurnsAngryFlirty(s32 caller) {
    Npc_SetMood((0x2C * caller) + (((s32) gState) + 0x21DC), 1, 0);
}
