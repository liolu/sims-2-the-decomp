#include "m2c.h"

M2C_UNK GuestEvent_StartSpilledBag();

/* Call from a loopy guest (text 0x8BF): scatters objects around the hotel; only calls GuestEvent_StartSpilledBag. */
void GuestEvent_SpilledBagLoopy(void) {
    GuestEvent_StartSpilledBag();
}
