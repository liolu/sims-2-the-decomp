/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CVacuumMGMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Deleting destructor of the vacuum minigame: restores the base virtual table, then frees the memory. */
M2C_UNK **CVacuumMGMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CVacuumMGMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
