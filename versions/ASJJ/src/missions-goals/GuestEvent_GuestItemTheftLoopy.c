#include "m2c.h"

M2C_UNK GuestEvent_StartGuestItemTheft();

/* Call from a loopy guest (text 0x8CB): starts the search for the item stolen from the guest; only calls
 * GuestEvent_StartGuestItemTheft. */
void GuestEvent_GuestItemTheftLoopy(void) {
    GuestEvent_StartGuestItemTheft();
}
