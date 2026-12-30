/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf(void *, void *, void *);
extern u8 data_02135244;
extern u8 data_02135590;
extern u8 data_02135bac[];
extern u8 data_02136878;
extern u8 data_0213688c;
extern s32 gWhStep;
extern void *gWhSysState;
extern s32 data_021401ac;

/* Callback for the end of client exchanges: records the error or signals the finished step (0xF). */
void WH_StateOutEndChildMP(u8 *msg) {
    u16 errCode;
    u16 errCopy;
    void *errName;

    Wireless_DebugPrintf(&data_0213688c, &data_02135590, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if ((s32) errCode >= 0 && errCode < 0x17) {
            errName = ((void **) data_02135bac)[errCode];
        } else {
            errName = &data_02135244;
        }
        Wireless_DebugPrintf(&data_02136878, &data_02135590, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != (void *) 9) {
            data_021401ac = errCopy;
        }
    } else {
        gWhStep = 0xF;
    }
}
