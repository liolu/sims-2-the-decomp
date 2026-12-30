#include "m2c.h"

M2C_UNK GuestEvent_StartGhost();

/* Call from a flirty guest (text 0x8E0): makes the guest's room haunted; only calls GuestEvent_StartGhost. */
void GuestEvent_GhostFlirty(void) {
    GuestEvent_StartGhost();
}
