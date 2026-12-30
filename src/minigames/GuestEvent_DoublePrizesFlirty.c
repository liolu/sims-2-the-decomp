#include "m2c.h"

M2C_UNK GuestEvent_StartDoublePrizes();

/* Call from a flirty guest (text 0x8E3): doubles the casino winnings; only calls GuestEvent_StartDoublePrizes. */
void GuestEvent_DoublePrizesFlirty(void) {
    GuestEvent_StartDoublePrizes();
}
