#include "m2c.h"

M2C_UNK GuestEvent_StartGhost();

/* Call from an angry guest (text 0x8A0): makes the guest's room haunted; only calls GuestEvent_StartGhost. */
void GuestEvent_GhostAngry(void) {
    GuestEvent_StartGhost();
}
