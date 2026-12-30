/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 data_021400c0;
extern u8 data_0213fec0;
extern u8 data_021357a8;
extern u8 data_02135794;
extern u8 data_02134d40;
extern u8 data_02134d30;
extern s32 gWhSysState;
extern s32 data_0213fcd4;
extern void *data_02135698[];

s32 WM_StepDataSharing(void *, void *, void *);
void Wireless_DebugPrintf();

/* Sends the shared data sendData and receives the other players' data; returns 1 if the exchange advances, 0 if
 * nothing is ready or on error. */
s32 WH_StepDataSharing(void *sendData) {
    s32 result;
    void *errName;

    result = WM_StepDataSharing(&data_021400c0, sendData, &data_0213fec0);
    if (result == 7) {
        return 1;
    }
    if (result == 5) {
        Wireless_DebugPrintf(&data_021357a8);
        if (gWhSysState != 9) {
            data_0213fcd4 = result;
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
    errName = data_02135698[result];
    goto call;
els:
    errName = &data_02134d30;
call:
    Wireless_DebugPrintf(&data_02135794, &data_02134d40, errName);
    if (gWhSysState != 9) {
        data_0213fcd4 = result;
    }
    return 0;
ret1:
    return 1;
}
