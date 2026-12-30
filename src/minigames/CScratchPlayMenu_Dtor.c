#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CScratchPlayMenu_vtable;

/* Complete destructor of the scratch game: only restores the vtables, without freeing memory. */
void CScratchPlayMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CScratchPlayMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
