/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 IInteractable_vtable[];
extern u8 CInteractableBills_vtable[];

/* Creates the pile of bills (object 0x0C) with the single action 0x0E, pay. */
void CInteractableBills_Ctor(u8 *self, s32 owner) {
    s32 moved;
    u8 *entry;
    u8 *bytes = (u8 *) self;
    s32 slot;

    *(u32 *) (self + 0x0)                           = (u32) IInteractable_vtable;
    *(s32 *) (self + 0x4)                           = owner;
    ((CInteractableBills *) self)->actionCount      = 0;
    ((CInteractableBills *) self)->insertIndex      = 0;
    ((CInteractableBills *) self)->savedActionCount = 0;
    ((CInteractableBills *) self)->unk_1C           = 1;
    *(u32 *) (self + 0x0)                           = (u32) CInteractableBills_vtable;
    slot                                            = ((CInteractableBills *) self)->actionCount;
    if (slot > ((CInteractableBills *) self)->insertIndex) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableBills *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableBills *) self)->insertIndex] = 0xE;
    ((CInteractableBills *) self)->insertIndex              = ((CInteractableBills *) self)->insertIndex + 1;
    ((CInteractableBills *) self)->actionCount              = ((CInteractableBills *) self)->actionCount + 1;
}
