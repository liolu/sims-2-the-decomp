/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableTestPickup_vtable;
extern M2C_UNK data_0212fd8c;
extern M2C_UNK CInteractableTakeable_vtable;
extern M2C_UNK IPocketable_vtable;

/* Full destructor of CInteractableTestPickup: restores the vtables of both base classes. */
void *CInteractableTestPickup_Dtor(CInteractableTestPickup *self) {
    self->vtable           = &CInteractableTestPickup_vtable;
    self->pocketableVtable = &data_0212fd8c;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &CInteractableTakeable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
