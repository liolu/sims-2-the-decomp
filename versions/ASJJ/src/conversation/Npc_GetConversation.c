/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 v;
    u8 a;
    u8 b;
    u8 f : 6;
    u8 g : 2;
} E4;

/* Returns the id of the conversation assigned to NPC npcId, or 0xD8 if it has none. */
u8 Npc_GetConversation(E4 *table, s32 npcId) {
    u8 i;
    for (i = 0; i < 0x1E; i++) {
        if (npcId == table[i].f) {
            return table[i].v;
        }
    }
    return 0xD8;
}
