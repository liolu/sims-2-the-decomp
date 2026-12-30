#include "m2c.h"

M2C_UNK GuestEvent_StartDanceParty();

/* Call from a sad guest (text 0x884): starts the Sax Lounge party; only calls GuestEvent_StartDanceParty. */
void GuestEvent_DancePartySad(void) {
    GuestEvent_StartDanceParty();
}
