#include "m2c.h"

M2C_UNK GuestEvent_StartVermin();

/* Call from an angry guest (text 0x8A9): fills the hotel with vermin; only calls GuestEvent_StartVermin. */
void GuestEvent_VerminAngry(void) {
    GuestEvent_StartVermin();
}
