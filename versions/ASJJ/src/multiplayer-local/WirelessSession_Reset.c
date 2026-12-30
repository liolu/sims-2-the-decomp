/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void MIi_CpuClearFast(s32 arg0, u8 *arg1, s32 arg2);
void RTC_GetTime(s32 *arg0);

/* Clears the sent and received packets, the validity flags and the counter, then computes a seed from the console
 * time. */
void WirelessSession_Reset(u8 *session) {
    volatile s32 t0;
    volatile s32 t1;
    volatile s32 t2;
    s32 clockTime[3];

    t0 = 0;
    MIi_CpuClearFast(t0, session + 544, 512);
    t1 = 0;
    MIi_CpuClearFast(t1, session + 32, 512);
    t2 = 0;
    MIi_CpuClearFast(t2, session + 1056, 76);
    *(s32 *) (session + 1168) = 0;
    *(s32 *) (session + 1164) = 0;
    *(u8 *) (session + 1160)  = 0;
    *(s32 *) (session + 1172) = 0;
    RTC_GetTime(clockTime);
    *(s32 *) (session + 1104) = (clockTime[0] << (clockTime[1] + 12)) << (clockTime[2] + 6);
}
