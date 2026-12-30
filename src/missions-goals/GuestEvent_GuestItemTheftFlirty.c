#include "m2c.h"

M2C_UNK GuestEvent_StartGuestItemTheft();

/* Call from a flirty guest (text 0x8ED): starts the search for the item stolen from the guest; only calls
 * GuestEvent_StartGuestItemTheft. */
void GuestEvent_GuestItemTheftFlirty(void) {
    GuestEvent_StartGuestItemTheft();
}
