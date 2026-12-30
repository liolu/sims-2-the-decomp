#include "m2c.h"

M2C_UNK GuestEvent_StartStackedDeck();

/* Call from a loopy guest (text 0x8C5): starts the rigged casino cards; only calls GuestEvent_StartStackedDeck. */
void GuestEvent_StackedDeckLoopy(void) {
    GuestEvent_StartStackedDeck();
}
