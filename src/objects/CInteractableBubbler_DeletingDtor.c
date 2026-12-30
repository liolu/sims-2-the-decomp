/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableBubbler_vtable;
extern M2C_UNK data_02133af8;

/* Destructor of the hot tub interaction (CInteractableBubbler): detaches the actor and notifies the GPMenu, then
 * frees the memory. */
void *CInteractableBubbler_DeletingDtor(CInteractableBubbler *self) {
    self->vtable           = &CInteractableBubbler_vtable;
    self->pocketableVtable = &data_02133af8;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
