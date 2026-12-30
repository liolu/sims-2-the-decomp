#include "classes.h"
#include "m2c.h"

/* Chooses the next NPC who will come to the reception (+0x9E0, 0x3F = random); called after a successful
 * advertisement from the spam menu. */
void Npc_SetNextArrival(NpcState *npcs, s32 npcId) {
    npcs->nextArrival = npcId;
}
