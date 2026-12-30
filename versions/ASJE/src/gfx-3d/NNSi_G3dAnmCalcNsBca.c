/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK getJntSRTAnmResult_(void *, M2C_UNK, s32, M2C_UNK);

/* Computes into result the joint animation result of joint jointIndex at the current frame of anmObj, clamped to
 * the animation length. */
void NNSi_G3dAnmCalcNsBca(M2C_UNK result, void *anmObj, M2C_UNK jointIndex) {
    s32 lastFrame;
    s32 frame;
    void *anim;

    anim      = M2C_FIELD(anmObj, void **, 8);
    frame     = M2C_FIELD(anmObj, s32 *, 0);
    lastFrame = M2C_FIELD(anim, u16 *, 4) << 0xC;
    if (frame >= lastFrame) {
        frame = lastFrame - 1;
    } else if (frame < 0) {
        frame = 0;
    }
    getJntSRTAnmResult_(anim, jointIndex, frame, result);
}
