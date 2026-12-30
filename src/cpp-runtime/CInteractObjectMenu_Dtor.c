/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CInteractObjectMenu_vtable;

/* Destroys menu 15 (interaction with an object) without freeing its memory. */
void CInteractObjectMenu_Dtor(M2C_UNK **self) {
    *self = &CInteractObjectMenu_vtable;
    *self = &CMenu_vtable;
}
