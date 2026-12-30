/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CBuyMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Simple destructor of the CBuyMenu shop menu: restores the CMenu virtual table without freeing the memory. */
void CBuyMenu_Dtor(M2C_UNK **self) {
    *self = &CBuyMenu_vtable;
    *self = &CMenu_vtable;
}
