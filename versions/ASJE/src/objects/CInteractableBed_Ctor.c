/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 IInteractableMonthly_vtable;
extern u8 IPocketable_vtable;
extern u8 CInteractableBed_vtable;
extern u8 data_02133784;

void IInteractablePlaceable_Ctor(u8 *, s32, s32, s32);
void *ObjectDef_GetObject(s32);

/* Creates a bed with sleep (0x0B); the odd ids of the 0x6A-0x7F series, the dirty versions, also get "Make Bed"
 * (0x12). */
u8 *CInteractableBed_Ctor(u8 *self, s32 owner, s32 objectId) {
    s32 slot;
    u8 *entry;
    u8 moved;

    IInteractablePlaceable_Ctor(self, owner, 4, 0);
    ((CInteractableBed *) self)->vtable           = &IInteractableMonthly_vtable;
    ((CInteractableBed *) self)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableBed *) self)->objectId         = objectId;
    ((CInteractableBed *) self)->unk_54           = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xE);
    ((CInteractableBed *) self)->unk_58           = 0;
    ((CInteractableBed *) self)->unk_59           = 1;
    ((CInteractableBed *) self)->vtable           = &CInteractableBed_vtable;
    ((CInteractableBed *) self)->pocketableVtable = &data_02133784;

    slot = ((CInteractableBed *) self)->actionCount;
    if (slot > ((CInteractableBed *) self)->insertIndex) {
        do {
            entry = self + (slot - 1);
            moved = entry[0x10];
            entry = self + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableBed *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableBed *) self)->insertIndex] = 0xB;
    ((CInteractableBed *) self)->insertIndex += 1;
    ((CInteractableBed *) self)->actionCount += 1;

    if (objectId >= 0x6A && objectId <= 0x7F && ((objectId - 0x6A) & 1)) {
        slot = ((CInteractableBed *) self)->actionCount;
        if (slot > ((CInteractableBed *) self)->insertIndex) {
            do {
                entry = self + (slot - 1);
                moved = entry[0x10];
                entry = self + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > ((CInteractableBed *) self)->insertIndex);
        }
        self[0x10 + ((CInteractableBed *) self)->insertIndex] = 0x12;
        ((CInteractableBed *) self)->insertIndex += 1;
        ((CInteractableBed *) self)->actionCount += 1;
    }
    return self;
}
