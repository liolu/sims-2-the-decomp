/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CInteractableMoneyMachine_vtable;
extern M2C_UNK data_02134420;

/* Full destructor of the money machine interaction (CInteractableMoneyMachine): detaches the actor and notifies
 * the GPMenu, without freeing the memory. */
void *CInteractableMoneyMachine_Dtor(CInteractableMoneyMachine *self) {
    self->vtable           = &CInteractableMoneyMachine_vtable;
    self->pocketableVtable = &data_02134420;
    self->pocketableVtable = &IPocketable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
