#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the scale controller (type 0x47). */
s32 CScaleController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
