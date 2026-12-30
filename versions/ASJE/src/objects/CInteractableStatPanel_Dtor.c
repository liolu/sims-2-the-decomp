/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableStatPanel_vtable;

/* Full destructor of the wall panel interaction (CInteractableStatPanel): detaches the actor and notifies the
 * GPMenu, without freeing the memory. */
M2C_UNK **CInteractableStatPanel_Dtor(M2C_UNK **self) {
    *self = &CInteractableStatPanel_vtable;
    IInteractable_BaseDtor();
    return self;
}
