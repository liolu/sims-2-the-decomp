#include "m2c.h"

M2C_UNK GuestEvent_StartTumbleweeds();

/* Call from a flirty guest (text 0x8E6): brings the tumbleweeds; only calls GuestEvent_StartTumbleweeds. */
void GuestEvent_TumbleweedsFlirty(void) {
    GuestEvent_StartTumbleweeds();
}
