/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 IPocketable_vtable;
extern u8 CInteractableShower_vtable;
extern u8 data_02134714;

void IInteractablePlaceable_Ctor(u8 *, s32, s32, s32);
void *ObjectDef_GetObject(s32);

/* Creates a shower (objects 0xB9 to 0xD0) with "Take a Shower"(0x30); every other id, the dirty version, also
 * has"Clean Up" (0x53). */
u8 *CInteractableShower_Ctor(u8 *self, s32 owner, s32 objectId) {
    s32 slot;
    u8 *entry;
    u8 moved;

    IInteractablePlaceable_Ctor(self, owner, 0, 1);
    ((CInteractableShower *) self)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableShower *) self)->objectId         = objectId;
    ((CInteractableShower *) self)->unk_54           = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xE);
    ((CInteractableShower *) self)->unk_58           = 0;
    ((CInteractableShower *) self)->unk_59           = 1;
    ((CInteractableShower *) self)->vtable           = &CInteractableShower_vtable;
    ((CInteractableShower *) self)->pocketableVtable = &data_02134714;

    slot = ((CInteractableShower *) self)->actionCount;
    if (slot > ((CInteractableShower *) self)->insertIndex) {
        do {
            entry = self + (slot - 1);
            moved = entry[0x10];
            entry = self + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableShower *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableShower *) self)->insertIndex] = 0x30;
    ((CInteractableShower *) self)->insertIndex += 1;
    ((CInteractableShower *) self)->actionCount += 1;

    if (objectId >= 0xB9 && objectId <= 0xD0 && ((objectId - 0xB9) & 1)) {
        slot = ((CInteractableShower *) self)->actionCount;
        if (slot > ((CInteractableShower *) self)->insertIndex) {
            do {
                entry = self + (slot - 1);
                moved = entry[0x10];
                entry = self + slot;
                slot -= 1;
                entry[0x10] = moved;
            } while (slot > ((CInteractableShower *) self)->insertIndex);
        }
        self[0x10 + ((CInteractableShower *) self)->insertIndex] = 0x53;
        ((CInteractableShower *) self)->insertIndex += 1;
        ((CInteractableShower *) self)->actionCount += 1;
    }
    return self;
}
