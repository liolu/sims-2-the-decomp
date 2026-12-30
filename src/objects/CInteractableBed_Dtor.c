/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IInteractableMonthly_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableBed_vtable;
extern M2C_UNK data_021338c4;

/* Full destructor of the bed interaction (CInteractableBed): detaches the actor and notifies the GPMenu, without
 * freeing the memory. */
void *CInteractableBed_Dtor(CInteractableBed *self) {
    self->vtable           = &CInteractableBed_vtable;
    self->pocketableVtable = &data_021338c4;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractableMonthly_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
