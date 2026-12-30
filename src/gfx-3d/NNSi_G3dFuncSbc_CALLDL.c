/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK NNS_G3dGeSendDL(void *, s32);

/* Render command that sends a display list stored in the command stream, with user callbacks around it. */
void NNSi_G3dFuncSbc_CALLDL(void *renderState) {
    s32 skip;
    u8 timing;
    void *cmd;

    if (M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x34) != NULL) {
        timing = M2C_FIELD(renderState, u8 *, 0x96);
    } else {
        timing = 0;
    }
    if (timing == 1) {
        M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~0x40);
        M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x34)(renderState);
        if (M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x34) != NULL) {
            timing = M2C_FIELD(renderState, u8 *, 0x96);
        } else {
            timing = 0;
        }
        skip = M2C_FIELD(renderState, s32 *, 8) & 0x40;
    } else {
        skip = 0;
    }
    if (!(M2C_FIELD(renderState, s32 *, 8) & 0x100) && (skip == 0)) {
        cmd = M2C_FIELD(renderState, void **, 0);
        NNS_G3dGeSendDL(cmd + (M2C_FIELD(cmd, u8 *, 1) | (M2C_FIELD(cmd, u8 *, 2) << 8) | (M2C_FIELD(cmd, u8 *, 3) << 0x10) |
                               (M2C_FIELD(cmd, u8 *, 4) << 0x18)),
                        M2C_FIELD(cmd, u8 *, 5) | (M2C_FIELD(cmd, u8 *, 6) << 8) | (M2C_FIELD(cmd, u8 *, 7) << 0x10) |
                            (M2C_FIELD(cmd, u8 *, 8) << 0x18));
    }
    if (timing == 3) {
        M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~0x40);
        M2C_FIELD(renderState, M2C_UNK(**)(void *), 0x34)(renderState);
    }
    M2C_FIELD(renderState, void **, 0) = (void *) (M2C_FIELD(renderState, void **, 0) + 9);
}
