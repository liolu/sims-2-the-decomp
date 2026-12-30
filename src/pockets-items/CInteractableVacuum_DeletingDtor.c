/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableVacuum_vtable;

/* Destroys the vacuum interaction (CInteractableVacuum): detaches the actor, warns the GPMenu, then frees the
 * memory. */
M2C_UNK **CInteractableVacuum_DeletingDtor(M2C_UNK **self) {
    *self = &CInteractableVacuum_vtable;
    IInteractable_BaseDtor();
    Mem_Delete(self);
    return self;
}
