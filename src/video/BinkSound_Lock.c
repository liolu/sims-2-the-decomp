/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Bink sound buffer lock callback, empty on DS because the alarm copies the data itself; always returns 0. */
s32 BinkSound_Lock(void) {
    return 0;
}
