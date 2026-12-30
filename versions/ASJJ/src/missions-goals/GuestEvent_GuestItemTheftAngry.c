#include "m2c.h"

M2C_UNK GuestEvent_StartGuestItemTheft();

/* Call from an angry guest (text 0x8AD): starts the search for the item stolen from the guest; only calls
 * GuestEvent_StartGuestItemTheft. */
void GuestEvent_GuestItemTheftAngry(void) {
    GuestEvent_StartGuestItemTheft();
}
