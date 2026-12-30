#include "m2c.h"

M2C_UNK GuestEvent_StartGhost();

/* Call from a sad guest (text 0x882): makes the guest's room haunted; only calls GuestEvent_StartGhost. */
void GuestEvent_GhostSad(void) {
    GuestEvent_StartGhost();
}
