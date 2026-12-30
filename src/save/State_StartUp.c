/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Time_ReadRtc(s32, M2C_UNK);
M2C_UNK State_Reset();

/* At game start-up, resets State then reads the console clock into State+0x47F0 (3 tries). */
void State_StartUp(s32 stateAddr) {
    State_Reset();
    Time_ReadRtc(stateAddr + 0x47F0, 3);
}
