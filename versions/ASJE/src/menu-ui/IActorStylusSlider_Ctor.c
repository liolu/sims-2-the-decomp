/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_Ctor();
extern M2C_UNK IActorStylusSlider_vtable;

/* Constructor of the stylus slider IActorStylusSlider: builds the IActorStylus base and installs the vtable. */
M2C_UNK **IActorStylusSlider_Ctor(M2C_UNK **self) {
    IActorStylus_Ctor();
    *self = &IActorStylusSlider_vtable;
    return self;
}
