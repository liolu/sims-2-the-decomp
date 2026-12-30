#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CTitleSceenMenu_vtable;

/* Complete destructor of the title screen: only restores the vtables, without freeing memory. */
void CTitleSceenMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CTitleSceenMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
