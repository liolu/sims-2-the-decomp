/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CNotGoonCommanderController_vtable;
M2C_UNK ControllerParams_Dtor();
M2C_UNK CController_BaseDtor();

/* Destructor of the allied Xizzle controller (type 0x4B): destroys its parameters (+0x18), then the base part. */
M2C_UNK **CNotGoonCommanderController_Dtor(M2C_UNK **self) {
    *self = &CNotGoonCommanderController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
