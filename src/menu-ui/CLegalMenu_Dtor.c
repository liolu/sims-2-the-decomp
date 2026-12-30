#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CLegalMenu_vtable;

/* Simple destructor of the CLegalMenu legal notice screen: restores the CMenu virtual table. */
void CLegalMenu_Dtor(M2C_UNK **menu) {
    *(M2C_UNK *volatile *) menu = &CLegalMenu_vtable;
    *(M2C_UNK *volatile *) menu = &CMenu_vtable;
}
