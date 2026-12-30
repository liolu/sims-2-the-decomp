/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern void *IPocketable_vtable;
extern void *CInteractableSlotMachine_vtable;
extern void *data_021349a0;
void IInteractablePlaceable_Ctor(void *, s32, s32, s32);
void *ObjectDef_GetObject(s32);

/* Creates the slot machine (object 0xB5) with the "Insert Coin ($1)" action (0x18). */
void *CInteractableSlotMachine_Ctor(void *self, s32 actor, s32 objectId) {
    u8 *p = (u8 *) self;
    s32 i;
    s32 moved;
    u8 *slotPtr;

    IInteractablePlaceable_Ctor(self, actor, 0, 0);
    ((IInteractable *) p)->unk_4C = &IPocketable_vtable;
    ((IInteractable *) p)->unk_50 = objectId;
    ((IInteractable *) p)->unk_54 = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xE);
    ((IInteractable *) p)->unk_58 = 0;
    ((IInteractable *) p)->unk_59 = 1;
    ((IInteractable *) p)->vtable = &CInteractableSlotMachine_vtable;
    ((IInteractable *) p)->unk_4C = &data_021349a0;
    i                             = ((IInteractable *) p)->actionCount;
    if (i > ((IInteractable *) p)->insertIndex) {
        do {
            slotPtr = p + (i - 1);
            moved   = slotPtr[0x10];
            slotPtr = p + i;
            i -= 1;
            slotPtr[0x10] = moved;
        } while (i > ((IInteractable *) p)->insertIndex);
    }
    p[0x10 + ((IInteractable *) p)->insertIndex] = 0x18;
    ((IInteractable *) p)->insertIndex += 1;
    ((IInteractable *) p)->actionCount += 1;
    return self;
}
