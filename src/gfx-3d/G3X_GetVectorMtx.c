/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"
#include "nds_regs.h"

void MI_Copy36B(M2C_UNK, M2C_UNK);

/* Copies the vector matrix into dest; returns -1 if the geometry engine is busy, otherwise 0. */
s32 G3X_GetVectorMtx(s32 dest) {
    if (*(s32 *) REG_GXSTAT & 0x08000000) {
        return -1;
    }
    MI_Copy36B(0x04000680, dest);
    return 0;
}
