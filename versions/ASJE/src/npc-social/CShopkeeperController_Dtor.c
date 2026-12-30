/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CShopkeeperController_vtable;
M2C_UNK ControllerParams_Dtor();
M2C_UNK CController_BaseDtor();

/* Destructor of the shopkeeper controller (type 0x1D): destroys its parameters (+0x18), then the base part. */
M2C_UNK **CShopkeeperController_Dtor(M2C_UNK **self) {
    *self = &CShopkeeperController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
