#include "m2c.h"

M2C_UNK GuestEvent_StartDanceParty();

/* Call from a loopy guest (text 0x8C0): starts the Sax Lounge party; only calls GuestEvent_StartDanceParty. */
void GuestEvent_DancePartyLoopy(void) {
    GuestEvent_StartDanceParty();
}
