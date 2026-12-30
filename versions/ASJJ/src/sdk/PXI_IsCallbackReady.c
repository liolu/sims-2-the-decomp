/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Library function: tells whether the other processor has a callback ready for a FIFO tag. */
s32 PXI_IsCallbackReady(s32 tag, s32 processor) {
    s32 var_r3;

    var_r3 = 1;
    if (!(M2C_FIELD(((processor * 4) + 0x027FFC00), s32 *, 0x388) & (1 << tag))) {
        var_r3 = 0;
    }
    return var_r3;
}
