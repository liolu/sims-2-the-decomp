/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableTreadmill_vtable;
extern M2C_UNK data_02134b68;

/* Destructor of the treadmill interaction (CInteractableTreadmill): detaches the actor and notifies the GPMenu,
 * then frees the memory. */
void *CInteractableTreadmill_DeletingDtor(CInteractableTreadmill *self) {
    self->vtable           = &CInteractableTreadmill_vtable;
    self->pocketableVtable = &data_02134b68;
    self->pocketableVtable = &IPocketable_vtable;
    self->vtable           = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
