#include "m2c.h"
#include "nds_regs.h"

M2C_UNK GX_SendFifo48B();

/* Sends the geometry command that multiplies by the 4x3 matrix matrix. */
void G3_MultMtx43(s32 matrix) {
    *(s32 *) REG_GXFIFO = 0x19;
    GX_SendFifo48B(matrix);
}
