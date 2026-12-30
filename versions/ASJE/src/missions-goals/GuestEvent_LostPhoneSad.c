#include "m2c.h"

M2C_UNK GuestEvent_StartLostPhone();

/* Call from a sad guest (text 0x886): starts the search for their lost phone; only calls
 * GuestEvent_StartLostPhone. */
void GuestEvent_LostPhoneSad(void) {
    GuestEvent_StartLostPhone();
}
