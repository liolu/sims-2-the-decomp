/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CModelAnimActor_BaseDtor();
extern M2C_UNK CActorObject_vtable;

/* Full destructor of CActorObject: restores the vtable and cleans up the model without freeing the memory. */
M2C_UNK **CActorObject_Dtor(M2C_UNK **self) {
    *self = &CActorObject_vtable;
    CModelAnimActor_BaseDtor();
    return self;
}
