/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Complete destructor of the IActorStylusSlider slider, without freeing its memory. */
M2C_UNK **IActorStylusSlider_Dtor(M2C_UNK **self) {
    *self = &IActorStylusSlider_vtable;
    IActorStylus_BaseDtor();
    return self;
}
