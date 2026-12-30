/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableBlueprints_vtable;

/* Destroys the blueprints interaction (CInteractableBlueprints): detaches the actor, warns the GPMenu, then frees
 * the memory. */
M2C_UNK **CInteractableBlueprints_DeletingDtor(M2C_UNK **self) {
    *self = &CInteractableBlueprints_vtable;
    IInteractable_BaseDtor();
    Mem_Delete(self);
    return self;
}
