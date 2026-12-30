/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void *ObjectDef_GetObject(s32);
M2C_UNK IInteractablePlaceable_Ctor(void *, M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableSarco_vtable;
extern M2C_UNK data_021346c4;

/* Creates the "Mummy Sarcophagus" (object 0x24), furniture that can only be picked up and moved. */
void *CInteractableSarco_Ctor(CInteractableSarco *self, M2C_UNK owner, s32 objectId) {
    IInteractablePlaceable_Ctor(self, owner, 0, 0);
    self->pocketableVtable = &IPocketable_vtable;
    self->objectId         = objectId;
    self->unk_54           = (s32) M2C_FIELD(ObjectDef_GetObject(objectId), s16 *, 0xE);
    self->unk_58           = 0;
    self->unk_59           = 1;
    self->vtable           = &CInteractableSarco_vtable;
    self->pocketableVtable = &data_021346c4;
    return self;
}
