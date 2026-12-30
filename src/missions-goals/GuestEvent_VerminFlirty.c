#include "m2c.h"

M2C_UNK GuestEvent_StartVermin();

/* Call from a flirty guest (text 0x8E9): fills the hotel with vermin; only calls GuestEvent_StartVermin. */
void GuestEvent_VerminFlirty(void) {
    GuestEvent_StartVermin();
}
