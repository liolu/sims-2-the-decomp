#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CCreateASim_Main_vtable;

/* Simple destructor of CCreateASim_Main, the empty menu of the other screen during Sim creation; restores the
 * CMenu vtable. */
void CCreateASim_Main_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CCreateASim_Main_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
