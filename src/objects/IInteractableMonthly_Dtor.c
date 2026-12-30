/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IInteractableMonthly_vtable;

/* Full destructor of the purchasable furniture interaction (IInteractableMonthly): detaches the actor and warns
 * the GPMenu without freeing memory. */
M2C_UNK **IInteractableMonthly_Dtor(M2C_UNK **self) {
    *self = &IInteractableMonthly_vtable;
    *self = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    return self;
}
