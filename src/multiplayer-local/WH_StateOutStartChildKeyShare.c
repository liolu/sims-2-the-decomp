/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02135244;
extern u8 data_02135b24;
extern u8 data_02135bac;
extern u8 data_021367b0;
extern u8 data_021367c4;
extern void *gWhSysState;
extern s32 data_021401ac;
extern s32 gWhStep;

M2C_UNK Wireless_DebugPrintf(void *, void *, void *);

/* Callback for the start of client key sharing: records the error or signals the finished step. */
void WH_StateOutStartChildKeyShare(void *msg) {
    void *errName;
    u16 errCode;
    u16 errCopy;

    Wireless_DebugPrintf(&data_021367c4, &data_02135b24, gWhSysState);
    errCode = *(u16 *) ((u8 *) msg + 2);
    if (errCode != 0) {
        if (((s32) errCode >= 0) && ((u32) errCode < 0x17U)) {
            errName = *(void **) ((u8 *) &data_02135bac + errCode * 4);
        } else {
            errName = &data_02135244;
        }
        Wireless_DebugPrintf(&data_021367b0, &data_02135b24, errName);
        errCopy = *(u16 *) ((u8 *) msg + 2);
        if (gWhSysState != (void *) 9) {
            data_021401ac = (s32) errCopy;
        }
        return;
    }
    gWhStep = 0x27;
}
