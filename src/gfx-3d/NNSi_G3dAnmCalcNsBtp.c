/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK NNSi_G3dGetTexPatAnmFV(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK NNSi_G3dGetTexPatAnmPlttNameByIdx(M2C_UNK, M2C_UNK);
M2C_UNK NNSi_G3dGetTexPatAnmTexNameByIdx(M2C_UNK, M2C_UNK);
void SetPlttParamaters_(M2C_UNK, M2C_UNK, M2C_UNK);
void SetTexParamaters_(M2C_UNK, M2C_UNK, M2C_UNK);

/* Computes the texture pattern animation of material matIndex at the current frame of anmObj: applies the texture
 * and palette to result. */
void NNSi_G3dAnmCalcNsBtp(s32 result, s32 anmObj, s32 matIndex) {
    s32 anim;
    u8 plttIndex;
    void *frameValue;

    anim       = M2C_FIELD(anmObj, s32 *, 8);
    frameValue = (void *) NNSi_G3dGetTexPatAnmFV(anim, (s32) (u16) matIndex,
                                                 (s32) ((u32) (M2C_FIELD(anmObj, s32 *, 0) * 0x10) >> 0x10));
    SetTexParamaters_(M2C_FIELD(anmObj, s32 *, 0x14),
                      NNSi_G3dGetTexPatAnmTexNameByIdx(anim, (s32) M2C_FIELD(frameValue, u8 *, 2)), result);
    plttIndex = M2C_FIELD(frameValue, u8 *, 3);
    if (plttIndex == 0xFF) {
        return;
    }
    SetPlttParamaters_(M2C_FIELD(anmObj, s32 *, 0x14), NNSi_G3dGetTexPatAnmPlttNameByIdx(anim, (s32) plttIndex), result);
}
