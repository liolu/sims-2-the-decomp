/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CLookAtController_vtable;
M2C_UNK ControllerParams_Dtor();
M2C_UNK CController_BaseDtor();

/* Destructor of the look-at controller (type 4): destroys its parameters (+0x18) then the base part. */
M2C_UNK **CLookAtController_Dtor(M2C_UNK **self) {
    *self = &CLookAtController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
