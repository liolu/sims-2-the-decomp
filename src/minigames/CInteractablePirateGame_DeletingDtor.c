/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractablePirateGame_vtable;

/* Deleting destructor of the Keelhaulin' cards interaction: detaches the actor, notifies the GPMenu, then frees
 * the memory. */
M2C_UNK **CInteractablePirateGame_DeletingDtor(M2C_UNK **self) {
    *self = &CInteractablePirateGame_vtable;
    IInteractable_BaseDtor();
    Mem_Delete(self);
    return self;
}
