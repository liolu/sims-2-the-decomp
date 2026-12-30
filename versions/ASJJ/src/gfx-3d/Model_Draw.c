/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void NNS_G3dReleaseMdlSet(M2C_UNK);
void NNS_G3dBindMdlSet(M2C_UNK, M2C_UNK);
void NNS_G3dGlbFlushP(void);
void NNS_G3dDraw(M2C_UNK);
void NNS_G3dDraw1Mat1Shp(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK NNS_G3dGetTex(M2C_UNK);

/* Draws the model, first re-binding its textures if they are shared; if byte +1 is non-zero, only draws the first
 * shape. */
void Model_Draw(s32 model) {
    s32 temp_r4;
    void *temp_r0;
    void *temp_r2;

    if (M2C_FIELD(model, u16 *, 0x66) & 1) {
        temp_r0                         = (void *) NNS_G3dGetTex(M2C_FIELD(model, s32 *, 0x58));
        temp_r2                         = M2C_FIELD(model, void **, 0x60);
        M2C_FIELD(temp_r0, s32 *, 8)    = (s32) M2C_FIELD(temp_r2, s32 *, 4);
        M2C_FIELD(temp_r0, s32 *, 0x18) = (s32) M2C_FIELD(temp_r2, s32 *, 8);
        M2C_FIELD(temp_r0, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r2, s32 *, 0xC);
        NNS_G3dReleaseMdlSet(M2C_FIELD(model, s32 *, 0x5C));
        NNS_G3dBindMdlSet(M2C_FIELD(model, s32 *, 0x5C), NNS_G3dGetTex(M2C_FIELD(model, s32 *, 0x58)));
    }
    NNS_G3dGlbFlushP();
    if (M2C_FIELD(model, u8 *, 1) == 0) {
        NNS_G3dDraw(model + 4);
        return;
    }
    temp_r4 = M2C_FIELD(model, s32 *, 0x5C);
    NNS_G3dDraw1Mat1Shp(temp_r4 + M2C_FIELD((temp_r4 + M2C_FIELD(temp_r4, u16 *, 0xE)), s32 *, 0xC), 0, 0, 1);
}
