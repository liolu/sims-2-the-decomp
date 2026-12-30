/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern u8 IInteractable_vtable;
extern u8 CInteractableFreezerMeat_vtable;

/* Creates the freezer meat (object 0x23) with the "Punch" action (0x1B). */
void CInteractableFreezerMeat_Ctor(u8 *self, s32 actor) {
    s32 i;
    s32 moved;
    u8 *slotPtr;
    ((CInteractableFreezerMeat *) self)->vtable           = &IInteractable_vtable;
    *(s32 *) (self + 4)                                   = actor;
    ((CInteractableFreezerMeat *) self)->actionCount      = 0;
    ((CInteractableFreezerMeat *) self)->insertIndex      = 0;
    ((CInteractableFreezerMeat *) self)->savedActionCount = 0;
    ((CInteractableFreezerMeat *) self)->unk_1C           = 1;
    ((CInteractableFreezerMeat *) self)->vtable           = &CInteractableFreezerMeat_vtable;
    i                                                     = ((CInteractableFreezerMeat *) self)->actionCount;
    if (i > ((CInteractableFreezerMeat *) self)->insertIndex) {
        do {
            slotPtr = self + (i - 1);
            moved   = slotPtr[0x10];
            slotPtr = self + i;
            i -= 1;
            slotPtr[0x10] = moved;
        } while (i > ((CInteractableFreezerMeat *) self)->insertIndex);
    }
    self[((CInteractableFreezerMeat *) self)->insertIndex + 0x10] = 0x1b;
    ((CInteractableFreezerMeat *) self)->insertIndex += 1;
    ((CInteractableFreezerMeat *) self)->actionCount += 1;
}
