/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IInteractable_BaseDtor();
extern M2C_UNK CInteractableTakeable_vtable;

/* Deleting destructor of CInteractableTakeable: frees the interaction memory. */
M2C_UNK **CInteractableTakeable_DeletingDtor(M2C_UNK **self) {
    *self = &CInteractableTakeable_vtable;
    IInteractable_BaseDtor();
    Mem_Delete(self);
    return self;
}
