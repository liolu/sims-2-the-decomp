#include "m2c.h"

M2C_UNK GuestEvent_StartSpilledBag();

/* Call from a flirty guest (text 0x8E1): scatters objects around the hotel; only calls GuestEvent_StartSpilledBag. */
void GuestEvent_SpilledBagFlirty(void) {
    GuestEvent_StartSpilledBag();
}
