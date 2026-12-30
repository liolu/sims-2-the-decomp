/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Npc_ClearAllConversations();

/* Constructor of the NPC conversation table (State+0x2FA4): empties it and returns it. */
s32 Npc_ConversationTableCtor(s32 arg0) {
    Npc_ClearAllConversations();
    return arg0;
}
