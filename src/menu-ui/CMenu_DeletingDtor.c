/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;

/* CMenu destructor with deletion: restores the virtual table then frees the object memory. */
M2C_UNK **CMenu_DeletingDtor(M2C_UNK **menu) {
    *menu = &CMenu_vtable;
    Mem_Delete();
    return menu;
}
