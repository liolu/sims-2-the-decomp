/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CNoteMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the note menu: only restores the vtables, without freeing memory. */
void CNoteMenu_Dtor(M2C_UNK **self) {
    *self = &CNoteMenu_vtable;
    *self = &CMenu_vtable;
}
