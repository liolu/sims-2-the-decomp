#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the message controller (type 0x21). */
s32 CMessageController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
