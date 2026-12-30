/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 gState;
M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);

/* Call from a deranged guest (text 0x8B6): everybody parties; sets the deranged mood (4) on the 57 NPCs of table
 * State+0x21E4. */
void GuestEvent_EverybodyLoopyLoopy(void) {
    s32 npcIndex;
    s32 offset;
    npcIndex = 0;
    offset   = 0;
    do {
        Npc_SetMood(gState + 0x21E4 + offset, 4, 0);
        npcIndex += 1;
        offset += 0x2C;
    } while (npcIndex < 0x39);
}
