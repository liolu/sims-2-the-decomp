/* compiler: 1.2/sp2p3 */
/* func_02038c34 from projets/madagascar/src/auto/func_02038c34.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef s32 M2C_UNK;
extern M2C_UNK Npc_ClearAllConversations();

/* Constructor of the NPC conversation table (State+0x2FAC): empties it and returns it. */
s32 Npc_ConversationTableCtor(s32 arg0) {
    Npc_ClearAllConversations();
    return arg0;
}
