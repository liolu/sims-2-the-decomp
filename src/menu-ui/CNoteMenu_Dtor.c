#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CNoteMenu_vtable;

/* Complete destructor of the note menu: only restores the vtables, without freeing memory. */
void CNoteMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CNoteMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
