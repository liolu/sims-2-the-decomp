#include "m2c.h"

M2C_UNK GuestEvent_StartDanceParty();

/* Call from a flirty guest (text 0x8E2): starts the Sax Lounge party; only calls GuestEvent_StartDanceParty. */
void GuestEvent_DancePartyFlirty(void) {
    GuestEvent_StartDanceParty();
}
