#include "m2c.h"

M2C_UNK GuestEvent_StartFreezerRescue();

/* Call from an angry guest (text 0x8A5): locks them in the freezer (room 10); only calls
 * GuestEvent_StartFreezerRescue. */
void GuestEvent_FreezerRescueAngry(void) {
    GuestEvent_StartFreezerRescue();
}
