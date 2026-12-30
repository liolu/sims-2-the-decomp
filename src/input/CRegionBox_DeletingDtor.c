/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CRegionBox_vtable;
extern M2C_UNK IActorStylusRegion_vtable;

/* Destructor of the rectangular touch area CRegionBox, also freeing its memory. */
M2C_UNK **CRegionBox_DeletingDtor(M2C_UNK **self) {
    *self = &CRegionBox_vtable;
    *self = &IActorStylusRegion_vtable;
    Mem_Delete(self);
    return self;
}
