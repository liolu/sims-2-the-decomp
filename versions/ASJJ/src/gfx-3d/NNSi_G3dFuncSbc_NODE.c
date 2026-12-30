/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Render command that handles a node: reads its visibility from the command or the animation and updates the
 * visible flag, with callbacks. */
void NNSi_G3dFuncSbc_NODE(void *renderState) {
    s32 temp_r1;
    s32 var_r0;
    s32 var_r0_2;
    u8 node;
    u8 timing;
    void *renderObj;

    if (!(M2C_FIELD(renderState, s32 *, 8) & 0x200)) {
        M2C_FIELD(renderState, u8 *, 0xAC)   = (u8) M2C_FIELD(M2C_FIELD(renderState, void **, 0), u8 *, 1);
        node                                 = M2C_FIELD(renderState, u8 *, 0xAC);
        M2C_FIELD(renderState, s32 *, 8)     = (s32) (M2C_FIELD(renderState, s32 *, 8) | 4);
        M2C_FIELD(renderState, s32 **, 0xB8) = (s32 *) (renderState + 0x184);
        if (M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x14) != NULL) {
            timing = M2C_FIELD(renderState, u8 *, 0x8E);
        } else {
            timing = 0;
        }
        if (timing == 1) {
            M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~0x40);
            M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x14)(renderState);
            if (M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x14) != NULL) {
                timing = M2C_FIELD(renderState, u8 *, 0x8E);
            } else {
                timing = 0;
            }
            var_r0 = M2C_FIELD(renderState, s32 *, 8) & 0x40;
        } else {
            var_r0 = 0;
        }
        if ((var_r0 == 0) &&
            ((renderObj = M2C_FIELD(renderState, void **, 4), temp_r1 = M2C_FIELD(renderObj, s32 *, 0x18), (temp_r1 == 0)) ||
             !((1 << (node & 0x1F)) & M2C_FIELD((renderObj + (((u32) node >> 5) * 4)), s32 *, 0x4C)) ||
             (M2C_FIELD(renderObj, s32(**)(s32 *, s32, u8), 0x1C)(M2C_FIELD(renderState, s32 **, 0xB8), temp_r1, node) ==
              0))) {
            *M2C_FIELD(renderState, s32 **, 0xB8) = M2C_FIELD(M2C_FIELD(renderState, void **, 0), u8 *, 2) & 1;
        }
        if (timing == 2) {
            M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~0x40);
            M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x14)(renderState);
            if (M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x14) != NULL) {
                timing = M2C_FIELD(renderState, u8 *, 0x8E);
            } else {
                timing = 0;
            }
            var_r0_2 = M2C_FIELD(renderState, s32 *, 8) & 0x40;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 0) {
            if (*M2C_FIELD(renderState, s32 **, 0xB8) != 0) {
                M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) | 1);
            } else {
                M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~1);
            }
        }
        if (timing == 3) {
            M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~0x40);
            M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x14)(renderState);
        }
    }
    M2C_FIELD(renderState, void **, 0) = (void *) (M2C_FIELD(renderState, void **, 0) + 3);
}
