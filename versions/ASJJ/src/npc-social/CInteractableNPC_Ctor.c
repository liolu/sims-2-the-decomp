/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableNPC_vtable;
extern GameState *gState;
extern s32 Npc_HasQuest(void *, s32, u16);
extern s32 Hotel_IsStatueOfferingActive(void *);
extern s32 State_GetFlag(void *, s32);
extern void CInteractableNPC_BuildActions(void *, void *);

/* Creates the actions of an NPC: only "Rescue" (0x4E) if a quest 0x8B8 or 0x868 concerns it, else the normal list;
 * special case for NPC 0xD. */
u8 *CInteractableNPC_Ctor(u8 *self, void *owner) {
    s32 i;
    s32 action;
    s32 insertAt;
    u8 *slot;
    u8 *bytes;

    bytes                                         = self;
    ((CInteractableNPC *) self)->vtable           = &IInteractable_vtable;
    ((CInteractableNPC *) self)->actor            = owner;
    ((CInteractableNPC *) self)->actionCount      = 0;
    ((CInteractableNPC *) self)->insertIndex      = 0;
    ((CInteractableNPC *) self)->savedActionCount = 0;
    ((CInteractableNPC *) self)->unk_1C           = 1;
    ((CInteractableNPC *) self)->vtable           = &CInteractableNPC_vtable;
    if (Npc_HasQuest(gState->npcs, 0x8B8, ((CInteractableNPC *) self)->actor->id) != 0 ||
        Npc_HasQuest(gState->npcs, 0x868, ((CInteractableNPC *) self)->actor->id) != 0) {
        i        = ((CInteractableNPC *) bytes)->actionCount;
        insertAt = ((CInteractableNPC *) bytes)->insertIndex;
        if (i > insertAt) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
                insertAt   = ((CInteractableNPC *) bytes)->insertIndex;
            } while (i > insertAt);
        }
        slot                                     = bytes + insertAt;
        slot[0x10]                               = 0x4E;
        ((CInteractableNPC *) self)->insertIndex = ((CInteractableNPC *) self)->insertIndex + 1;
        ((CInteractableNPC *) self)->actionCount = ((CInteractableNPC *) self)->actionCount + 1;
    } else if (Npc_HasQuest(gState->npcs, 0x87C, ((CInteractableNPC *) self)->actor->id) != 0) {
    } else if (((CInteractableNPC *) self)->actor->id == 0xD && Hotel_IsStatueOfferingActive(gState->hotel) == 0 &&
               State_GetFlag((void *) gState, 0x26) != 0) {
        i        = ((CInteractableNPC *) bytes)->actionCount;
        insertAt = ((CInteractableNPC *) bytes)->insertIndex;
        if (i > insertAt) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
                insertAt   = ((CInteractableNPC *) bytes)->insertIndex;
            } while (i > insertAt);
        }
        slot                                     = bytes + insertAt;
        slot[0x10]                               = 6;
        ((CInteractableNPC *) self)->insertIndex = ((CInteractableNPC *) self)->insertIndex + 1;
        ((CInteractableNPC *) self)->actionCount = ((CInteractableNPC *) self)->actionCount + 1;
    } else {
        CInteractableNPC_BuildActions(self, owner);
    }
    return self;
}
