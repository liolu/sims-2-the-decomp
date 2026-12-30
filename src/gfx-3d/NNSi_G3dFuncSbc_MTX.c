/* compiler: 1.2/sp2p3  */
#include "m2c.h"

void NNS_G3dGeBufferOP_N(u32, const u32 *, u32);

typedef struct Func01ffd9c0Obj {
    u8 *unk_00;
    u8 unk_04[4];
    s32 unk_08;
    u8 unk_0C[0xC];
    void (*unk_18)(struct Func01ffd9c0Obj *);
    u8 unk_1C[0x73];
    u8 unk_8F;
} Func01ffd9c0Obj;

/* Render command that restores a matrix from the geometry stack, with user callbacks around it. */
void NNSi_G3dFuncSbc_MTX(void *renderState) {
    Func01ffd9c0Obj *rs = renderState;
    u32 mtxIndex;
    s32 flags;
    s32 skip;
    u8 timing;

    flags = rs->unk_08;
    if (!(flags & 0x200) && (flags & 1)) {
        if (rs->unk_18 != NULL) {
            timing = rs->unk_8F;
        } else {
            timing = 0;
        }
        if (timing == 1) {
            rs->unk_08 &= ~0x40;
            rs->unk_18(rs);
            if (rs->unk_18 != NULL) {
                timing = rs->unk_8F;
            } else {
                timing = 0;
            }
            skip = rs->unk_08 & 0x40;
        } else {
            skip = 0;
        }
        if (skip == 0) {
            mtxIndex = rs->unk_00[1];
            if (!(rs->unk_08 & 0x100)) {
                NNS_G3dGeBufferOP_N(0x14, &mtxIndex, 1);
            }
        }
        if (timing == 3) {
            rs->unk_08 &= ~0x40;
            rs->unk_18(rs);
        }
    }
    rs->unk_00 += 2;
}
