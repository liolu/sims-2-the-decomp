/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, s32);
extern s32 gWhSysState;
extern s32 gWhStep;
extern s32 data_0214006c;
extern u16 data_0214003c;
extern u8 data_02136284;
extern u8 data_02136270;
extern u8 data_021353d8;
extern u8 data_02135a6c;
extern u8 data_02135104;
extern u8 data_02135a44;
extern u8 data_02135b2c;
extern u8 data_02135b34;

/* Callback for the end of hosting: puts the module back to idle and clears the connection mask, or records the
 * error. */
void WH_StateOutEndParent(u8 *msg) {
    s32 errCode;
    s32 errName;
    u16 errCopy;
    enum {
        ONE = 1
    } one;

    Wireless_DebugPrintf(&data_02136284, &data_021353d8, gWhSysState);
    gWhStep = 0x11;
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (errCode >= 0 && (u32) errCode < 0x17U) {
            errName = *(s32 *) (&data_02135a6c + errCode * 4);
        } else {
            errName = (s32) &data_02135104;
        }
        Wireless_DebugPrintf(&data_02136270, &data_021353d8, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0214006c = errCopy;
        }
        return;
    }
    Wireless_DebugPrintf(&data_02135b2c, (void *) *(s32 *) (&data_02135a44 + gWhSysState * 4), gWhSysState);
    one         = 1;
    gWhSysState = one;
    Wireless_DebugPrintf(&data_02135b34, (void *) *(s32 *) (&data_02135a44 + one * 4), (s32) &gWhSysState);
    gWhStep       = 0x11;
    data_0214003c = 0;
}
