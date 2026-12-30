/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CListManager_Dtor();

/* Destructor of a list of palette animations, a simple call to the CListManager destructor. */
s32 Palette_AnimationListDtor(s32 list) {
    CListManager_Dtor();
    return list;
}
