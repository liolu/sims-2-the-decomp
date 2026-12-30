/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableSarco_vtable;
extern M2C_UNK data_02134584;

/* Destructor of the sarcophagus interaction (CInteractableSarco): detaches the actor and notifies the GPMenu, then
 * frees the memory. */
void *CInteractableSarco_DeletingDtor(CInteractableSarco *self) {
    self->vtable           = &CInteractableSarco_vtable;
    self->pocketableVtable = &data_02134584;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
