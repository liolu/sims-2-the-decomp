/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_WriteBytes(s32, M2C_UNK);

/* Writes to the save the 30 conversations, the 3 requests and the 2 expected gifts (State+0x2FA4). */
void Npc_WriteConversationSave(s32 conversationData) {
    Save_WriteBytes(conversationData, 0x78);
    Save_WriteBytes(conversationData + 0x78, 0xC);
    Save_WriteBytes(conversationData + 0x84, 8);
}
