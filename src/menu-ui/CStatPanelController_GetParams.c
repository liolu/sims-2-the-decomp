#include "m2c.h"

/* Returns the address of the wall panel controller parameters, stored at +0x18. */
s32 CStatPanelController_GetParams(s32 controller) {
    return controller + 0x18;
}
