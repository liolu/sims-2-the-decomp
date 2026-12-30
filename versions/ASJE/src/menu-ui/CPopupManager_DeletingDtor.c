/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IVBlankProcess_BaseDtor();
extern M2C_UNK CPopupManager_vtable;

/* Deleting destructor of the global message and menu object: removes it from the VBlank processes, then frees it. */
M2C_UNK **CPopupManager_DeletingDtor(M2C_UNK **self) {
    *self = &CPopupManager_vtable;
    IVBlankProcess_BaseDtor();
    Mem_Delete(self);
    return self;
}
