#include "m2c.h"

M2C_UNK GuestEvent_StartFreezerRescue();

/* Call from a flirty guest (text 0x8E5): locks them in the freezer (room 10); only calls
 * GuestEvent_StartFreezerRescue. */
void GuestEvent_FreezerRescueFlirty(void) {
    GuestEvent_StartFreezerRescue();
}
