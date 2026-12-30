/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableComputer_vtable;
extern M2C_UNK data_02133bf0;

/* Full destructor of the computer interaction (CInteractableComputer): detaches the actor and notifies the GPMenu,
 * without freeing the memory. */
void *CInteractableComputer_Dtor(CInteractableComputer *self) {
    self->vtable           = &CInteractableComputer_vtable;
    self->pocketableVtable = &data_02133bf0;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
