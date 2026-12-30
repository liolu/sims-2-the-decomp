/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_StartConversation(s32, u16);
s32 Npc_IsConversationRepeatable(s32, u16);
M2C_UNK IInteractable_RemoveAction(void *, M2C_UNK);
extern GameState *gState;

/* Starts the waiting conversation of the NPC (table State +0x2FA4) and removes "What's up?" (6) if it cannot be
 * repeated. */
s32 CInteractableCommanderNotGoon_DoAction(CInteractableCommanderNotGoon *self) {
    if (Npc_IsConversationRepeatable(((s32) gState) + 0x2FA4, M2C_FIELD(M2C_FIELD(((void *) self), void **, 4), u16 *, 0xA)) ==
        0) {
        IInteractable_RemoveAction(self, 6);
    }
    Npc_StartConversation(((s32) gState) + 0x2FA4, M2C_FIELD(M2C_FIELD(((void *) self), void **, 4), u16 *, 0xA));
    return 6;
}
