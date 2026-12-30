/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, void *);

extern u8 data_02135244;
extern u8 data_02135270;
extern u8 data_02135bac;
extern u8 data_02136924;
extern u8 data_02136938;
extern u8 *gWhSysState;
extern u8 data_021401ac;
extern u8 gWhStep;

/* Wireless shutdown callback: records any error and signals the finished step (gWhStep = 9). */
void WH_StateOutEnd(u8 *msg) {
    u8 *errName;
    u16 errCode;

    Wireless_DebugPrintf(&data_02136938, &data_02135270, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (((s32) errCode >= 0) && ((u32) errCode < 0x17U)) {
            errName = ((u8 **) &data_02135bac)[errCode];
        } else {
            errName = &data_02135244;
        }
        Wireless_DebugPrintf(&data_02136924, &data_02135270, errName);
        errCode = *(u16 *) (msg + 2);
        if (gWhSysState != (u8 *) 9) {
            *(s32 *) &data_021401ac = errCode;
        }
    }
    *(s32 *) &gWhStep = 0x9;
}
