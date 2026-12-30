/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableBunyip_vtable;
extern M2C_UNK data_02133a7c;

/* Full destructor of the pet Bunyip interaction (CInteractableBunyip): detaches the actor and notifies the GPMenu,
 * without freeing the memory. */
void *CInteractableBunyip_Dtor(CInteractableBunyip *self) {
    self->vtable           = &CInteractableBunyip_vtable;
    self->pocketableVtable = &data_02133a7c;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
