#include "m2c.h"

M2C_UNK GuestEvent_StartLostPhone();

/* Call from an angry guest (text 0x8A4): starts the search for their lost phone; only calls
 * GuestEvent_StartLostPhone. */
void GuestEvent_LostPhoneAngry(void) {
    GuestEvent_StartLostPhone();
}
