/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 removeLink_();

/* Removes animation anmObj from render object renderObj and flags the object if it was found. */
void NNS_G3dRenderObjRemoveAnmObj(s32 *renderObj, M2C_UNK anmObj) {
    if ((removeLink_(((s8 *) renderObj + 8)) == 0) && (removeLink_(((s8 *) renderObj + 0x10), anmObj) == 0) &&
        (removeLink_(((s8 *) renderObj + 0x18), anmObj) == 0)) {
        return;
    }
    *renderObj |= 0x10;
}
