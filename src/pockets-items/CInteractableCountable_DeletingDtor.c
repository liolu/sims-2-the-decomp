/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableTakeable_vtable;
extern M2C_UNK CInteractableCountable_vtable;

/* Destroys the interaction of a counted object (CInteractableCountable): detaches the actor, warns the GPMenu,
 * then frees the memory. */
M2C_UNK **CInteractableCountable_DeletingDtor(M2C_UNK **self) {
    *self = &CInteractableCountable_vtable;
    *self = &CInteractableTakeable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
