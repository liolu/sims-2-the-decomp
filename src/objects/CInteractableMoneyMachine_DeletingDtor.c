/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Delete(void *);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableMoneyMachine_vtable;
extern M2C_UNK data_02134420;

/* Destructor of the money machine interaction (CInteractableMoneyMachine): detaches the actor and notifies the
 * GPMenu, then frees the memory. */
void *CInteractableMoneyMachine_DeletingDtor(CInteractableMoneyMachine *self) {
    self->vtable           = &CInteractableMoneyMachine_vtable;
    self->pocketableVtable = &data_02134420;
    self->pocketableVtable = &IPocketable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
