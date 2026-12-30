/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 WH_GetCurrentAid();

/* Returns 1 if this console is the host of the wireless game (number 0), else 0. */
s32 WH_IsHost(void) {
    if (WH_GetCurrentAid() == 0) {
        return 1;
    }
    return 0;
}
