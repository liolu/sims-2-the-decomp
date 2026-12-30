/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Npc_SetConversation(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32);

/* Removes the conversation assigned to NPC npcId by giving it the empty id 0xD8. */
void Npc_ClearConversation(M2C_UNK table, M2C_UNK npcId) {
    Npc_SetConversation(table, npcId, 0xD8, 0x58, 0, 0, 0);
}
