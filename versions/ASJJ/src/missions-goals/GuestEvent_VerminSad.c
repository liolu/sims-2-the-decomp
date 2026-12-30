#include "m2c.h"

M2C_UNK GuestEvent_StartVermin();

/* Call from a sad guest (text 0x88B): fills the hotel with vermin; only calls GuestEvent_StartVermin. */
void GuestEvent_VerminSad(void) {
    GuestEvent_StartVermin();
}
