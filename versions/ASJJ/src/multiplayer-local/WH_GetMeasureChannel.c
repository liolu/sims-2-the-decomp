/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 mode;
} State;

void Wireless_DebugPrintf(void *, s32);
extern s32 data_02135670[];
extern s32 data_02135758;
extern s32 data_02135760;
extern u16 data_0213fc90;
extern State gWhSysState;

/* Puts wireless back to idle after the measurement and returns the number of the least busy channel. */
u16 WH_GetMeasureChannel(void) {
    Wireless_DebugPrintf(&data_02135758, data_02135670[gWhSysState.mode]);
    gWhSysState.mode = 1;
    Wireless_DebugPrintf(&data_02135760, data_02135670[gWhSysState.mode]);
    return data_0213fc90;
}
