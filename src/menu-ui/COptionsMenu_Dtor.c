/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK COptionsMenu_vtable;

/* Destructor of the options menu: restores the vtables without freeing the object. */
void COptionsMenu_Dtor(M2C_UNK **self) {
    *self = &COptionsMenu_vtable;
    *self = &CMenu_vtable;
}
