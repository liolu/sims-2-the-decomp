/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *a, void *b, void *c);
extern u8 data_02135244;
extern u8 data_02135308;
extern u8 data_02135bac;
extern u8 data_02135fb4;
extern u8 data_02135fc8;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_021401ac;

/* Wireless hardware enable callback: signals the finished step (0x30) or records the error. */
void WH_StateOutEnable(void *msg) {
    u8 *errName;
    s32 errCode;
    s32 errCopy;

    Wireless_DebugPrintf(&data_02135fc8, &data_02135308, *(void **) &gWhSysState);
    errCode = *(u16 *) ((u8 *) msg + 2);
    if (errCode != 0) {
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = ((u8 **) &data_02135bac)[errCode];
        } else {
            errName = &data_02135244;
        }
        Wireless_DebugPrintf(&data_02135fb4, &data_02135308, errName);
        errCopy = *(u16 *) ((u8 *) msg + 2);
        if (*(s32 *) &gWhSysState != 9) {
            *(s32 *) &data_021401ac = errCopy;
        }
        return;
    }
    gWhStep = 0x30;
}
