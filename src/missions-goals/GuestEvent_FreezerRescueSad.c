#include "m2c.h"

M2C_UNK GuestEvent_StartFreezerRescue();

/* Call from a sad guest (text 0x887): locks them in the freezer (room 10); only calls
 * GuestEvent_StartFreezerRescue. */
void GuestEvent_FreezerRescueSad(void) {
    GuestEvent_StartFreezerRescue();
}
