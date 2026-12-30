#include "m2c.h"

M2C_UNK GuestEvent_StartStackedDeck();

/* Call from a sad guest (text 0x889): starts the rigged casino cards; only calls GuestEvent_StartStackedDeck. */
void GuestEvent_StackedDeckSad(void) {
    GuestEvent_StartStackedDeck();
}
