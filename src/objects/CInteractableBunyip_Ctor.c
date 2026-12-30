/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 IPocketable_vtable;
extern u8 CInteractableBunyip_vtable;
extern u8 data_02133a7c;

void IInteractablePlaceable_Ctor(u8 *a, void *b, s32 c, s32 d);
void *ObjectDef_GetObject(void *a);

/* Creates the "Pet Bunyip" interaction (object 0x5D) with the feed action (0x19). */
u8 *CInteractableBunyip_Ctor(u8 *self, void *owner, void *objectId) {
    s32 moved;
    u8 *entry;
    u8 *bytes = (u8 *) self;
    void *definition;
    s32 slot;
    volatile s32 pad;
    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    ((CInteractableBunyip *) self)->pocketableVtable = &IPocketable_vtable;
    *(void **) (self + 0x50)                         = objectId;
    definition                                       = ObjectDef_GetObject(objectId);
    ((CInteractableBunyip *) self)->unk_54           = *(s16 *) ((u8 *) definition + 0xe);
    ((CInteractableBunyip *) self)->unk_58           = 0;
    ((CInteractableBunyip *) self)->unk_59           = 1;
    ((CInteractableBunyip *) self)->vtable           = &CInteractableBunyip_vtable;
    ((CInteractableBunyip *) self)->pocketableVtable = &data_02133a7c;
    slot                                             = ((CInteractableBunyip *) self)->actionCount;
    if (slot > ((CInteractableBunyip *) self)->insertIndex) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableBunyip *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableBunyip *) self)->insertIndex] = 0x19;
    ((CInteractableBunyip *) self)->insertIndex += 1;
    ((CInteractableBunyip *) self)->actionCount += 1;
    return self;
}
