#include "m2c.h"

M2C_UNK GuestEvent_StartFreezerRescue();

/* Call from a loopy guest (text 0x8C3): locks them in the freezer (room 10); only calls
 * GuestEvent_StartFreezerRescue. */
void GuestEvent_FreezerRescueLoopy(void) {
    GuestEvent_StartFreezerRescue();
}
