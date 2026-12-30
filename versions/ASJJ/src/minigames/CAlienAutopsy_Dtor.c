/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CAlienAutopsy_vtable;
extern M2C_UNK CMenu_vtable;

/* Destructor of the CAlienAutopsy menu: only restores the CMenu vtable, without freeing the memory. */
void CAlienAutopsy_Dtor(M2C_UNK **self) {
    *self = &CAlienAutopsy_vtable;
    *self = &CMenu_vtable;
}
