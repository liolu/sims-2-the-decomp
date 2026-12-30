/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableSlotMachine_vtable;
extern M2C_UNK data_021349a0;

/* Complete destructor of the slot machine interaction: detaches the actor and notifies the GPMenu without freeing
 * the memory. */
void *CInteractableSlotMachine_Dtor(CInteractableSlotMachine *self) {
    self->vtable = &CInteractableSlotMachine_vtable;
    self->unk_4C = &data_021349a0;
    self->unk_4C = &IPocketable_vtable;
    self->vtable = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
