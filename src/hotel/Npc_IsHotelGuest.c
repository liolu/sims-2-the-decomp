/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Returns 1 if NPC npcId occupies one of the five rented rooms and is in state 5 (checked in). */
s32 Npc_IsHotelGuest(s32 npcs, s32 npcId) {
    u8 slot;

    slot = 0;
loop_1:
    if ((npcId == M2C_FIELD((npcs + (slot * 8)), u8 *, 0x9E8)) && (M2C_FIELD(((npcId * 0x2C) + npcs), s32 *, 0x10) == 5)) {
        return 1;
    }
    slot += 1;
    if ((u32) slot >= 5U) {
        return 0;
    }
    goto loop_1;
}
