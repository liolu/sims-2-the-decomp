/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_RemoveGuestById(s32, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Call from a happy guest (text 0x860): they leave the hotel and pay their bill; frees their room in the table at
 * State+0x2BC0. */
void GuestEvent_LeavesPayingHappy(M2C_UNK npcId) {
    Npc_RemoveGuestById(((s32) gState) + 0x21DC, npcId, 1);
}
