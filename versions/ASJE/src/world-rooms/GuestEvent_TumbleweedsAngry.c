#include "m2c.h"

M2C_UNK GuestEvent_StartTumbleweeds();

/* Call from a angry guest (text 0x8A6): brings the tumbleweeds; only calls GuestEvent_StartTumbleweeds. */
void GuestEvent_TumbleweedsAngry(void) {
    GuestEvent_StartTumbleweeds();
}
