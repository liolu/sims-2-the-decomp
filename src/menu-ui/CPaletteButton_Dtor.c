/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Destructor of a color button of the painting screen; calls the IActorStylus base destructor. */
M2C_UNK **CPaletteButton_Dtor(M2C_UNK **self) {
    *self = &CPaletteButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
