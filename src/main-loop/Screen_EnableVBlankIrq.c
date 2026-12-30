/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK OS_EnableIrqMask(M2C_UNK);
M2C_UNK OS_SetIrqFunction(M2C_UNK, M2C_UNK *);
M2C_UNK OS_EnableInterrupts(M2C_UNK, u16);
extern M2C_UNK Game_OnVBlank;

/* Installs and enables the game's VBlank interrupt (Game_OnVBlank). */
void Screen_EnableVBlankIrq(void) {
    u16 oldIme;

    OS_SetIrqFunction(1, &Game_OnVBlank);
    OS_EnableIrqMask(1);
    oldIme           = *(u16 *) REG_IME;
    *(u16 *) REG_IME = 1;
    OS_EnableInterrupts(1, oldIme);
    *(s16 *) REG_DISPSTAT = 8;
}
