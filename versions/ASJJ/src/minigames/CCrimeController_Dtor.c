/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CCrimeController_vtable;
M2C_UNK ControllerParams_Dtor();
M2C_UNK CController_BaseDtor();

/* Complete destructor of the anti-goon minigame controller: destroys its parameters (+0x18) and the CController
 * base without freeing the memory. */
M2C_UNK **CCrimeController_Dtor(M2C_UNK **self) {
    *self = &CCrimeController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
