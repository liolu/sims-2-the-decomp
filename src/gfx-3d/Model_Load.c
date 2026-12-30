/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020bd700Hdr {
    u8 unk_00[0xE];
    u16 unk_0E;
} Func020bd700Hdr;

typedef struct Func020bd700Sub {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func020bd700Sub;

typedef struct Func020bd700Obj {
    s8 unk_00;
    u8 unk_01[3];
    u8 unk_04[0x54];
    u8 unk_58[4];
    Func020bd700Hdr *unk_5C;
} Func020bd700Obj;

M2C_UNK ModelRes_Load();
M2C_UNK NNS_G3dRenderObjInit();

/* Loads the requested model file into the resource at +0x58, prepares the render object at +4 and marks the model
 * as loaded. */
void Model_Load(Func020bd700Obj *model) {
    Func020bd700Hdr *modelSet;

    ModelRes_Load(model->unk_58);
    modelSet = model->unk_5C;
    NNS_G3dRenderObjInit(model->unk_04, (u8 *) modelSet + ((Func020bd700Sub *) ((u8 *) modelSet + modelSet->unk_0E))->unk_0C);
    model->unk_00 = 1;
}
