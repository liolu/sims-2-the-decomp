/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK Card_ShowRemovedScreen();

/* Card removal callback: shows the error screen only once and returns 1. */
s32 Card_OnRemoved(void) {
    if (data_021397e8 == 0) {
        Card_ShowRemovedScreen();
    }
    return 1;
}
