/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CScratchPlayMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the scratch game: only restores the vtables, without freeing memory. */
void CScratchPlayMenu_Dtor(M2C_UNK **self) {
    *self = &CScratchPlayMenu_vtable;
    *self = &CMenu_vtable;
}
