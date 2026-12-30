/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableDanishDresser_vtable;
extern M2C_UNK data_02133d98;

/* Full destructor of the dresser interaction (CInteractableDanishDresser): detaches the actor and notifies the
 * GPMenu, without freeing the memory. */
void *CInteractableDanishDresser_Dtor(CInteractableDanishDresser *self) {
    self->vtable           = &CInteractableDanishDresser_vtable;
    self->pocketableVtable = &data_02133d98;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
