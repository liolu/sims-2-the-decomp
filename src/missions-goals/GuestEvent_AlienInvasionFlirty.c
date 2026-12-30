#include "m2c.h"

M2C_UNK GuestEvent_StartAlienInvasion();

/* Call from a flirty guest (text 0x8DF): starts the alien invasion in town; only calls
 * GuestEvent_StartAlienInvasion. */
void GuestEvent_AlienInvasionFlirty(void) {
    GuestEvent_StartAlienInvasion();
}
