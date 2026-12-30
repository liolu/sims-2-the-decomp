/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK NNS_G3dRenderObjResetCallBack(s32);
M2C_UNK __cxa_vec_delete(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
extern M2C_UNK CollisionFadeGroup_Dtor;

/* Removes the scenery transparency callback if installed and frees the array of node groups. */
void *CollisionFade_Dtor(CollisionFade *fade) {
    s32 groupArray;

    if (fade->installed == 1) {
        NNS_G3dRenderObjResetCallBack((s32) fade->renderObj + 4);
    }
    groupArray = fade->groups;
    if (groupArray != 0) {
        __cxa_vec_delete(groupArray, 0x14, 8, &CollisionFadeGroup_Dtor);
        fade->groups = 0;
    }
    return fade;
}
