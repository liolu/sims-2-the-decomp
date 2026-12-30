/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020f28b8Data {
    u8 unk_00[0x4];
    u16 unk_04;
} Func020f28b8Data;

typedef struct Func020f28b8Arg {
    s32 unk_00;
    u8 unk_04[0x4];
    Func020f28b8Data *unk_08;
} Func020f28b8Arg;

M2C_UNK getJntSRTAnmResult_(void *, M2C_UNK, s32, M2C_UNK);

/* Computes into result the joint animation result of joint jointIndex at the current frame of anmObj, clamped to
 * the animation length. */
void NNSi_G3dAnmCalcNsBca(M2C_UNK result, void *anmObj, M2C_UNK jointIndex) {
    Func020f28b8Arg *a = anmObj;
    s32 lastFrame;
    s32 frame;
    Func020f28b8Data *anim;

    anim      = a->unk_08;
    frame     = a->unk_00;
    lastFrame = anim->unk_04 << 0xC;
    if (frame >= lastFrame) {
        frame = lastFrame - 1;
    } else if (frame < 0) {
        frame = 0;
    }
    getJntSRTAnmResult_(anim, jointIndex, frame, result);
}
