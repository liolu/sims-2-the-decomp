/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableVacuum_vtable;

/* Full destructor of the vacuum interaction (CInteractableVacuum): detaches the actor and warns the GPMenu without
 * freeing memory. */
M2C_UNK **CInteractableVacuum_Dtor(M2C_UNK **self) {
    *self = &CInteractableVacuum_vtable;
    IInteractable_BaseDtor();
    return self;
}
