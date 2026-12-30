/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IActorStylusSlider_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CVolumeSlider_vtable;

/* Deleting destructor of the volume slider: tears down the base stylus actor, then frees the object. */
M2C_UNK **CVolumeSlider_DeletingDtor(M2C_UNK **self) {
    *self = &CVolumeSlider_vtable;
    IActorStylusSlider_BaseDtor();
    Mem_Delete(self);
    return self;
}
