#include "m2c.h"
#include "nds_regs.h"

M2C_UNK MIi_CpuCopy16(M2C_UNK, s32, M2C_UNK);

/* Copies the 16-byte edge color table table into the edge color registers. */
void G3X_SetEdgeColorTable(M2C_UNK table) {
    MIi_CpuCopy16(table, REG_EDGE_COLOR, 0x10);
}
