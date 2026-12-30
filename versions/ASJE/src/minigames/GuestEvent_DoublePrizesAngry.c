#include "m2c.h"

M2C_UNK GuestEvent_StartDoublePrizes();

/* Call from an angry guest (text 0x8A3): doubles the casino winnings; only calls GuestEvent_StartDoublePrizes. */
void GuestEvent_DoublePrizesAngry(void) {
    GuestEvent_StartDoublePrizes();
}
