/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CListManager_Dtor();

/* Static destructor of the list of VBlank processes, a simple call to the CListManager destructor. */
s32 IVBlankProcess_ListDtor(s32 list) {
    CListManager_Dtor();
    return list;
}
