/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Wireless_DebugPrintf(M2C_UNK *, s32);
extern M2C_UNK data_02135b84;
extern M2C_UNK data_02135c6c;
extern M2C_UNK data_02135c74;
extern s32 gWhSysState;

/* Changes the wireless module state (gWhSysState) to newState and writes the old and new names to the debug trace. */
void WH_ChangeSysState(s32 newState) {
    Wireless_DebugPrintf(&data_02135c6c, *((M2C_UNK *) ((s8 *) &data_02135b84 + (gWhSysState * 4))));
    gWhSysState = newState;
    Wireless_DebugPrintf(&data_02135c74, *((M2C_UNK *) ((s8 *) &data_02135b84 + (newState * 4))));
}
