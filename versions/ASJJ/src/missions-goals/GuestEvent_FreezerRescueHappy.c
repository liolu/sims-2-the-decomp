#include "m2c.h"

M2C_UNK GuestEvent_StartFreezerRescue();

/* Call from a happy guest (text 0x868): locks them in the freezer (room 10); only calls
 * GuestEvent_StartFreezerRescue. */
void GuestEvent_FreezerRescueHappy(void) {
    GuestEvent_StartFreezerRescue();
}
