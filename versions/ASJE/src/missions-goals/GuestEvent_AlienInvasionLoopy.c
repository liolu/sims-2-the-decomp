#include "m2c.h"

M2C_UNK GuestEvent_StartAlienInvasion();

/* Call from a loopy guest (text 0x8BD): starts the alien invasion in town; only calls
 * GuestEvent_StartAlienInvasion. */
void GuestEvent_AlienInvasionLoopy(void) {
    GuestEvent_StartAlienInvasion();
}
