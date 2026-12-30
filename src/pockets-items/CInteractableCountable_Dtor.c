/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableTakeable_vtable;
extern M2C_UNK CInteractableCountable_vtable;

/* Full destructor of the counted object interaction (CInteractableCountable): detaches the actor and warns the
 * GPMenu without freeing memory. */
M2C_UNK **CInteractableCountable_Dtor(M2C_UNK **self) {
    *self = &CInteractableCountable_vtable;
    *self = &CInteractableTakeable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
