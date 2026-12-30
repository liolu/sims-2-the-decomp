#include "m2c.h"

M2C_UNK GuestEvent_StartSpilledBag();

/* Call from an angry guest (text 0x8A1): scatters objects around the hotel; only calls GuestEvent_StartSpilledBag. */
void GuestEvent_SpilledBagAngry(void) {
    GuestEvent_StartSpilledBag();
}
