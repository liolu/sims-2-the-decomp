#include "m2c.h"

M2C_UNK GuestEvent_StartTumbleweeds();

/* Call from a loopy guest (text 0x8C4): brings the tumbleweeds; only calls GuestEvent_StartTumbleweeds. */
void GuestEvent_TumbleweedsLoopy(void) {
    GuestEvent_StartTumbleweeds();
}
