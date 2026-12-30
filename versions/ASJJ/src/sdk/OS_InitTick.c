/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK OS_EnableIrqMask(M2C_UNK);
M2C_UNK OS_SetIrqFunction(M2C_UNK, M2C_UNK *);
M2C_UNK OSi_SetTimerReserved(M2C_UNK);
extern u16 data_02145e14;
extern s32 data_02145e18;
extern M2C_UNK data_02145e1c;
extern M2C_UNK OSi_CountUpTick;

/* Library function: initializes the tick counter. */
void OS_InitTick(void) {
    if (data_02145e14 != 0) {
        return;
    }
    data_02145e14 = 1;
    OSi_SetTimerReserved(0);
    M2C_FIELD(&data_02145e1c, s32 *, 0) = 0;
    M2C_FIELD(&data_02145e1c, s32 *, 4) = 0;
    *(s16 *) REG_TM0CNT_H               = 0;
    *(s16 *) REG_TM0CNT_L               = 0;
    *(s16 *) REG_TM0CNT_H               = 0xC1;
    OS_SetIrqFunction(8, &OSi_CountUpTick);
    OS_EnableIrqMask(8);
    data_02145e18 = 0;
}
