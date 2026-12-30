/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableChair_vtable;
extern M2C_UNK data_021336f8;

/* Full destructor of the chair interaction (CInteractableChair): detaches the actor and notifies the GPMenu,
 * without freeing the memory. */
void *CInteractableChair_Dtor(CInteractableChair *self) {
    self->vtable           = &CInteractableChair_vtable;
    self->pocketableVtable = &data_021336f8;
    self->pocketableVtable = &IPocketable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
