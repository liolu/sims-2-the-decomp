/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableGhost_vtable;

/* Destructor of the ghost interaction: detaches the actor, notifies the GPMenu, then frees the memory. */
M2C_UNK **CInteractableGhost_DeletingDtor(M2C_UNK **self) {
    *self = &CInteractableGhost_vtable;
    IInteractable_BaseDtor();
    Mem_Delete(self);
    return self;
}
