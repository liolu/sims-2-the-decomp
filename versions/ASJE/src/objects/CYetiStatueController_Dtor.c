/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CYetiStatueController_vtable;
M2C_UNK ControllerParams_Dtor();
M2C_UNK CController_BaseDtor();

/* Full destructor of the yeti statue controller: destroys its parameters (+0x18) and the CController base without
 * freeing memory. */
M2C_UNK **CYetiStatueController_Dtor(M2C_UNK **self) {
    *self = &CYetiStatueController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
