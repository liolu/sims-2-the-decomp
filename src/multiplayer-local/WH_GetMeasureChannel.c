/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 mode;
} State;

void Wireless_DebugPrintf(void *, s32);
extern s32 data_02135b84[];
extern s32 data_02135c6c;
extern s32 data_02135c74;
extern u16 data_02140168;
extern State gWhSysState;

/* Puts wireless back to idle after the measurement and returns the number of the least busy channel. */
u16 WH_GetMeasureChannel(void) {
    Wireless_DebugPrintf(&data_02135c6c, data_02135b84[gWhSysState.mode]);
    gWhSysState.mode = 1;
    Wireless_DebugPrintf(&data_02135c74, data_02135b84[gWhSysState.mode]);
    return data_02140168;
}
