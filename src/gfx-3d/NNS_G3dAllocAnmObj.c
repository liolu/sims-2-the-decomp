/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK NNS_FndAllocFromAllocator(M2C_UNK, s32);
s32 NNS_G3dAnmObjCalcSizeRequired(M2C_UNK, M2C_UNK);

/* Allocates from allocator allocator an animation object sized for animation anim and model model. */
void NNS_G3dAllocAnmObj(M2C_UNK allocator, M2C_UNK anim, M2C_UNK model) {
    NNS_FndAllocFromAllocator(allocator, NNS_G3dAnmObjCalcSizeRequired(anim, model));
}
