/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

/* Looks for NPC npcId among the five rented rooms (npcs+0x9E4, 8 bytes each) and returns their entry {room, NPC,
 * nights}, or 0. */
s32 Npc_FindGuestRoom(s32 npcs, s32 npcId) {
    s32 entry;
    u8 slot;

    entry = 0;
    slot  = 0;
loop_1:
    if (npcId == M2C_FIELD((npcs + (slot * 8)), u8 *, 0x9E8)) {
        entry = npcs + 0x9E4 + (slot * 8);
    } else {
        slot += 1;
        if ((u32) slot < 5U) {
            goto loop_1;
        }
    }
    return entry;
}
