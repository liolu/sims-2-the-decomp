#include "engine.h"
#include "m2c.h"

/* Returns the controller flags (+0x12); bit 0 means to be killed. */
s32 CController_GetFlags(s32 arg0) {
    return (s32) M2C_FIELD(arg0, u8 *, 0x12);
}
