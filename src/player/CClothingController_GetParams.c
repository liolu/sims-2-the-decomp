#include "m2c.h"

/* Returns the address of the outfit change controller parameters, stored at +0x18. */
s32 CClothingController_GetParams(s32 self) {
    return self + 0x18;
}
