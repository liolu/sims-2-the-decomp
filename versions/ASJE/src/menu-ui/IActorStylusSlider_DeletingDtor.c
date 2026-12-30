/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK IActorStylusSlider_vtable;

/* Destructor of the IActorStylusSlider slider, freeing its memory. */
M2C_UNK **IActorStylusSlider_DeletingDtor(M2C_UNK **self) {
    *self = &IActorStylusSlider_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
