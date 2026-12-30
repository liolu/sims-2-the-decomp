/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Bink sound buffer unlock callback, empty on DS because the alarm copies the data itself; always returns 0. */
s32 BinkSound_Unlock(void) {
    return 0;
}
