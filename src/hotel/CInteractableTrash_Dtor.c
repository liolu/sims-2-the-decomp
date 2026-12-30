/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableTrash_vtable;
extern M2C_UNK data_02134ae8;

/* Complete destructor of a debris interaction (CInteractableTrash): detaches the actor and notifies the GPMenu,
 * without freeing the memory. */
void *CInteractableTrash_Dtor(CInteractableTrash *self) {
    self->vtable           = &CInteractableTrash_vtable;
    self->pocketableVtable = &data_02134ae8;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
