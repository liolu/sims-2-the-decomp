/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK NNS_G3dGeBufferOP_N(M2C_UNK, s32 *, M2C_UNK);

/* Render command that restores a matrix from the geometry stack, with user callbacks around it. */
void NNSi_G3dFuncSbc_MTX(void *renderState) {
    s32 mtxIndex;
    s32 temp_r1;
    s32 skip;
    u8 timing;

    temp_r1 = M2C_FIELD(renderState, volatile s32 *, 8);
    if (!(temp_r1 & 0x200) && (temp_r1 & 1)) {
        if (M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x18) != NULL) {
            timing = M2C_FIELD(renderState, volatile u8 *, 0x8F);
        } else {
            timing = 0;
        }
        if (timing == 1) {
            M2C_FIELD(renderState, volatile s32 *, 8) = (s32) (M2C_FIELD(renderState, volatile s32 *, 8) & ~0x40);
            M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x18)(renderState);
            if (M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x18) != NULL) {
                timing = M2C_FIELD(renderState, volatile u8 *, 0x8F);
            } else {
                timing = 0;
            }
            skip = M2C_FIELD(renderState, volatile s32 *, 8) & 0x40;
        } else {
            skip = 0;
        }
        if (skip == 0) {
            mtxIndex = (s32) M2C_FIELD(M2C_FIELD(renderState, void **, 0), u8 *, 1);
            if (!(M2C_FIELD(renderState, volatile s32 *, 8) & 0x100)) {
                NNS_G3dGeBufferOP_N(0x14, &mtxIndex, 1);
            }
        }
        if (timing == 3) {
            M2C_FIELD(renderState, volatile s32 *, 8) = (s32) (M2C_FIELD(renderState, volatile s32 *, 8) & ~0x40);
            M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x18)(renderState);
        }
    }
    M2C_FIELD(renderState, void **, 0) = (void *) (M2C_FIELD(renderState, void **, 0) + 2);
}
