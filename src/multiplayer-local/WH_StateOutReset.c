/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *data_02140200;
extern s32 gWhSysState;
extern u8 data_021360a0;
extern u8 data_021352cc;
extern u8 data_02135c6c;
extern u8 data_02135c74;
extern void *data_02135b84[];
extern u32 data_02135bac[];
extern u8 data_02135244;
extern u8 data_0213608c;
extern u32 data_021401ac;
extern u32 gWhStep;
void Mem_DeleteArray(void *);
void Wireless_DebugPrintf(void *, void *, u32);

/* Reset callback: frees the name broadcast by the host and puts the module back to idle, or into error. */
void WH_StateOutReset(u8 *msg) {
    s32 errCode;
    u32 errName;
    u32 errCopy;
    enum {
        N9 = 9
    } nine;
    enum {
        N1 = 1
    } one;

    if (data_02140200 != NULL) {
        Mem_DeleteArray(data_02140200);
        data_02140200 = NULL;
    }
    Wireless_DebugPrintf(&data_021360a0, &data_021352cc, gWhSysState);
    if (*(u16 *) (msg + 2) != 0) {
        Wireless_DebugPrintf(&data_02135c6c, data_02135b84[gWhSysState], gWhSysState);
        nine        = N9;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135c74, data_02135b84[nine], (u32) &gWhSysState);
        errCode = *(u16 *) (msg + 2);
        if (errCode >= 0 && (u32) errCode < 0x17U) {
            errName = data_02135bac[errCode];
        } else {
            errName = (u32) &data_02135244;
        }
        Wireless_DebugPrintf(&data_0213608c, &data_021352cc, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_021401ac = errCopy;
        }
    } else {
        Wireless_DebugPrintf(&data_02135c6c, data_02135b84[gWhSysState], gWhSysState);
        one         = N1;
        gWhSysState = one;
        Wireless_DebugPrintf(&data_02135c74, data_02135b84[one], (u32) &gWhSysState);
        gWhStep = 0x1D;
    }
}
