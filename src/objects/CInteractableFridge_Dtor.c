/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableFridge_vtable;
extern M2C_UNK data_02133ff8;

/* Full destructor of the fridge interaction (CInteractableFridge): detaches the actor and notifies the GPMenu,
 * without freeing the memory. */
void *CInteractableFridge_Dtor(CInteractableFridge *self) {
    self->vtable           = &CInteractableFridge_vtable;
    self->pocketableVtable = &data_02133ff8;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
