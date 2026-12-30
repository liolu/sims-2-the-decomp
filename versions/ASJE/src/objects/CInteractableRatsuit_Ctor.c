/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable;
extern u8 CInteractableRatsuit_vtable;
extern s32 gState;

/* Creates the rat suit (object 5): "Wear Rat Suit"(0x35), or"Remove Suit" (0x36) if State flag 0x20 is set. */
void CInteractableRatsuit_Ctor(u8 *self, s32 owner) {
    s32 slot;
    s32 moved;
    u8 *entry;

    *(u32 *) self                                     = (u32) &IInteractable_vtable;
    *(s32 *) (self + 4)                               = owner;
    ((CInteractableRatsuit *) self)->actionCount      = 0;
    ((CInteractableRatsuit *) self)->insertIndex      = 0;
    ((CInteractableRatsuit *) self)->savedActionCount = 0;
    ((CInteractableRatsuit *) self)->unk_1C           = 1;
    *(u32 *) self                                     = (u32) &CInteractableRatsuit_vtable;
    if (!(*(volatile s32 *) gState & 0x20)) {
        slot = ((CInteractableRatsuit *) self)->actionCount;
        if (slot > ((CInteractableRatsuit *) self)->insertIndex) {
            do {
                entry = self + (slot - 1);
                moved = entry[0x10];
                entry = self + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > ((CInteractableRatsuit *) self)->insertIndex);
        }
        *(u8 *) (self + ((CInteractableRatsuit *) self)->insertIndex + 0x10) = 0x35;
        ((CInteractableRatsuit *) self)->insertIndex = ((CInteractableRatsuit *) self)->insertIndex + 1;
        ((CInteractableRatsuit *) self)->actionCount = ((CInteractableRatsuit *) self)->actionCount + 1;
        return;
    }
    slot = ((CInteractableRatsuit *) self)->actionCount;
    if (slot > ((CInteractableRatsuit *) self)->insertIndex) {
        do {
            entry = self + (slot - 1);
            moved = entry[0x10];
            entry = self + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableRatsuit *) self)->insertIndex);
    }
    *(u8 *) (self + ((CInteractableRatsuit *) self)->insertIndex + 0x10) = 0x36;
    ((CInteractableRatsuit *) self)->insertIndex                         = ((CInteractableRatsuit *) self)->insertIndex + 1;
    ((CInteractableRatsuit *) self)->actionCount                         = ((CInteractableRatsuit *) self)->actionCount + 1;
}
