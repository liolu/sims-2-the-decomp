/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern void *IInteractable_vtable;
extern void *CInteractablePileOfMoney_vtable;

/* Creates the money pallet (object 0x2F) with the "Take $@1" action (0x17). */
void CInteractablePileOfMoney_Ctor(void *self, s32 actor) {
    u8 *p = (u8 *) self;
    s32 i;
    s32 v;
    u8 *slotPtr;

    ((IInteractable *) p)->vtable           = &IInteractable_vtable;
    *(s32 *) (p + 4)                        = actor;
    ((IInteractable *) p)->actionCount      = 0;
    ((IInteractable *) p)->insertIndex      = 0;
    ((IInteractable *) p)->savedActionCount = 0;
    ((IInteractable *) p)->unk_1C           = 1;
    ((IInteractable *) p)->vtable           = &CInteractablePileOfMoney_vtable;
    i                                       = ((IInteractable *) p)->actionCount;
    if (i > ((IInteractable *) p)->insertIndex) {
        do {
            slotPtr = p + (i - 1);
            v       = slotPtr[0x10];
            slotPtr = p + i;
            i -= 1;
            slotPtr[0x10] = v;
        } while (i > ((IInteractable *) p)->insertIndex);
    }
    p[0x10 + ((IInteractable *) p)->insertIndex] = 0x17;
    ((IInteractable *) p)->insertIndex += 1;
    ((IInteractable *) p)->actionCount += 1;
}
