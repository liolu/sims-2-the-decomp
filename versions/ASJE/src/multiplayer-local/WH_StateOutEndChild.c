/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 gWhSysState;
extern u8 data_021367d0;
extern u8 data_021352cc;
extern u8 data_02135a6c;
extern u8 data_02135104;
extern u8 data_021367bc;
extern u8 data_0214006c;
extern u32 data_02135a44;
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u32 gWhStep;
extern void Wireless_DebugPrintf(void *, void *, u32);

/* Client disconnect callback: puts the module back to idle or records the error. */
void WH_StateOutEndChild(u8 *msg) {
    s32 errCode;
    u32 errName;
    enum {
        ONE = 1
    } one;
    Wireless_DebugPrintf(&data_021367d0, &data_021352cc, gWhSysState);
    errCode = *(u16 *) (msg + 2);
    if (errCode != 0 && gWhSysState != 8) {
        if (errCode >= 0 && (u32) errCode < 0x17) {
            errName = ((u32 *) &data_02135a6c)[errCode];
        } else {
            errName = (u32) &data_02135104;
        }
        Wireless_DebugPrintf(&data_021367bc, &data_021352cc, errName);
        {
            u32 errCopy = *(u16 *) (msg + 2);
            if (gWhSysState != 9) {
                *(u32 *) &data_0214006c = errCopy;
            }
        }
        return;
    }
    Wireless_DebugPrintf(&data_02135b2c, (void *) ((u32 *) &data_02135a44)[gWhSysState], gWhSysState);
    gWhSysState = 1;
    one         = 1;
    Wireless_DebugPrintf(&data_02135b34, (void *) ((u32 *) &data_02135a44)[one], (u32) &gWhSysState);
    gWhStep = 0xB;
}
