/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableGoon_vtable;

/* Complete destructor of a goon interaction (CInteractableGoon): detaches the actor and notifies the GPMenu
 * without freeing memory. */
M2C_UNK **CInteractableGoon_Dtor(M2C_UNK **self) {
    *self = &CInteractableGoon_vtable;
    IInteractable_BaseDtor();
    return self;
}
