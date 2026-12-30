/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CInvalidMenu_vtable;

/* Destructor of the empty menu CInvalidMenu (menu 0), which has nothing to free. */
void CInvalidMenu_Dtor(M2C_UNK **self) {
    *self = &CInvalidMenu_vtable;
    *self = &CMenu_vtable;
}
