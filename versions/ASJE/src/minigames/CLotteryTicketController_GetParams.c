#include "m2c.h"

/* Returns the address of the scratch ticket controller parameters, stored at +0x18. */
s32 CLotteryTicketController_GetParams(s32 controller) {
    return controller + 0x18;
}
