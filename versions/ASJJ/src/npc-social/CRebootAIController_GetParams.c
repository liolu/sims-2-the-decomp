#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the behaviour restart controller (type 0x49). */
s32 CRebootAIController_GetParams(s32 controller) {
    return controller + 0x18;
}
