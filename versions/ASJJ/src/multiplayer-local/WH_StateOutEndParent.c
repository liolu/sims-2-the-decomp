/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, s32);
extern s32 gWhSysState;
extern s32 gWhStep;
extern s32 data_0213fcd4;
extern u16 data_0213fca4;
extern u8 data_02135eb0;
extern u8 data_02135e9c;
extern u8 data_02135004;
extern u8 data_02135698;
extern u8 data_02134d30;
extern u8 data_02135670;
extern u8 data_02135758;
extern u8 data_02135760;

/* Callback for the end of hosting: puts the module back to idle and clears the connection mask, or records the
 * error. */
void WH_StateOutEndParent(u8 *msg) {
    s32 errCode;
    s32 errName;
    u16 errCopy;
    enum {
        ONE = 1
    } one;

    Wireless_DebugPrintf(&data_02135eb0, &data_02135004, gWhSysState);
    gWhStep = 0x11;
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (errCode >= 0 && (u32) errCode < 0x17U) {
            errName = *(s32 *) (&data_02135698 + errCode * 4);
        } else {
            errName = (s32) &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02135e9c, &data_02135004, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0213fcd4 = errCopy;
        }
        return;
    }
    Wireless_DebugPrintf(&data_02135758, (void *) *(s32 *) (&data_02135670 + gWhSysState * 4), gWhSysState);
    one         = 1;
    gWhSysState = one;
    Wireless_DebugPrintf(&data_02135760, (void *) *(s32 *) (&data_02135670 + one * 4), (s32) &gWhSysState);
    gWhStep       = 0x11;
    data_0213fca4 = 0;
}
