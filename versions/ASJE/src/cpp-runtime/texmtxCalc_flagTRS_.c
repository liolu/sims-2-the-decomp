#include "m2c.h"

/* Library function: computes the texture matrix, variant flagTRS. */
void texmtxCalc_flagTRS_(void *mtx) {
    M2C_FIELD(mtx, s32 *, 0)    = 0x1000;
    M2C_FIELD(mtx, s32 *, 4)    = 0;
    M2C_FIELD(mtx, s32 *, 0x10) = 0;
    M2C_FIELD(mtx, s32 *, 0x14) = 0x1000;
    M2C_FIELD(mtx, s32 *, 0x30) = 0;
    M2C_FIELD(mtx, s32 *, 0x34) = 0;
}
