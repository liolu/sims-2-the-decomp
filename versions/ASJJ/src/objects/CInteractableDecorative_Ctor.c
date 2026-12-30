/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void *ObjectDef_GetObject(s32);
void IInteractablePlaceable_Ctor(void *, M2C_UNK, M2C_UNK);
extern M2C_UNK IInteractableMonthly_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableDecorative_vtable;
extern M2C_UNK data_02133944;

/* Creates a decorative piece of furniture (id objectId: plant, painting, aquarium...) with the "Admire" action
 * (0x0D). */
void *CInteractableDecorative_Ctor(CInteractableDecorative *self, M2C_UNK owner, s32 objectId) {
    u8 *bytes = (u8 *) self;
    s32 slot;
    s32 moved;
    u8 *entry;

    IInteractablePlaceable_Ctor(self, owner, 0);
    self->vtable           = &IInteractableMonthly_vtable;
    self->pocketableVtable = &IPocketable_vtable;
    self->objectId         = objectId;
    self->unk_54           = (s32) M2C_FIELD(ObjectDef_GetObject(objectId), s16 *, 0xE);
    self->unk_58           = 0;
    self->unk_59           = 1;
    self->vtable           = &CInteractableDecorative_vtable;
    self->pocketableVtable = &data_02133944;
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
    bytes[0x10 + self->insertIndex] = 0xD;
    self->insertIndex               = self->insertIndex + 1;
    self->actionCount               = self->actionCount + 1;
    return self;
}
