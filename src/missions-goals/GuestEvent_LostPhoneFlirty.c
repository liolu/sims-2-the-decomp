#include "m2c.h"

M2C_UNK GuestEvent_StartLostPhone();

/* Call from a flirty guest (text 0x8E4): starts the search for their lost phone; only calls
 * GuestEvent_StartLostPhone. */
void GuestEvent_LostPhoneFlirty(void) {
    GuestEvent_StartLostPhone();
}
