/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableStatPanel_vtable;

/* Destructor of the wall panel interaction (CInteractableStatPanel): detaches the actor and notifies the GPMenu,
 * then frees the memory. */
M2C_UNK **CInteractableStatPanel_DeletingDtor(M2C_UNK **self) {
    *self = &CInteractableStatPanel_vtable;
    IInteractable_BaseDtor();
    Mem_Delete(self);
    return self;
}
