#include "m2c.h"

M2C_UNK GuestEvent_StartAlienInvasion();

/* Call from a sad guest (text 0x881): starts the alien invasion in town; only calls GuestEvent_StartAlienInvasion. */
void GuestEvent_AlienInvasionSad(void) {
    GuestEvent_StartAlienInvasion();
}
