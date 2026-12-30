#include "m2c.h"

M2C_UNK GuestEvent_StartAlienInvasion();

/* Call from an angry guest (text 0x89F): starts the alien invasion in town; only calls
 * GuestEvent_StartAlienInvasion. */
void GuestEvent_AlienInvasionAngry(void) {
    GuestEvent_StartAlienInvasion();
}
