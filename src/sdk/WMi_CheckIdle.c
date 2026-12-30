/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK DC_InvalidateRange(u16 *, M2C_UNK);
s32 WMi_CheckInitialized();
extern void *gWmArm9Buf;

/* Library function: checks that the wireless is initialized and idle. */
s32 WMi_CheckIdle(void) {
    s32 temp_r0;

    temp_r0 = WMi_CheckInitialized();
    if (temp_r0 != 0) {
        return temp_r0;
    }
    DC_InvalidateRange(M2C_FIELD(gWmArm9Buf, u16 **, 4), 2);
    if ((u32) *M2C_FIELD(gWmArm9Buf, u16 **, 4) <= 1U) {
        return 3;
    }
    return 0;
}
