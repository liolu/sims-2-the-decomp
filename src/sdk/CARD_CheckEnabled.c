/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_Terminate();
s32 CARD_IsEnabled();

/* Library function: stops the program if game card access has not been enabled. */
void CARD_CheckEnabled(void) {
    if (CARD_IsEnabled() != 0) {
        return;
    }
    OS_Terminate();
}
