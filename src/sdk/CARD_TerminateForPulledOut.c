/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_Terminate();
M2C_UNK PM_ForceToPowerOff(s32);
M2C_UNK CARDi_SendtoPxi(M2C_UNK, M2C_UNK);

/* Stops everything when the game card is pulled out: turns the console off if it is closed, tells the ARM7, then
 * halts the program. */
void CARD_TerminateForPulledOut(void) {
    s32 temp_r0;

    temp_r0 = (s32) (*(u16 *) 0x027FFFA8 & 0x8000) >> 0xF;
    if (temp_r0 != 0) {
        PM_ForceToPowerOff(temp_r0);
    }
    CARDi_SendtoPxi(1, 1);
    OS_Terminate();
}
