/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CCreditsMenu_vtable;

/* Credits destructor: restores the virtual tables, then frees the object memory. */
M2C_UNK **CCreditsMenu_DeletingDtor(M2C_UNK **menu) {
    *menu = &CCreditsMenu_vtable;
    *menu = &CMenu_vtable;
    Mem_Delete(menu);
    return menu;
}
