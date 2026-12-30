/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableCommanderNotGoon_vtable;

/* Complete destructor of the interaction for an NPC with a conversation: detaches the actor and notifies the
 * GPMenu, without freeing the memory. */
M2C_UNK **CInteractableCommanderNotGoon_Dtor(M2C_UNK **self) {
    *self = &CInteractableCommanderNotGoon_vtable;
    IInteractable_BaseDtor();
    return self;
}
