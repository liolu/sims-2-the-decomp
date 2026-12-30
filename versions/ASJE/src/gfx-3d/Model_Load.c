/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ModelRes_Load();
M2C_UNK NNS_G3dRenderObjInit();

/* Loads the requested model file into the resource at +0x58, prepares the render object at +4 and marks the model
 * as loaded. */
void Model_Load(void *model) {
    void *temp_r2;

    ModelRes_Load(model + 0x58);
    temp_r2 = M2C_FIELD(model, void **, 0x5C);
    NNS_G3dRenderObjInit(model + 4, temp_r2 + M2C_FIELD((temp_r2 + M2C_FIELD(temp_r2, u16 *, 0xE)), s32 *, 0xC));
    M2C_FIELD(model, s8 *, 0) = 1;
}
