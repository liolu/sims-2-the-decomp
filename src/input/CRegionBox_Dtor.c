/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CRegionBox_vtable;
extern M2C_UNK IActorStylusRegion_vtable;

/* Complete destructor of the rectangular touch area CRegionBox. */
void CRegionBox_Dtor(M2C_UNK **self) {
    *self = &CRegionBox_vtable;
    *self = &IActorStylusRegion_vtable;
}
