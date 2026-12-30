#include "m2c.h"

M2C_UNK GuestEvent_StartDanceParty();

/* Call from an angry guest (text 0x8A2): starts the Sax Lounge party; only calls GuestEvent_StartDanceParty. */
void GuestEvent_DancePartyAngry(void) {
    GuestEvent_StartDanceParty();
}
