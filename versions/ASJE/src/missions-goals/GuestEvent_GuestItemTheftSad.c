#include "m2c.h"

M2C_UNK GuestEvent_StartGuestItemTheft();

/* Call from a sad guest (text 0x88F): starts the search for the item stolen from the guest; only calls
 * GuestEvent_StartGuestItemTheft. */
void GuestEvent_GuestItemTheftSad(void) {
    GuestEvent_StartGuestItemTheft();
}
