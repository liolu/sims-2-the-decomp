/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK NNS_G3dRenderObjSetCallBack(void *, M2C_UNK *, M2C_UNK, M2C_UNK, s32);
extern M2C_UNK CollisionFade_RenderCallback;

/* Installs the transparency callback on the scenery render object (material command) if there are groups and it is
 * not installed yet. */
void CollisionFade_Install(CollisionFade *fade) {
    if (fade->groupCount == 0) {
        return;
    }
    if (fade->installed != 0) {
        return;
    }
    M2C_FIELD(fade->renderObj, void **, 0x30) = fade;
    NNS_G3dRenderObjSetCallBack(fade->renderObj + 4, &CollisionFade_RenderCallback, 0, 4, 2);
    fade->installed = 1U;
}
