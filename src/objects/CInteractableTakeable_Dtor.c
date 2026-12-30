/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableTakeable_vtable;

/* Full destructor of CInteractableTakeable, the interaction of objects that can be picked up. */
M2C_UNK **CInteractableTakeable_Dtor(M2C_UNK **self) {
    *self = &CInteractableTakeable_vtable;
    IInteractable_BaseDtor();
    return self;
}
