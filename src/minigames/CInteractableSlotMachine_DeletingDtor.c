/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableSlotMachine_vtable;
extern M2C_UNK data_021349a0;

/* Deleting destructor of the slot machine interaction: detaches the actor, notifies the GPMenu, then frees the
 * memory. */
void *CInteractableSlotMachine_DeletingDtor(CInteractableSlotMachine *self) {
    self->vtable = &CInteractableSlotMachine_vtable;
    self->unk_4C = &data_021349a0;
    self->unk_4C = &IPocketable_vtable;
    self->vtable = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
