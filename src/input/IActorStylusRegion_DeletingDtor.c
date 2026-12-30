/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK IActorStylusRegion_vtable;

/* Destructor of the base touch area IActorStylusRegion, also freeing its memory. */
M2C_UNK **IActorStylusRegion_DeletingDtor(M2C_UNK **self) {
    *self = &IActorStylusRegion_vtable;
    Mem_Delete();
    return self;
}
