/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf(void *, void *, void *);
extern u8 data_02135104;
extern u8 data_02135450;
extern u8 data_02135a6c[];
extern u8 data_02136738;
extern u8 data_0213674c;
extern s32 gWhStep;
extern void *gWhSysState;
extern s32 data_0214006c;

/* Callback for the end of client exchanges: records the error or signals the finished step (0xF). */
void WH_StateOutEndChildMP(u8 *msg) {
    u16 errCode;
    u16 errCopy;
    void *errName;

    Wireless_DebugPrintf(&data_0213674c, &data_02135450, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if ((s32) errCode >= 0 && errCode < 0x17) {
            errName = ((void **) data_02135a6c)[errCode];
        } else {
            errName = &data_02135104;
        }
        Wireless_DebugPrintf(&data_02136738, &data_02135450, errName);
        errCopy = *(u16 *) (msg + 2);
        if (gWhSysState != (void *) 9) {
            data_0214006c = errCopy;
        }
    } else {
        gWhStep = 0xF;
    }
}
