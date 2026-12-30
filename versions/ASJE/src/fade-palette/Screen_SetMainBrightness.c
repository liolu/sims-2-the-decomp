#include "m2c.h"
#include "nds_regs.h"

M2C_UNK GXx_SetMasterBrightness_(s32, M2C_UNK);

/* Sets the master brightness of the main screen to brightness (register 0x0400006C). */
void Screen_SetMainBrightness(M2C_UNK brightness) {
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
}
