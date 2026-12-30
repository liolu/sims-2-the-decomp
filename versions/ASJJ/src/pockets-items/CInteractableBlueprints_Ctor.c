/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 CInteractableBlueprints_vtable[];

/* Creates the interaction of the blueprints (object 0x27) with the single action "Pick Up" (1). */
void CInteractableBlueprints_Ctor(u8 *self, s32 owner) {
    s32 actionId;
    u8 *slot;
    u8 *p = (u8 *) self;
    s32 index;

    *(u32 *) (self + 0x0)                                = (u32) IInteractable_vtable;
    *(s32 *) (self + 0x4)                                = owner;
    ((CInteractableBlueprints *) self)->actionCount      = 0;
    ((CInteractableBlueprints *) self)->insertIndex      = 0;
    ((CInteractableBlueprints *) self)->savedActionCount = 0;
    ((CInteractableBlueprints *) self)->unk_1C           = 1;
    *(u32 *) (self + 0x0)                                = (u32) CInteractableBlueprints_vtable;
    index                                                = ((CInteractableBlueprints *) self)->actionCount;
    if (index > ((CInteractableBlueprints *) self)->insertIndex) {
        do {
            slot     = p + (index - 1);
            actionId = slot[0x10];
            slot     = p + index;
            index -= 1;
            slot[0x10] = actionId;
        } while (index > ((CInteractableBlueprints *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableBlueprints *) self)->insertIndex] = 1;
    ((CInteractableBlueprints *) self)->insertIndex              = ((CInteractableBlueprints *) self)->insertIndex + 1;
    ((CInteractableBlueprints *) self)->actionCount              = ((CInteractableBlueprints *) self)->actionCount + 1;
}
