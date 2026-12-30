/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableTestPickup_vtable;
extern M2C_UNK data_0212fd8c;
extern M2C_UNK CInteractableTakeable_vtable;
extern M2C_UNK IPocketable_vtable;

/* Deleting destructor of CInteractableTestPickup; also destroys the IPocketable base at +0x20. */
void *CInteractableTestPickup_DeletingDtor(CInteractableTestPickup *self) {
    self->vtable           = &CInteractableTestPickup_vtable;
    self->pocketableVtable = &data_0212fd8c;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &CInteractableTakeable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
