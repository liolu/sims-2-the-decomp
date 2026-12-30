/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableBrochureRack_vtable;

/* Full destructor of the brochure rack interaction (CInteractableBrochureRack): detaches the actor and notifies
 * the GPMenu, without freeing the memory. */
M2C_UNK **CInteractableBrochureRack_Dtor(M2C_UNK **self) {
    *self = &CInteractableBrochureRack_vtable;
    IInteractable_BaseDtor();
    return self;
}
