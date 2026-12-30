/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableBills_vtable;

/* Full destructor of the pile of bills interaction (CInteractableBills): detaches the actor and notifies the
 * GPMenu, without freeing the memory. */
M2C_UNK **CInteractableBills_Dtor(M2C_UNK **self) {
    *self = &CInteractableBills_vtable;
    IInteractable_BaseDtor();
    return self;
}
