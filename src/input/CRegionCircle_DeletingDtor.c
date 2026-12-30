/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CRegionCircle_vtable;
extern M2C_UNK IActorStylusRegion_vtable;

/* Destructor of the circular touch area CRegionCircle, also freeing its memory. */
M2C_UNK **CRegionCircle_DeletingDtor(M2C_UNK **self) {
    *self = &CRegionCircle_vtable;
    *self = &IActorStylusRegion_vtable;
    Mem_Delete(self);
    return self;
}
