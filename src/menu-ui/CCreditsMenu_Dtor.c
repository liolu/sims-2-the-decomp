/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CCreditsMenu_vtable;

/* Credits destructor: restores the virtual tables, without freeing the object memory. */
void CCreditsMenu_Dtor(M2C_UNK **menu) {
    *menu = &CCreditsMenu_vtable;
    *menu = &CMenu_vtable;
}
