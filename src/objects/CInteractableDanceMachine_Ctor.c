/* compiler: 1.2/sp2p3 */
/* near start: 9 diffs with profile "1.2/sp2p3" */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void IInteractablePlaceable_Ctor(void *, s32, s32, s32);
s16 *ObjectDef_GetObject(s32);
extern u8 IInteractableMonthly_vtable;
extern u8 IPocketable_vtable;
extern u8 CInteractableDanceMachine_vtable;
extern u8 data_02133d54;

/* Creates the "Fireworks Dance Machine"(object 0xB2) with the"Dance" action (0x20). */
void *CInteractableDanceMachine_Ctor(CInteractableDanceMachine *self, s32 owner, s32 objectId) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    s32 moved;
    u8 *entry;

    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    self->vtable           = (void *) &IInteractableMonthly_vtable;
    self->pocketableVtable = (void *) &IPocketable_vtable;
    self->objectId         = objectId;
    self->unk_54           = (s32) ObjectDef_GetObject(objectId)[7];
    self->unk_58           = 0;
    self->unk_59           = 1;
    self->vtable           = (void *) &CInteractableDanceMachine_vtable;
    self->pocketableVtable = (void *) &data_02133d54;
    slot                   = self->actionCount;
    if (slot > self->insertIndex) {
        do {
            entry = bytes + (slot - 1);
            moved = entry[0x10];
            entry = bytes + slot;
            slot -= 1;
            entry[0x10] = moved;
        } while (slot > self->insertIndex);
    }
    bytes[0x10 + self->insertIndex] = 0x20;
    self->insertIndex               = self->insertIndex + 1;
    self->actionCount               = self->actionCount + 1;
    return self;
}
