/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableToilet_vtable;
extern M2C_UNK data_02134a6c;

/* Full destructor of the toilet interaction (CInteractableToilet): detaches the actor and notifies the GPMenu,
 * without freeing the memory. */
void *CInteractableToilet_Dtor(CInteractableToilet *self) {
    self->vtable           = &CInteractableToilet_vtable;
    self->pocketableVtable = &data_02134a6c;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
