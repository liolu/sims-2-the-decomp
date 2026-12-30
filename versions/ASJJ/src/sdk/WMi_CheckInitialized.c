#include "m2c.h"

extern u16 data_021485a8;

/* Library function: checks that the wireless library is initialized. */
s32 WMi_CheckInitialized(void) {
    if (data_021485a8 != 0) {
        return 0;
    }
    return 3;
}
