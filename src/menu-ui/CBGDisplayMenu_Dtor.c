/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CBGDisplayMenu_vtable;

/* Still picture menu destructor: restores the virtual tables, without freeing the object memory. */
void CBGDisplayMenu_Dtor(M2C_UNK **self) {
    *self = &CBGDisplayMenu_vtable;
    *self = &CMenu_vtable;
}
