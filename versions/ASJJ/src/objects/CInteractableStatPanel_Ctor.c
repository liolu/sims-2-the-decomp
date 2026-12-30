/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK IInteractable_vtable;
extern M2C_UNK CInteractableStatPanel_vtable;

/* Creates a hotel wall panel (statistics 0x0E or music 0x0F) with the "Examine" action (0x1C). */
void CInteractableStatPanel_Ctor(u8 *self, s32 owner) {
    s32 moved;
    s32 slot;
    u8 *entry;

    ((CInteractableStatPanel *) self)->vtable           = &IInteractable_vtable;
    *(s32 *) (self + 4)                                 = owner;
    ((CInteractableStatPanel *) self)->actionCount      = 0;
    ((CInteractableStatPanel *) self)->insertIndex      = 0;
    ((CInteractableStatPanel *) self)->savedActionCount = 0;
    ((CInteractableStatPanel *) self)->unk_1C           = 1;
    ((CInteractableStatPanel *) self)->vtable           = &CInteractableStatPanel_vtable;
    slot                                                = ((CInteractableStatPanel *) self)->actionCount;
    if (slot > ((CInteractableStatPanel *) self)->insertIndex) {
        do {
            entry = self + (slot - 1);
            moved = entry[0x10];
            entry = self + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableStatPanel *) self)->insertIndex);
    }
    *(s8 *) (self + ((CInteractableStatPanel *) self)->insertIndex + 0x10) = 0x1C;
    ((CInteractableStatPanel *) self)->insertIndex = ((CInteractableStatPanel *) self)->insertIndex + 1;
    ((CInteractableStatPanel *) self)->actionCount = ((CInteractableStatPanel *) self)->actionCount + 1;
}
