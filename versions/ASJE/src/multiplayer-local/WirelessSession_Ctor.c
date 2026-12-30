/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK WirelessExtra_Ctor(void *);
M2C_UNK MIi_CpuClearFast(s32, void *, M2C_UNK);
M2C_UNK RTC_GetTime(s32 *);

/* Builds the local multiplayer session (0x490 bytes): empty packets, checking off, seed taken from the clock. */
void *WirelessSession_Ctor(void *arg0) {
    volatile s32 zeros[3];
    s32 clockTime[3];
    *(s32 *) ((u8 *) arg0 + 0) = 0;
    *(s32 *) ((u8 *) arg0 + 4) = 0;
    WirelessExtra_Ctor((u8 *) arg0 + 0x450);
    zeros[0] = 0;
    MIi_CpuClearFast(zeros[0], (u8 *) arg0 + 0x220, 0x200);
    zeros[1] = 0;
    MIi_CpuClearFast(zeros[1], (u8 *) arg0 + 0x20, 0x200);
    zeros[2] = 0;
    MIi_CpuClearFast(zeros[2], (u8 *) arg0 + 0x420, 0x44);
    *(s32 *) ((u8 *) arg0 + 0x488) = 0;
    *(s32 *) ((u8 *) arg0 + 0x484) = 0;
    *(s8 *) ((u8 *) arg0 + 0x480)  = 0;
    *(s32 *) ((u8 *) arg0 + 0x48C) = 0;
    RTC_GetTime(clockTime);
    *(s32 *) ((u8 *) arg0 + 0x448) = (clockTime[0] << (clockTime[1] + 0xC)) << (clockTime[2] + 6);
    return arg0;
}
