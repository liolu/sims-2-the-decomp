#include "m2c.h"

extern M2C_UNK CMenu_vtable;

/* Complete destructor of the CMenu base class; only restores the virtual table, without freeing the memory. */
void CMenu_Dtor(M2C_UNK **menu) {
    *menu = &CMenu_vtable;
}
