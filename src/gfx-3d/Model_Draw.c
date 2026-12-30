/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func020bd660Mtx {
    u8 unk_00[8];
    s32 unk_08;
    u8 unk_0C[0xC];
    s32 unk_18;
    u8 unk_1C[0x10];
    s32 unk_2C;
} Func020bd660Mtx;

typedef struct Func020bd660Src {
    u8 unk_00[4];
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} Func020bd660Src;

typedef struct Func020bd660Res {
    u8 unk_00[0xE];
    u16 unk_0E;
} Func020bd660Res;

typedef struct Func020bd660Blk {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func020bd660Blk;

typedef struct Func020bd660Obj {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02[2];
    u8 unk_04[0x54];
    void *unk_58;
    Func020bd660Res *unk_5C;
    Func020bd660Src *unk_60;
    u8 unk_64[2];
    u16 unk_66;
} Func020bd660Obj;

void NNS_G3dReleaseMdlSet(void *);
void NNS_G3dBindMdlSet(void *, void *);
void NNS_G3dGlbFlushP(void);
void NNS_G3dDraw(void *);
void NNS_G3dDraw1Mat1Shp(void *, s32, s32, s32);
void *NNS_G3dGetTex(void *);

/* Draws the model, first re-binding its textures if they are shared; if byte +1 is non-zero, only draws the first
 * shape. */
void Model_Draw(Func020bd660Obj *model) {
    Func020bd660Res *modelSet;
    Func020bd660Mtx *texRes;
    Func020bd660Src *vramTex;

    if (model->unk_66 & 1) {
        texRes         = NNS_G3dGetTex(model->unk_58);
        vramTex        = model->unk_60;
        texRes->unk_08 = vramTex->unk_04;
        texRes->unk_18 = vramTex->unk_08;
        texRes->unk_2C = vramTex->unk_0C;
        NNS_G3dReleaseMdlSet(model->unk_5C);
        NNS_G3dBindMdlSet(model->unk_5C, NNS_G3dGetTex(model->unk_58));
    }
    NNS_G3dGlbFlushP();
    if (model->unk_01 == 0) {
        NNS_G3dDraw(model->unk_04);
        return;
    }
    modelSet = model->unk_5C;
    NNS_G3dDraw1Mat1Shp((u8 *) modelSet + ((Func020bd660Blk *) ((u8 *) modelSet + modelSet->unk_0E))->unk_0C, 0, 0, 1);
}
