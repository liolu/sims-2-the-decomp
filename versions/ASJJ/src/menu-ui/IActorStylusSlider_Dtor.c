/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK IActorStylusSlider_vtable;

/* Complete destructor of the IActorStylusSlider slider, without freeing its memory. */
M2C_UNK **IActorStylusSlider_Dtor(M2C_UNK **self) {
    *self = &IActorStylusSlider_vtable;
    IActorStylus_BaseDtor();
    return self;
}
