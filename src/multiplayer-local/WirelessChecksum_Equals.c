#include "m2c.h"

/* Returns 1 if the two 16-bit check values are equal, else 0. */
s32 WirelessChecksum_Equals(u16 *arg0, u16 *arg1) {
    if (*arg1 == *arg0) {
        return 1;
    }
    return 0;
}
