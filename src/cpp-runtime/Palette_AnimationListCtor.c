/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CListManager_CtorStatic();

/* Static constructor of a list of palette animations, a simple call to the CListManager constructor. */
s32 Palette_AnimationListCtor(s32 list) {
    CListManager_CtorStatic();
    return list;
}
