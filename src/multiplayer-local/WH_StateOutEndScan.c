/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, s32);
extern s32 gWhSysState;
extern s32 gWhStep;
extern s32 data_021401ac;
extern u8 data_02136500;
extern u8 data_021353bc;
extern u8 data_021364ec;
extern u8 data_02135bac;
extern u8 data_02135244;
extern u8 data_02135b84;
extern u8 data_02135c6c;
extern u8 data_02135c74;

/* Callback for the end of the scan: records any error or puts wireless back to idle. */
void WH_StateOutEndScan(u8 *msg) {
    s32 errCode;
    s32 errName;
    u16 errCopy;
    enum {
        ONE = 1
    } one;

    Wireless_DebugPrintf(&data_02136500, &data_021353bc, gWhSysState);
    gWhStep = 0x17;
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (errCode >= 0 && (u32) errCode < 0x17U) {
            errName = *(s32 *) (&data_02135bac + errCode * 4);
        } else {
            errName = (s32) &data_02135244;
        }
        Wireless_DebugPrintf(&data_021364ec, &data_021353bc, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_021401ac = errCopy;
        }
        return;
    }
    Wireless_DebugPrintf(&data_02135c6c, (void *) *(s32 *) (&data_02135b84 + gWhSysState * 4), gWhSysState);
    one         = 1;
    gWhSysState = one;
    Wireless_DebugPrintf(&data_02135c74, (void *) *(s32 *) (&data_02135b84 + one * 4), (s32) &gWhSysState);
    gWhStep = 0x17;
}
