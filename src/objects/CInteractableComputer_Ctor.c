/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void *ObjectDef_GetObject();
M2C_UNK IInteractablePlaceable_Ctor(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableComputer_vtable;
extern M2C_UNK data_02133bf0;

/* Creates the computer (object 0x67) with the "Spam Sim" action (0x52), on top of the furniture actions. */
void *CInteractableComputer_Ctor(CInteractableComputer *self, M2C_UNK owner) {
    s32 moved;
    u8 *entry;
    u8 *bytes = (u8 *) self;
    s32 slot;
    u8 temp_r1;
    u8 *temp_r0;

    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    self->pocketableVtable = &IPocketable_vtable;
    self->objectId         = 0x67;
    self->unk_54           = *(s16 *) ((u8 *) ObjectDef_GetObject() + 0xE);
    self->unk_58           = 0;
    self->unk_59           = 1;
    self->vtable           = &CInteractableComputer_vtable;
    self->pocketableVtable = &data_02133bf0;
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
    entry             = bytes + self->insertIndex;
    entry[0x10]       = 0x52;
    self->insertIndex = self->insertIndex + 1;
    self->actionCount = self->actionCount + 1;
    return self;
}
