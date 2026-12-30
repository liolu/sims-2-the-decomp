/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CLegalMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* CLegalMenu legal notice screen destructor with deletion: restores the CMenu virtual table then frees the memory. */
M2C_UNK **CLegalMenu_DeletingDtor(M2C_UNK **menu) {
    *menu = &CLegalMenu_vtable;
    *menu = &CMenu_vtable;
    Mem_Delete(menu);
    return menu;
}
