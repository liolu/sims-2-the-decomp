/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Slot {
    u8 id;
    u8 pad[7];
} Slot;

typedef struct Ent {
    u8 pad[0x10];
    s32 state;
    u8 pad2[0x2c - 0x14];
} Ent;

typedef struct W {
    Ent ent[1];
    u8 pad[0x9e8 - 0x2c];
    Slot slot[5];
} W;

s32 Random_GetRange(s32, s32);

/* Picks at random a checked-in guest (state 5) other than NPC npcId; returns their id or 0x3F. */
u8 Npc_PickRandomGuest(W *npcs, s32 npcId) {
    u8 count;
    u8 lastFound;
    u8 result;
    u8 i;
    u8 guestId;
    u8 steps;
    u8 guestSlot;
    u8 k;
    u8 otherId;

    count     = 0;
    lastFound = 0;
    result    = 0x3F;
    for (i = 0; i < 5; i++) {
        guestId = npcs->slot[i].id;
        if (guestId != 0x3F && npcs->ent[guestId].state == 5 && npcId != guestId) {
            lastFound = guestId;
            count++;
        }
    }
    if (count > 1) {
        steps     = Random_GetRange(0, 0xC);
        guestSlot = 0;
        for (k = 0; k < steps; k++) {
            otherId = npcs->slot[guestSlot].id;
            if (otherId == 0x3F || npcId == otherId) {
                k--;
            } else {
                lastFound = otherId;
            }
            guestSlot++;
            if (guestSlot >= 5) {
                guestSlot = 0;
            }
        }
        return lastFound;
    }
    if (count != 0) {
        result = lastFound;
    }
    return result;
}
