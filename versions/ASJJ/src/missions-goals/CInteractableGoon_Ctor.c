/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableGoon_vtable;
extern u8 gState;
extern GameWorld *gWorld;

s32 Npc_HasQuest(void *a, s32 b, s32 c);

/* Creates the goon interaction: "Payoff" (0x4F) only with quest 0x87C active, in the reactor room (0xB), and with
 * at least 1500 money. */
void *CInteractableGoon_Ctor(void *self, void *actor) {
    u8 *p;
    u8 *state;
    s32 i;
    s32 action;
    u8 *slotPtr;

    p                                       = (u8 *) self;
    ((IInteractable *) p)->vtable           = (void *) &IInteractable_vtable;
    ((IInteractable *) p)->actor            = actor;
    ((IInteractable *) p)->actionCount      = 0;
    ((IInteractable *) p)->insertIndex      = 0;
    ((IInteractable *) p)->savedActionCount = 0;
    ((IInteractable *) p)->unk_1C           = 1;
    ((IInteractable *) p)->vtable           = (void *) &CInteractableGoon_vtable;
    state                                   = *(u8 **) &gState;
    if ((*(u32 *) state & 0x20) == 0) {
        if (Npc_HasQuest(state + 0x21e4, 0x87C, -1) != 0) {
            if (gWorld->roomId == 0xB) {
                if (*(s32 *) (*(u8 **) &gState + 0x2000 + 0xf68) >= 0x5DC) {
                    i = ((IInteractable *) p)->actionCount;
                    if (i > ((IInteractable *) p)->insertIndex) {
                        do {
                            slotPtr = p + (i - 1);
                            action  = slotPtr[0x10];
                            slotPtr = p + i;
                            i -= 1;
                            slotPtr[0x10] = action;
                        } while (i > ((IInteractable *) p)->insertIndex);
                    }
                    p[0x10 + ((IInteractable *) p)->insertIndex] = 0x4F;
                    ((IInteractable *) p)->insertIndex += 1;
                    ((IInteractable *) p)->actionCount += 1;
                }
            }
        }
    }
    return self;
}
