#include "m2c.h"
#include "nds_regs.h"

M2C_UNK MI_Copy36B();

/* Sends to the 3D engine a 3x3 matrix mtx to multiply with the current matrix: command 0x1A followed by 36 bytes. */
void G3_MultMtx33(s32 mtx) {
    *(s32 *) REG_GXFIFO = 0x1A;
    MI_Copy36B(mtx);
}
