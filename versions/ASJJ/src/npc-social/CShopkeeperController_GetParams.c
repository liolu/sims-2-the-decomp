#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the shopkeeper controller (type 0x1D). */
s32 CShopkeeperController_GetParams(s32 controller) {
    return controller + 0x18;
}
