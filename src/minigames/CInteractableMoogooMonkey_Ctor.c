/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableMoogooMonkey_vtable;

/* Creates the Moogoo Monkey cards (object 0x1E) with the "Play Moogoo" action (0x63). */
void CInteractableMoogooMonkey_Ctor(void *self, void *actor) {
    u8 *p = (u8 *) self;
    s32 i;
    s32 moved;
    u8 *slotPtr;

    ((IInteractable *) p)->vtable           = (void *) &IInteractable_vtable;
    ((IInteractable *) p)->actor            = actor;
    ((IInteractable *) p)->actionCount      = 0;
    ((IInteractable *) p)->insertIndex      = 0;
    ((IInteractable *) p)->savedActionCount = 0;
    ((IInteractable *) p)->unk_1C           = 1;
    ((IInteractable *) p)->vtable           = (void *) &CInteractableMoogooMonkey_vtable;
    i                                       = ((IInteractable *) p)->actionCount;
    if (i > ((IInteractable *) p)->insertIndex) {
        do {
            slotPtr = p + (i - 1);
            moved   = slotPtr[0x10];
            slotPtr = p + i;
            i -= 1;
            slotPtr[0x10] = moved;
        } while (i > ((IInteractable *) p)->insertIndex);
    }
    p[0x10 + ((IInteractable *) p)->insertIndex] = 0x63;
    ((IInteractable *) p)->insertIndex += 1;
    ((IInteractable *) p)->actionCount += 1;
}
