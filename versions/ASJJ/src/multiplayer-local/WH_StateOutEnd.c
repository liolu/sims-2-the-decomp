/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Wireless_DebugPrintf(void *, void *, void *);

extern u8 data_02134d30;
extern u8 data_02134d5c;
extern u8 data_02135698;
extern u8 data_02136410;
extern u8 data_02136424;
extern u8 *gWhSysState;
extern u8 data_0213fcd4;
extern u8 gWhStep;

/* Wireless shutdown callback: records any error and signals the finished step (gWhStep = 9). */
void WH_StateOutEnd(u8 *msg) {
    u8 *errName;
    u16 errCode;

    Wireless_DebugPrintf(&data_02136424, &data_02134d5c, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0) {
        if (((s32) errCode >= 0) && ((u32) errCode < 0x17U)) {
            errName = ((u8 **) &data_02135698)[errCode];
        } else {
            errName = &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02136410, &data_02134d5c, errName);
        errCode = *(u16 *) (msg + 2);
        if (gWhSysState != (u8 *) 9) {
            *(s32 *) &data_0213fcd4 = errCode;
        }
    }
    *(s32 *) &gWhStep = 0x9;
}
