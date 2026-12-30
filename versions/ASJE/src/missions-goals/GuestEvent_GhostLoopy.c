#include "m2c.h"

M2C_UNK GuestEvent_StartGhost();

/* Call from a loopy guest (text 0x8BE): makes the guest's room haunted; only calls GuestEvent_StartGhost. */
void GuestEvent_GhostLoopy(void) {
    GuestEvent_StartGhost();
}
