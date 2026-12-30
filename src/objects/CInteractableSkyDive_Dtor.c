/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IInteractableMonthly_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableSkyDive_vtable;
extern M2C_UNK data_02134920;

/* Full destructor of the sky diving machine interaction (CInteractableSkyDive): detaches the actor and notifies
 * the GPMenu, without freeing the memory. */
void *CInteractableSkyDive_Dtor(CInteractableSkyDive *self) {
    self->vtable           = &CInteractableSkyDive_vtable;
    self->pocketableVtable = &data_02134920;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractableMonthly_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
