/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf(void *, void *, void *);
extern u8 data_02134d30;
extern u8 data_0213507c;
extern u8 data_02135698[];
extern u8 data_02136364;
extern u8 data_02136378;
extern s32 gWhStep;
extern void *gWhSysState;
extern s32 data_0213fcd4;

/* Callback for the end of client exchanges: records the error or signals the finished step (0xF). */
void WH_StateOutEndChildMP(u8 *msg) {
    u16 errCode;
    u16 errCopy;
    void *errName;

    Wireless_DebugPrintf(&data_02136378, &data_0213507c, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if ((s32) errCode >= 0 && errCode < 0x17) {
            errName = ((void **) data_02135698)[errCode];
        } else {
            errName = &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02136364, &data_0213507c, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != (void *) 9) {
            data_0213fcd4 = errCopy;
        }
    } else {
        gWhStep = 0xF;
    }
}
