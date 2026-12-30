/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;

/* Destroys the interaction of placeable furniture (IInteractablePlaceable): detaches the actor, warns the GPMenu,
 * then frees the memory. */
M2C_UNK **IInteractablePlaceable_DeletingDtor(M2C_UNK **self) {
    *self = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor();
    Mem_Delete(self);
    return self;
}
