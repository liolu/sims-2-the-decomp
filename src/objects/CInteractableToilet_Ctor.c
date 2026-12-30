/* compiler: 1.2/sp2p3 */
#include "classes.h"

extern u8 IPocketable_vtable;
extern u8 CInteractableToilet_vtable;
extern u8 data_02134a6c;

void IInteractablePlaceable_Ctor(u8 *p, s32 a, s32 b, s32 c);
u8 *ObjectDef_GetObject(s32 v);

/* Creates a toilet (objects 0xD1 to 0xE8): every other id is the dirty version, which only offers "Clean Up"
 * (0x53) instead of use (0). */
u8 *CInteractableToilet_Ctor(u8 *self, s32 owner, s32 objectId) {
    s32 slot;
    s32 moved;
    u8 *entry;

    IInteractablePlaceable_Ctor(self, owner, 1, 1);
    ((CInteractableToilet *) self)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableToilet *) self)->objectId         = objectId;
    ((CInteractableToilet *) self)->unk_54           = *(s16 *) (ObjectDef_GetObject(objectId) + 0xE);
    ((CInteractableToilet *) self)->unk_58           = 0;
    ((CInteractableToilet *) self)->unk_59           = 1;
    ((CInteractableToilet *) self)->vtable           = &CInteractableToilet_vtable;
    ((CInteractableToilet *) self)->pocketableVtable = &data_02134a6c;
    if ((objectId >= 0xD1) && (objectId <= 0xE8) && ((objectId - 0xD1) & 1)) {
        slot = ((CInteractableToilet *) self)->actionCount;
        if (slot > ((CInteractableToilet *) self)->insertIndex) {
            do {
                entry = self + (slot - 1);
                moved = entry[0x10];
                entry = self + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > ((CInteractableToilet *) self)->insertIndex);
        }
        *(u8 *) (self + ((CInteractableToilet *) self)->insertIndex + 0x10) = 0x53;
        ((CInteractableToilet *) self)->insertIndex += 1;
        ((CInteractableToilet *) self)->actionCount += 1;
    } else {
        slot = ((CInteractableToilet *) self)->actionCount;
        if (slot > ((CInteractableToilet *) self)->insertIndex) {
            do {
                entry = self + (slot - 1);
                moved = entry[0x10];
                entry = self + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > ((CInteractableToilet *) self)->insertIndex);
        }
        *(u8 *) (self + ((CInteractableToilet *) self)->insertIndex + 0x10) = 0;
        ((CInteractableToilet *) self)->insertIndex += 1;
        ((CInteractableToilet *) self)->actionCount += 1;
    }
    return self;
}
