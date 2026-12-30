#include "m2c.h"

M2C_UNK GuestEvent_StartDoublePrizes();

/* Call from a loopy guest (text 0x8C1): doubles the casino winnings; only calls GuestEvent_StartDoublePrizes. */
void GuestEvent_DoublePrizesLoopy(void) {
    GuestEvent_StartDoublePrizes();
}
