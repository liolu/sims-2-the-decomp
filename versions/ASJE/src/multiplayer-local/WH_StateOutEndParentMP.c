/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02135104;
extern u8 data_021355e8;
extern u8 data_02135a6c;
extern u8 data_02136220;
extern u8 data_02136234;
extern void *gWhSysState;
extern s32 data_0214006c;
extern s32 gWhStep;

M2C_UNK Wireless_DebugPrintf(void *, void *, void *);

/* Callback for the end of host exchanges: records the error or signals the finished step (0x15). */
void WH_StateOutEndParentMP(void *msg) {
    void *errName;
    u16 errCode;
    u16 errCopy;

    Wireless_DebugPrintf(&data_02136234, &data_021355e8, gWhSysState);
    errCode = *(u16 *) ((u8 *) msg + 2);
    if (errCode != 0) {
        if (((s32) errCode >= 0) && ((u32) errCode < 0x17U)) {
            errName = *(void **) ((u8 *) &data_02135a6c + errCode * 4);
        } else {
            errName = &data_02135104;
        }
        Wireless_DebugPrintf(&data_02136220, &data_021355e8, errName);
        errCopy = *(u16 *) ((u8 *) msg + 2);
        if (gWhSysState != (void *) 9) {
            data_0214006c = (s32) errCopy;
        }
        return;
    }
    gWhStep = 0x15;
}
