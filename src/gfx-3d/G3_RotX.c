/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

/* Multiplies the current matrix by a rotation about X, with sinValue the sine and cosValue the cosine. */
void G3_RotX(s32 sinValue, s32 cosValue) {
    *(s32 *) REG_MTX_MULT_3X3 = 0x1000;
    *(s32 *) REG_MTX_MULT_3X3 = 0;
    *(s32 *) REG_MTX_MULT_3X3 = 0;
    *(s32 *) REG_MTX_MULT_3X3 = 0;
    *(s32 *) REG_MTX_MULT_3X3 = cosValue;
    *(s32 *) REG_MTX_MULT_3X3 = sinValue;
    *(s32 *) REG_MTX_MULT_3X3 = 0;
    *(s32 *) REG_MTX_MULT_3X3 = 0 - sinValue;
    *(s32 *) REG_MTX_MULT_3X3 = cosValue;
}
