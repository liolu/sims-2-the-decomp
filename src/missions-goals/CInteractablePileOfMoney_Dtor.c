/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractablePileOfMoney_vtable;

/* Complete destructor of the money pallet interaction (CInteractablePileOfMoney): detaches the actor and notifies
 * the GPMenu without freeing memory. */
M2C_UNK **CInteractablePileOfMoney_Dtor(M2C_UNK **self) {
    *self = &CInteractablePileOfMoney_vtable;
    IInteractable_BaseDtor();
    return self;
}
