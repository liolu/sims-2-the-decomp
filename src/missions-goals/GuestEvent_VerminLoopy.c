#include "m2c.h"

M2C_UNK GuestEvent_StartVermin();

/* Call from a loopy guest (text 0x8C7): fills the hotel with vermin; only calls GuestEvent_StartVermin. */
void GuestEvent_VerminLoopy(void) {
    GuestEvent_StartVermin();
}
