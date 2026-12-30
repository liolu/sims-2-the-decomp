/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 gState;
M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);

/* Call from an angry guest (text 0x89A): everybody gets angry; sets mood 1 (angry) on the 57 NPCs of table
 * State+0x21DC. */
void GuestEvent_EverybodyAngryAngry(void) {
    s32 npcIndex;
    s32 offset;
    npcIndex = 0;
    offset   = 0;
    do {
        Npc_SetMood(gState + 0x21DC + offset, 1, 0);
        npcIndex += 1;
        offset += 0x2C;
    } while (npcIndex < 0x39);
}
