/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IVBlankProcess_BaseDtor();

/* Destructor of CPopupManager: removes the object from the list of VBlank processes. */
M2C_UNK **CPopupManager_Dtor(M2C_UNK **self) {
    *self = &CPopupManager_vtable;
    IVBlankProcess_BaseDtor();
    return self;
}
