/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 v;
    u8 a;
    u8 b;
    u8 f : 6;
    u8 g : 1;
    u8 h : 1;
} E4;

/* Returns bit 6 of the conversation of NPC npcId: it stays available after being played. Returns 0 if there is
 * none. */
s32 Npc_IsConversationRepeatable(E4 *table, s32 npcId) {
    u8 i;
    for (i = 0; i < 0x1E; i++) {
        if (npcId == table[i].f) {
            return table[i].g;
        }
    }
    return 0;
}
