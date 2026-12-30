/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CRegionCircle_vtable;
extern M2C_UNK IActorStylusRegion_vtable;

/* Complete destructor of the circular touch area CRegionCircle. */
void CRegionCircle_Dtor(M2C_UNK **self) {
    *self = &CRegionCircle_vtable;
    *self = &IActorStylusRegion_vtable;
}
