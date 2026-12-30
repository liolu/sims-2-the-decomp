/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK IActorStylusSlider_vtable;

/* Base destructor of IActorStylusSlider: restores the vtable and calls the one of IActorStylus. */
M2C_UNK **IActorStylusSlider_BaseDtor(M2C_UNK **self) {
    *self = &IActorStylusSlider_vtable;
    IActorStylus_BaseDtor();
    return self;
}
