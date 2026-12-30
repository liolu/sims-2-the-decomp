/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableEgyptStatue_vtable;

/* Full destructor of the Egyptian statue interaction (CInteractableEgyptStatue): detaches the actor and notifies
 * the GPMenu, without freeing the memory. */
M2C_UNK **CInteractableEgyptStatue_Dtor(M2C_UNK **self) {
    *self = &CInteractableEgyptStatue_vtable;
    IInteractable_BaseDtor();
    return self;
}
