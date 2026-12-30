#include "m2c.h"

M2C_UNK GuestEvent_StartStackedDeck();

/* Call from a flirty guest (text 0x8E7): starts the rigged casino cards; only calls GuestEvent_StartStackedDeck. */
void GuestEvent_StackedDeckFlirty(void) {
    GuestEvent_StartStackedDeck();
}
