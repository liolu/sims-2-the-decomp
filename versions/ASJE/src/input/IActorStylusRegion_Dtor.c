#include "m2c.h"

extern M2C_UNK IActorStylusRegion_vtable;

/* Complete destructor of the base touch area IActorStylusRegion. */
void IActorStylusRegion_Dtor(M2C_UNK **self) {
    *self = &IActorStylusRegion_vtable;
}
