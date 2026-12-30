/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Looks for an active quest with questId id questId and NPC npcId (-1 = all); returns its 0x4C-byte record or 0. */
void *Npc_FindQuest(u8 *npcList, u32 questId, s32 npcId) {
    u8 i;
    u32 off;
    u8 *quest;

    for (i = 0; i < 10; i++) {
        off   = i * 0x4C;
        quest = npcList + off;
        if (quest[0xA41] != 0 && questId == *(u32 *) (quest + 0xA38)) {
            if (npcId == -1) {
                return npcList + 0xA0C + off;
            }
            if (npcId == *(u16 *) (quest + 0xA00 + 0x3C)) {
                return npcList + 0xA0C + off;
            }
        }
    }
    return 0;
}
