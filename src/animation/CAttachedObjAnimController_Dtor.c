/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CAttachedObjAnimController_vtable;
M2C_UNK ControllerParams_Dtor();
M2C_UNK CController_BaseDtor();

/* Destructor of the held-object animation controller (type 0x23): destroys its parameters (+0x18), then the base
 * part. */
M2C_UNK **CAttachedObjAnimController_Dtor(M2C_UNK **self) {
    *self = &CAttachedObjAnimController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
