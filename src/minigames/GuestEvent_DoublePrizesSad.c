#include "m2c.h"

M2C_UNK GuestEvent_StartDoublePrizes();

/* Call from a sad guest (text 0x885): doubles the casino winnings; only calls GuestEvent_StartDoublePrizes. */
void GuestEvent_DoublePrizesSad(void) {
    GuestEvent_StartDoublePrizes();
}
