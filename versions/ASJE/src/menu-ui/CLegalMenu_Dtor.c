/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CLegalMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Simple destructor of the CLegalMenu legal notice screen: restores the CMenu virtual table. */
void CLegalMenu_Dtor(M2C_UNK **menu) {
    *menu = &CLegalMenu_vtable;
    *menu = &CMenu_vtable;
}
