/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern u8 IInteractableMonthly_vtable;
extern u8 IPocketable_vtable;
extern u8 CInteractableArcade_vtable;
extern u8 data_0213384c;
void IInteractablePlaceable_Ctor(u8 *a, s32 b, s32 c, s32 d);
void *ObjectDef_GetObject(s32 a);

/* Creates an arcade machine (objects 0xA4 to 0xB0, id objectId) with the action "Insert Coin ($1)" 0x18, on top of
 * the furniture actions. */
u8 *CInteractableArcade_Ctor(u8 *self, s32 owner, s32 objectId) {
    s32 v;
    u8 *entry;
    u8 *bytes = (u8 *) self;
    s32 slot;
    IInteractablePlaceable_Ctor(self, owner, 2, 0);
    ((CInteractableArcade *) self)->vtable           = &IInteractableMonthly_vtable;
    ((CInteractableArcade *) self)->pocketableVtable = &IPocketable_vtable;
    ((CInteractableArcade *) self)->objectId         = objectId;
    ((CInteractableArcade *) self)->unk_54           = *(s16 *) ((u8 *) ObjectDef_GetObject(objectId) + 0xe);
    ((CInteractableArcade *) self)->unk_58           = 0;
    ((CInteractableArcade *) self)->unk_59           = 1;
    ((CInteractableArcade *) self)->vtable           = &CInteractableArcade_vtable;
    ((CInteractableArcade *) self)->pocketableVtable = &data_0213384c;
    slot                                             = ((CInteractableArcade *) self)->actionCount;
    if (slot > ((CInteractableArcade *) self)->insertIndex) {
        do {
            entry = bytes + (slot - 1);
            v     = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = v;
        } while (slot > ((CInteractableArcade *) self)->insertIndex);
    }
    self[0x10 + ((CInteractableArcade *) self)->insertIndex] = 0x18;
    ((CInteractableArcade *) self)->insertIndex              = ((CInteractableArcade *) self)->insertIndex + 1;
    ((CInteractableArcade *) self)->actionCount              = ((CInteractableArcade *) self)->actionCount + 1;
    return self;
}
