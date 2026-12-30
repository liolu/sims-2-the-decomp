/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CCreateASim_Main_vtable;
extern M2C_UNK CMenu_vtable;

/* Deleting destructor of CCreateASim_Main: restores the CMenu vtable then frees the memory. */
M2C_UNK **CCreateASim_Main_DeletingDtor(M2C_UNK **self) {
    *self = &CCreateASim_Main_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
