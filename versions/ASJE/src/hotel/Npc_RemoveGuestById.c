/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void Npc_RemoveGuest(s32, s32, s32);

/* Makes the guest with NPC id npcId leave the hotel; a non-zero pay means they pay for their stay. */
void Npc_RemoveGuestById(s32 npcs, s32 npcId, s32 pay) {
    u8 i;
    for (i = 0; i < 5; i++) {
        if (npcId == *(u8 *) (npcs + i * 8 + 0x9e8)) {
            Npc_RemoveGuest(npcs, i, pay);
            return;
        }
    }
}
