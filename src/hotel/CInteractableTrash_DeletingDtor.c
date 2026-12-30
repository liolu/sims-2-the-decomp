/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableTrash_vtable;
extern M2C_UNK data_02134ae8;

/* Deleting destructor of a debris interaction (CInteractableTrash): detaches the actor, notifies the GPMenu, then
 * frees the memory. */
void *CInteractableTrash_DeletingDtor(CInteractableTrash *self) {
    self->vtable           = &CInteractableTrash_vtable;
    self->pocketableVtable = &data_02134ae8;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
