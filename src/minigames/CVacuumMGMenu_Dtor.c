#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CVacuumMGMenu_vtable;

/* Complete destructor of the vacuum minigame: only restores the virtual tables, without freeing memory. */
void CVacuumMGMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CVacuumMGMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
