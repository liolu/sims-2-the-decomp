#include "m2c.h"

extern u16 data_02148948;

/* Library function: checks that the wireless library is initialized. */
s32 WMi_CheckInitialized(void) {
    if (data_02148948 != 0) {
        return 0;
    }
    return 3;
}
