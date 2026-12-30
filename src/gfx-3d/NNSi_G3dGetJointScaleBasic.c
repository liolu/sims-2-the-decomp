/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020F34FCDst {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} Func020F34FCDst;

typedef struct Func020F34FCSrc {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func020F34FCSrc;

/* Copies the joint scale scale into result result, or flags the scale as unit if bit 4 of nodeFlags is set. */
void NNSi_G3dGetJointScaleBasic(void *result, void *scale, s32 arg2, s32 nodeFlags) {
    Func020F34FCDst *joint = result;
    Func020F34FCSrc *src   = scale;

    if (nodeFlags & 4) {
        joint->unk_00 |= 1;
    } else {
        joint->unk_04 = src->unk_00;
        joint->unk_08 = src->unk_04;
        joint->unk_0C = src->unk_08;
    }
    joint->unk_00 |= 0x18;
}
