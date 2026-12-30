/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *data_0213fd20;
extern s32 gWhSysState;
extern u8 data_02135b8c;
extern u8 data_02134db8;
extern u8 data_02135758;
extern u8 data_02135760;
extern void *data_02135670[];
extern u32 data_02135698[];
extern u8 data_02134d30;
extern u8 data_02135b78;
extern u32 data_0213fcd4;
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

    if (data_0213fd20 != NULL) {
        Mem_DeleteArray(data_0213fd20);
        data_0213fd20 = NULL;
    }
    Wireless_DebugPrintf(&data_02135b8c, &data_02134db8, gWhSysState);
    if (*(u16 *) (msg + 2) != 0) {
        Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState], gWhSysState);
        nine        = N9;
        gWhSysState = nine;
        Wireless_DebugPrintf(&data_02135760, data_02135670[nine], (u32) &gWhSysState);
        errCode = *(u16 *) (msg + 2);
        if (errCode >= 0 && (u32) errCode < 0x17U) {
            errName = data_02135698[errCode];
        } else {
            errName = (u32) &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02135b78, &data_02134db8, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != 9) {
            data_0213fcd4 = errCopy;
        }
    } else {
        Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState], gWhSysState);
        one         = N1;
        gWhSysState = one;
        Wireless_DebugPrintf(&data_02135760, data_02135670[one], (u32) &gWhSysState);
        gWhStep = 0x1D;
    }
}
