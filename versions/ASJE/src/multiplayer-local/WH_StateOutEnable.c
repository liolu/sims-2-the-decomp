/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *a, void *b, void *c);
extern u8 data_02135104;
extern u8 data_021351c8;
extern u8 data_02135a6c;
extern u8 data_02135e74;
extern u8 data_02135e88;
extern s32 gWhStep;
extern s32 gWhSysState;
extern s32 data_0214006c;

/* Wireless hardware enable callback: signals the finished step (0x30) or records the error. */
void WH_StateOutEnable(void *msg) {
    u8 *errName;
    s32 errCode;
    s32 errCopy;

    Wireless_DebugPrintf(&data_02135e88, &data_021351c8, *(void **) &gWhSysState);
    errCode = *(u16 *) ((u8 *) msg + 2);
    if (errCode != 0) {
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = ((u8 **) &data_02135a6c)[errCode];
        } else {
            errName = &data_02135104;
        }
        Wireless_DebugPrintf(&data_02135e74, &data_021351c8, errName);
        errCopy = *(u16 *) ((u8 *) msg + 2);
        if (*(s32 *) &gWhSysState != 9) {
            *(s32 *) &data_0214006c = errCopy;
        }
        return;
    }
    gWhStep = 0x30;
}
