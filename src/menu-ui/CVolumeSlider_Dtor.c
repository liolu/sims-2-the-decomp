/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IActorStylusSlider_BaseDtor();
extern M2C_UNK CVolumeSlider_vtable;

/* Destructor of the volume slider: tears down the base stylus actor without freeing the object. */
M2C_UNK **CVolumeSlider_Dtor(M2C_UNK **self) {
    *self = &CVolumeSlider_vtable;
    IActorStylusSlider_BaseDtor();
    return self;
}
