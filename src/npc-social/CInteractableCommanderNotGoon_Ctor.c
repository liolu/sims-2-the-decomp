/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 Npc_GetConversation(void *arg0, u16 arg1);
extern u8 IInteractable_vtable[];
extern u8 CInteractableCommanderNotGoon_vtable[];
extern GameState *gState;

/* Creates the NPC interaction with "What's up?" (6), only if a conversation is waiting (value other than 0xD8). */
void *CInteractableCommanderNotGoon_Ctor(void *self, CActor *owner) {
    u8 *bytes = (u8 *) self;
    s32 i;
    s32 action;
    u8 *slot;

    *(u8 **) bytes          = IInteractable_vtable;
    *(void **) (bytes + 4)  = owner;
    *(s32 *) (bytes + 8)    = 0;
    *(s32 *) (bytes + 0xC)  = 0;
    *(s32 *) (bytes + 0x14) = 0;
    *(s8 *) (bytes + 0x1C)  = 1;
    *(u8 **) bytes          = CInteractableCommanderNotGoon_vtable;
    if (Npc_GetConversation(gState->conversations, owner->id) != 0xD8) {
        i = *(s32 *) (bytes + 8);
        if (i > *(s32 *) (bytes + 0xC)) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > *(s32 *) (bytes + 0xC));
        }
        bytes[*(s32 *) (bytes + 0xC) + 0x10] = 6;
        *(s32 *) (bytes + 0xC)               = *(s32 *) (bytes + 0xC) + 1;
        *(s32 *) (bytes + 8)                 = *(s32 *) (bytes + 8) + 1;
    }
    return bytes;
}
