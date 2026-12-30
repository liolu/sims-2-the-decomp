/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern u8 IPocketable_vtable;
extern u8 CInteractableZoltron_vtable;
extern u8 data_02134d28;
void *ObjectDef_GetObject(s32);
void IInteractablePlaceable_Ctor(void *, s32, s32, s32);

/* Creates the Zoltron machine (object 0xB8) with the "Tell Fortune" action (0x1A). */
void *CInteractableZoltron_Ctor(u8 *self, s32 owner, s32 objectId) {
    s32 slot;
    s32 moved;
    u8 *entry;

    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    ((CInteractableZoltron *) self)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableZoltron *) self)->objectId         = objectId;
    ((CInteractableZoltron *) self)->unk_54           = (s32) * (s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xe);
    ((CInteractableZoltron *) self)->unk_58           = 0;
    ((CInteractableZoltron *) self)->unk_59           = 1;
    ((CInteractableZoltron *) self)->vtable           = &CInteractableZoltron_vtable;
    ((CInteractableZoltron *) self)->pocketableVtable = &data_02134d28;
    slot                                              = ((CInteractableZoltron *) self)->actionCount;
    if (slot > ((CInteractableZoltron *) self)->insertIndex) {
        do {
            entry = self + (slot - 1);
            moved = entry[0x10];
            entry = self + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableZoltron *) self)->insertIndex);
    }
    self[((CInteractableZoltron *) self)->insertIndex + 0x10] = 0x1a;
    ((CInteractableZoltron *) self)->insertIndex += 1;
    ((CInteractableZoltron *) self)->actionCount += 1;
    return self;
}
