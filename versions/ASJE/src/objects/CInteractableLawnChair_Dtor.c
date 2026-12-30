/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableLawnChair_vtable;

/* Full destructor of the lawn chair interaction (CInteractableLawnChair): detaches the actor and notifies the
 * GPMenu, without freeing the memory. */
M2C_UNK **CInteractableLawnChair_Dtor(M2C_UNK **self) {
    *self = &CInteractableLawnChair_vtable;
    IInteractable_BaseDtor();
    return self;
}
