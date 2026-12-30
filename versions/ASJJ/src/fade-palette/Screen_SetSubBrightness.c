#include "m2c.h"

M2C_UNK GXx_SetMasterBrightness_(s32, M2C_UNK);

/* Sets the master brightness of the sub screen to brightness (register 0x0400106C). */
void Screen_SetSubBrightness(M2C_UNK brightness) {
    GXx_SetMasterBrightness_(0x400106C, brightness);
}
