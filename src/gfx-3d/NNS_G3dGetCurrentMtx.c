/* compiler: 1.2/sp2p3  */
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK NNS_G3dGeFlushBuffer();
M2C_UNK MTX_Copy44To43_();
s32 G3X_GetVectorMtx();
s32 G3X_GetClipMtx();

/* Reads back the current geometry matrices: the position matrix into posMtx (4x3) and the vector matrix into
 * vecMtx. */
void NNS_G3dGetCurrentMtx(s32 posMtx, s32 vecMtx) {
    u8 clipMtx[64];

    NNS_G3dGeFlushBuffer();
    *(s32 *) REG_MTX_MODE     = 0;
    *(s32 *) REG_MTX_PUSH     = 0;
    *(s32 *) REG_MTX_IDENTITY = 0;
    if (posMtx != 0) {
        do {

        } while (G3X_GetClipMtx(clipMtx) != 0);
        MTX_Copy44To43_(clipMtx, posMtx);
    }
    if (vecMtx != 0) {
        do {

        } while (G3X_GetVectorMtx(vecMtx) != 0);
    }
    *(s32 *) REG_MTX_POP      = 1;
    *(M2C_UNK *) REG_MTX_MODE = 2;
}
