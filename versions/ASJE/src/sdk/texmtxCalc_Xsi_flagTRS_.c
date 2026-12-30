#include "m2c.h"

/* Texture matrix computation in Softimage XSI format, "translation, rotation and scale all neutral" case of the
 * gTexMtxXsiFuncs table: identity matrix. */
void texmtxCalc_Xsi_flagTRS_(void *mtx) {
    M2C_FIELD(mtx, s32 *, 0)    = 0x1000;
    M2C_FIELD(mtx, s32 *, 4)    = 0;
    M2C_FIELD(mtx, s32 *, 0x10) = 0;
    M2C_FIELD(mtx, s32 *, 0x14) = 0x1000;
    M2C_FIELD(mtx, s32 *, 0x30) = 0;
    M2C_FIELD(mtx, s32 *, 0x34) = 0;
}
