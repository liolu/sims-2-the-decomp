/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK NNS_G3dGlbFlushP();
M2C_UNK NNS_G3dDraw1Mat1Shp(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK NNSi_G3dModifyPolygonAttrMask(void *, M2C_UNK, M2C_UNK);

/* Draws only the first material and shape of the model after setting its light bits; used for small effect models. */
void Model_DrawSingleShape(Model *model) {
    void *modelSet;
    void *modelData;

    if (model->loaded != 1) {
        return;
    }
    modelSet  = model->modelSet;
    modelData = modelSet + M2C_FIELD((modelSet + M2C_FIELD(modelSet, u16 *, 0xE)), s32 *, 0xC);
    NNSi_G3dModifyPolygonAttrMask(modelData, 1, 0xF);
    NNS_G3dGlbFlushP();
    NNS_G3dDraw1Mat1Shp(modelData, 0, 0, 1);
}
