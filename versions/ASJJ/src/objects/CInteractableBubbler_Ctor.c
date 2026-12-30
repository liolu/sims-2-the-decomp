/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 IPocketable_vtable;
extern u8 CInteractableBubbler_vtable;
extern u8 data_021335e4;
void IInteractablePlaceable_Ctor(u8 *p, s32 a, s32 b, s32 c);
u8 *ObjectDef_GetObject(s32 p);

/* Creates the "Massage Bubbler" (object 0xB1) with the use action (0), on top of the furniture actions. */
u8 *CInteractableBubbler_Ctor(u8 *self, s32 owner, s32 objectId) {
    s32 moved;
    u8 *entry;
    u8 *bytes = (u8 *) self;
    u8 *definition;
    u8 tmp;
    u8 *dst;
    u8 *src;
    s32 j;
    s32 slot;

    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    ((CInteractableBubbler *) self)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableBubbler *) self)->objectId         = objectId;
    definition                                        = ObjectDef_GetObject(objectId);
    ((CInteractableBubbler *) self)->unk_54           = *(s16 *) (definition + 0xe);
    ((CInteractableBubbler *) self)->unk_58           = 0;
    ((CInteractableBubbler *) self)->unk_59           = 1;
    ((CInteractableBubbler *) self)->vtable           = &CInteractableBubbler_vtable;
    ((CInteractableBubbler *) self)->pocketableVtable = &data_021335e4;
    slot                                              = ((CInteractableBubbler *) self)->actionCount;
    if (slot > ((CInteractableBubbler *) self)->insertIndex) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > ((CInteractableBubbler *) self)->insertIndex);
    }
    self[((CInteractableBubbler *) self)->insertIndex + 0x10] = 0;
    ((CInteractableBubbler *) self)->insertIndex += 1;
    ((CInteractableBubbler *) self)->actionCount += 1;
    return self;
}
