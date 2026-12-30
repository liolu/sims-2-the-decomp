/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 data_021405a0;
extern u8 data_021403a0;
extern u8 data_02135cbc;
extern u8 data_02135ca8;
extern u8 data_02135254;
extern u8 data_02135244;
extern s32 gWhSysState;
extern s32 data_021401ac;
extern void *data_02135bac[];

s32 WM_StepDataSharing(void *, void *, void *);
void Wireless_DebugPrintf();

/* Sends the shared data sendData and receives the other players' data; returns 1 if the exchange advances, 0 if
 * nothing is ready or on error. */
s32 WH_StepDataSharing(void *sendData) {
    s32 result;
    void *errName;

    result = WM_StepDataSharing(&data_021405a0, sendData, &data_021403a0);
    if (result == 7) {
        return 1;
    }
    if (result == 5) {
        Wireless_DebugPrintf(&data_02135cbc);
        if (gWhSysState != 9) {
            data_021401ac = result;
        }
        return 0;
    }
    if (result == 0) {
        goto ret1;
    }
    if (result < 0) {
        goto els;
    }
    if ((u32) result >= 0x17) {
        goto els;
    }
    errName = data_02135bac[result];
    goto call;
els:
    errName = &data_02135244;
call:
    Wireless_DebugPrintf(&data_02135ca8, &data_02135254, errName);
    if (gWhSysState != 9) {
        data_021401ac = result;
    }
    return 0;
ret1:
    return 1;
}
