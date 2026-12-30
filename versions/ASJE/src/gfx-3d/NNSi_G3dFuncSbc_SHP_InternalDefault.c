/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void NNS_G3dGeSendDL(M2C_UNK, M2C_UNK);

/* Default shape handler: sends the shape's display list, with user callbacks around it. */
void NNSi_G3dFuncSbc_SHP_InternalDefault(s32 renderState, s32 option, s32 shape) {
    s32 skip;
    u8 timing;

    if (M2C_FIELD(renderState, M2C_UNK(**)(s32), 0x20) != NULL) {
        timing = M2C_FIELD(renderState, u8 *, 0x91);
    } else {
        timing = 0;
    }
    if (timing == 1) {
        M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~0x40);
        M2C_FIELD(renderState, M2C_UNK(**)(s32), 0x20)(renderState);
        if (M2C_FIELD(renderState, M2C_UNK(**)(s32), 0x20) != NULL) {
            timing = M2C_FIELD(renderState, u8 *, 0x91);
        } else {
            timing = 0;
        }
        skip = M2C_FIELD(renderState, s32 *, 8) & 0x40;
    } else {
        skip = 0;
    }
    if ((skip == 0) && !(M2C_FIELD(renderState, s32 *, 8) & 0x100)) {
        NNS_G3dGeSendDL(shape + M2C_FIELD(shape, s32 *, 8), M2C_FIELD(shape, s32 *, 0xC));
    }
    if (timing == 2) {
        M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~0x40);
        M2C_FIELD(renderState, M2C_UNK(**)(s32), 0x20)(renderState);
        if (M2C_FIELD(renderState, M2C_UNK(**)(s32), 0x20) != NULL) {
            timing = M2C_FIELD(renderState, u8 *, 0x91);
        } else {
            timing = 0;
        }
    }
    if (timing != 3) {
        return;
    }
    M2C_FIELD(renderState, s32 *, 8) = (s32) (M2C_FIELD(renderState, s32 *, 8) & ~0x40);
    M2C_FIELD(renderState, M2C_UNK(**)(s32), 0x20)(renderState);
}
