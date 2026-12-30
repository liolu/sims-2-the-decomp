/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK OS_EnableIrqMask(M2C_UNK);
M2C_UNK OS_SetIrqFunction(M2C_UNK, M2C_UNK *);
M2C_UNK OSi_SetTimerReserved(M2C_UNK);
extern u16 data_021462f4;
extern s32 data_021462f8;
extern M2C_UNK data_021462fc;
extern M2C_UNK OSi_CountUpTick;

/* Library function: initializes the tick counter. */
void OS_InitTick(void) {
    if (data_021462f4 != 0) {
        return;
    }
    data_021462f4 = 1;
    OSi_SetTimerReserved(0);
    M2C_FIELD(&data_021462fc, s32 *, 0) = 0;
    M2C_FIELD(&data_021462fc, s32 *, 4) = 0;
    *(s16 *) REG_TM0CNT_H               = 0;
    *(s16 *) REG_TM0CNT_L               = 0;
    *(s16 *) REG_TM0CNT_H               = 0xC1;
    OS_SetIrqFunction(8, &OSi_CountUpTick);
    OS_EnableIrqMask(8);
    data_021462f8 = 0;
}
