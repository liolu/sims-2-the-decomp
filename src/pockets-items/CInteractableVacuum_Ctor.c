/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableVacuum_vtable;

/* Creates the vacuum cleaner to pick up (object 4) with the action "Pick Up" (1). */
void CInteractableVacuum_Ctor(u8 *self, s32 owner) {
    s32 index;
    u8 actionId;
    u8 *slot;

    ((CInteractableVacuum *) self)->vtable           = &IInteractable_vtable;
    *(s32 *) (self + 4)                              = owner;
    ((CInteractableVacuum *) self)->actionCount      = 0;
    ((CInteractableVacuum *) self)->insertIndex      = 0;
    ((CInteractableVacuum *) self)->savedActionCount = 0;
    ((CInteractableVacuum *) self)->unk_1C           = 1;
    ((CInteractableVacuum *) self)->vtable           = &CInteractableVacuum_vtable;
    index                                            = ((CInteractableVacuum *) self)->actionCount;
    if (index > ((CInteractableVacuum *) self)->insertIndex) {
        do {
            slot     = self + (index - 1);
            actionId = slot[0x10];
            slot     = self + index;
            index -= 1;
            slot[0x10] = actionId;
        } while (index > ((CInteractableVacuum *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableVacuum *) self)->insertIndex] = 1;
    ((CInteractableVacuum *) self)->insertIndex += 1;
    ((CInteractableVacuum *) self)->actionCount += 1;
}
