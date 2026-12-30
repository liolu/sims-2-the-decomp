#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CBuyMenu_vtable;

/* Simple destructor of the CBuyMenu shop menu: restores the CMenu virtual table without freeing the memory. */
void CBuyMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CBuyMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
