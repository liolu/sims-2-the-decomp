/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 data_02140460;
extern u8 data_02140260;
extern u8 data_02135b7c;
extern u8 data_02135b68;
extern u8 data_02135114;
extern u8 data_02135104;
extern s32 gWhSysState;
extern s32 data_0214006c;
extern void *data_02135a6c[];

s32 WM_StepDataSharing(void *, void *, void *);
void Wireless_DebugPrintf();

/* Sends the shared data sendData and receives the other players' data; returns 1 if the exchange advances, 0 if
 * nothing is ready or on error. */
s32 WH_StepDataSharing(void *sendData) {
    s32 result;
    void *errName;

    result = WM_StepDataSharing(&data_02140460, sendData, &data_02140260);
    if (result == 7) {
        return 1;
    }
    if (result == 5) {
        Wireless_DebugPrintf(&data_02135b7c);
        if (gWhSysState != 9) {
            data_0214006c = result;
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
    errName = data_02135a6c[result];
    goto call;
els:
    errName = &data_02135104;
call:
    Wireless_DebugPrintf(&data_02135b68, &data_02135114, errName);
    if (gWhSysState != 9) {
        data_0214006c = result;
    }
    return 0;
ret1:
    return 1;
}
