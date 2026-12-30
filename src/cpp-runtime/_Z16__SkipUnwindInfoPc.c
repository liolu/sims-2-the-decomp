/* compiler: 1.2/sp2p3  */
#include "m2c.h"

void *_Z22__DecodeUnsignedNumberPcPm(void *, M2C_UNK *);

/* MSL C++ exception runtime: skips over an unwind information record. */
void _Z16__SkipUnwindInfoPc(u8 *arg0) {
    M2C_UNK sp0;
    u8 temp_r4;
    void *temp_r0;

    temp_r4 = *arg0;
    temp_r0 = _Z22__DecodeUnsignedNumberPcPm(arg0 + 2, &sp0);
    if (!(temp_r4 & 0x40)) {
        return;
    }
    _Z22__DecodeUnsignedNumberPcPm(temp_r0, &sp0);
}
