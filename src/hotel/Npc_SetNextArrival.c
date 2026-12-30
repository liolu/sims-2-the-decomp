#include "m2c.h"

typedef struct Func02077F9CObj {
    u8 unk_000[0x9E0];
    s32 unk_9E0;
} Func02077F9CObj;

/* Chooses the next NPC who will come to the reception (+0x9E0, 0x3F = random); called after a successful
 * advertisement from the spam menu. */
void Npc_SetNextArrival(void *npcs, s32 npcId) {
    ((Func02077F9CObj *) npcs)->unk_9E0 = npcId;
}
