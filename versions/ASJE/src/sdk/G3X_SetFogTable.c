#include "m2c.h"
#include "nds_regs.h"

M2C_UNK MI_Copy32B(M2C_UNK, s32);

/* Copies the 32 bytes of the 3D fog density table from fogTable to register 0x04000360. */
void G3X_SetFogTable(M2C_UNK fogTable) {
    MI_Copy32B(fogTable, REG_FOG_TABLE);
}
