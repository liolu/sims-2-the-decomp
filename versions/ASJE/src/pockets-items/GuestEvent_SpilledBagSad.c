#include "m2c.h"

M2C_UNK GuestEvent_StartSpilledBag();

/* Call from a sad guest (text 0x883): scatters objects around the hotel; only calls GuestEvent_StartSpilledBag. */
void GuestEvent_SpilledBagSad(void) {
    GuestEvent_StartSpilledBag();
}
