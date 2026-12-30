/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func01FFDA98Info {
    u8 unk_00[0x18];
    s32 unk_18;
    s32 (*unk_1C)(s32 *, s32, u8);
    u8 unk_20[0x2C];
    u32 unk_4C[8];
} Func01FFDA98Info;

typedef struct Func01FFDA98Obj {
    u8 *unk_00;
    Func01FFDA98Info *unk_04;
    s32 unk_08;
    u8 unk_0C[0x8];
    void (*unk_14)(struct Func01FFDA98Obj *);
    u8 unk_18[0x76];
    u8 unk_8E;
    u8 unk_8F[0x1D];
    u8 unk_AC;
    u8 unk_AD[0xB];
    s32 *unk_B8;
    u8 unk_BC[0xC8];
    s32 unk_184;
} Func01FFDA98Obj;

/* Render command that handles a node: reads its visibility from the command or the animation and updates the
 * visible flag, with callbacks. */
void NNSi_G3dFuncSbc_NODE(void *renderState) {
    Func01FFDA98Obj *rs = renderState;
    s32 temp_r1;
    s32 var_r0;
    s32 var_r0_2;
    u8 node;
    u8 timing;
    Func01FFDA98Info *renderObj;

    if (!(rs->unk_08 & 0x200)) {
        rs->unk_AC = rs->unk_00[1];
        node       = rs->unk_AC;
        rs->unk_08 = rs->unk_08 | 4;
        rs->unk_B8 = &rs->unk_184;
        if (rs->unk_14 != NULL) {
            timing = rs->unk_8E;
        } else {
            timing = 0;
        }
        if (timing == 1) {
            rs->unk_08 = rs->unk_08 & ~0x40;
            rs->unk_14(rs);
            if (rs->unk_14 != NULL) {
                timing = rs->unk_8E;
            } else {
                timing = 0;
            }
            var_r0 = rs->unk_08 & 0x40;
        } else {
            var_r0 = 0;
        }
        if ((var_r0 == 0) && ((renderObj = rs->unk_04, temp_r1 = renderObj->unk_18, (temp_r1 == 0)) ||
                              !((1 << (node & 0x1F)) & renderObj->unk_4C[(u32) node >> 5]) ||
                              (renderObj->unk_1C(rs->unk_B8, temp_r1, node) == 0))) {
            *rs->unk_B8 = rs->unk_00[2] & 1;
        }
        if (timing == 2) {
            rs->unk_08 = rs->unk_08 & ~0x40;
            rs->unk_14(rs);
            if (rs->unk_14 != NULL) {
                timing = rs->unk_8E;
            } else {
                timing = 0;
            }
            var_r0_2 = rs->unk_08 & 0x40;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 0) {
            if (*rs->unk_B8 != 0) {
                rs->unk_08 = rs->unk_08 | 1;
            } else {
                rs->unk_08 = rs->unk_08 & ~1;
            }
        }
        if (timing == 3) {
            rs->unk_08 = rs->unk_08 & ~0x40;
            rs->unk_14(rs);
        }
    }
    rs->unk_00 = rs->unk_00 + 3;
}
