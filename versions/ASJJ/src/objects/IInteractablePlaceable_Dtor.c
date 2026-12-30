/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK IInteractablePlaceable_vtable;

/* Full destructor of the placeable furniture interaction (IInteractablePlaceable): detaches the actor and warns
 * the GPMenu without freeing memory. */
M2C_UNK **IInteractablePlaceable_Dtor(M2C_UNK **self) {
    *self = &IInteractablePlaceable_vtable;
    IInteractable_BaseDtor();
    return self;
}
