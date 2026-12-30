/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, void *);

extern u8 data_02135104;
extern u8 data_02135130;
extern u8 data_02135a6c;
extern u8 data_021367e4;
extern u8 data_021367f8;
extern u8 *gWhSysState;
extern u8 data_0214006c;
extern u8 gWhStep;

/* Wireless shutdown callback: records any error and signals the finished step (gWhStep = 9). */
void WH_StateOutEnd(u8 *msg) {
    u8 *errName;
    u16 errCode;

    Wireless_DebugPrintf(&data_021367f8, &data_02135130, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (((s32) errCode >= 0) && ((u32) errCode < 0x17U)) {
            errName = ((u8 **) &data_02135a6c)[errCode];
        } else {
            errName = &data_02135104;
        }
        Wireless_DebugPrintf(&data_021367e4, &data_02135130, errName);
        errCode = *(u16 *) (msg + 2);
        if (gWhSysState != (u8 *) 9) {
            *(s32 *) &data_0214006c = errCode;
        }
    }
    *(s32 *) &gWhStep = 0x9;
}
