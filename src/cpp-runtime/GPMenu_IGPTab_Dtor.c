#include "globals.h"
#include "m2c.h"

/* Destructor of the common part of the touch menu tabs: only resets the virtual table. */
void GPMenu_IGPTab_Dtor(M2C_UNK **self) {
    *self = &GPMenu_IGPTab_vtable;
}
