/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CVacuumMGMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the vacuum minigame: only restores the virtual tables, without freeing memory. */
void CVacuumMGMenu_Dtor(M2C_UNK **self) {
    *self = &CVacuumMGMenu_vtable;
    *self = &CMenu_vtable;
}
