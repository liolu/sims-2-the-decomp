/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CUnderConstructionMenu_vtable;

/* Destructor of the "under construction" screen: restores the vtables without freeing the object. */
void CUnderConstructionMenu_Dtor(M2C_UNK **self) {
    *self = &CUnderConstructionMenu_vtable;
    *self = &CMenu_vtable;
}
