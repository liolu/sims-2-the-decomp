/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_ReadBytes(s32, M2C_UNK);

/* Reads from the save the 30 conversations (0x78 bytes), the 3 requests and the 2 expected gifts (State+0x2FA4). */
void Npc_ReadConversationSave(s32 conversationData) {
    Save_ReadBytes(conversationData, 0x78);
    Save_ReadBytes(conversationData + 0x78, 0xC);
    Save_ReadBytes(conversationData + 0x84, 8);
}
