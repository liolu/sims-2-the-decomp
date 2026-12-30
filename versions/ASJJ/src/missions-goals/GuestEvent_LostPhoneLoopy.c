#include "m2c.h"

M2C_UNK GuestEvent_StartLostPhone();

/* Call from a loopy guest (text 0x8C2): starts the search for their lost phone; only calls
 * GuestEvent_StartLostPhone. */
void GuestEvent_LostPhoneLoopy(void) {
    GuestEvent_StartLostPhone();
}
