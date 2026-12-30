/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IInteractableMonthly_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableDecorative_vtable;
extern M2C_UNK data_02133e58;

/* Destructor of the decorative furniture interaction (CInteractableDecorative): detaches the actor and notifies
 * the GPMenu, then frees the memory. */
void *CInteractableDecorative_DeletingDtor(CInteractableDecorative *self) {
    self->vtable           = &CInteractableDecorative_vtable;
    self->pocketableVtable = &data_02133e58;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractableMonthly_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
