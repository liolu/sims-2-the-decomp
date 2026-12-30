/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;
extern M2C_UNK IInteractableMonthly_vtable;

/* Destroys the interaction of purchasable furniture (IInteractableMonthly): detaches the actor, warns the GPMenu,
 * then frees the memory. */
M2C_UNK **IInteractableMonthly_DeletingDtor(M2C_UNK **self) {
    *self = &IInteractableMonthly_vtable;
    *self = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
