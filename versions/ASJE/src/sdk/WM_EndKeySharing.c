/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 WMi_CheckStateEx(M2C_UNK, M2C_UNK, M2C_UNK);
void *WMi_GetSystemWork();
s16 WM_EndDataSharing(void *);

/* Stops key sharing between wireless consoles, then calls arg0 with a message of type 0x16; returns 2 if accepted. */
s32 WM_EndKeySharing(M2C_UNK (*arg0)(s16 *)) {
    volatile s16 buf[3];
    u8 *systemWork;
    s32 temp_r0;
    s16 res;

    systemWork = (u8 *) WMi_GetSystemWork();
    temp_r0    = WMi_CheckStateEx(2, 9, 0xA);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (*(s32 *) (systemWork + 0x15C) == 0) {
        return 3;
    }
    res                           = WM_EndDataSharing(systemWork + 0x160);
    *(s32 *) (systemWork + 0x15C) = 0;
    buf[1]                        = res;
    buf[0]                        = 0x16;
    arg0((s16 *) buf);
    return 2;
}
