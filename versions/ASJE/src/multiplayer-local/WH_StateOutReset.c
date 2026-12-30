/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *data_021400c0;
extern s32 gWhSysState;
extern u8 data_02135f60;
extern u8 data_0213518c;
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern void *data_02135a44[];
extern u32 data_02135a6c[];
extern u8 data_02135104;
extern u8 data_02135f4c;
extern u32 data_0214006c;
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

    if (data_021400c0 != NULL) {
        Mem_DeleteArray(data_021400c0);
        data_021400c0 = NULL;
    }
    Wireless_DebugPrintf(&data_02135f60, &data_0213518c, gWhSysState);
    if (*(u16 *) (msg + 2) != 0) {
        Wireless_DebugPrintf(&data_02135b2c, data_02135a44[gWhSysState], gWhSysState);
        nine        = N9;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135b34, data_02135a44[nine], (u32) &gWhSysState);
        errCode = *(u16 *) (msg + 2);
        if (errCode >= 0 && (u32) errCode < 0x17U) {
            errName = data_02135a6c[errCode];
        } else {
            errName = (u32) &data_02135104;
        }
        Wireless_DebugPrintf(&data_02135f4c, &data_0213518c, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0214006c = errCopy;
        }
    } else {
        Wireless_DebugPrintf(&data_02135b2c, data_02135a44[gWhSysState], gWhSysState);
        one         = N1;
        gWhSysState = one;
        Wireless_DebugPrintf(&data_02135b34, data_02135a44[one], (u32) &gWhSysState);
        gWhStep = 0x1D;
    }
}
