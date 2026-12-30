/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CBuyMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* CBuyMenu shop menu destructor with deletion: restores the CMenu virtual table then frees the memory. */
M2C_UNK **CBuyMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CBuyMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
