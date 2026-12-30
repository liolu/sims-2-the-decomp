#include "m2c.h"

M2C_UNK GuestEvent_StartStackedDeck();

/* Call from an angry guest (text 0x8A7): starts the rigged casino cards; only calls GuestEvent_StartStackedDeck. */
void GuestEvent_StackedDeckAngry(void) {
    GuestEvent_StartStackedDeck();
}
