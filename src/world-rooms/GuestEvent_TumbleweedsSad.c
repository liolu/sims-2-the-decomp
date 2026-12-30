#include "m2c.h"

M2C_UNK GuestEvent_StartTumbleweeds();

/* Call from a sad guest (text 0x888): brings the tumbleweeds; only calls GuestEvent_StartTumbleweeds. */
void GuestEvent_TumbleweedsSad(void) {
    GuestEvent_StartTumbleweeds();
}
