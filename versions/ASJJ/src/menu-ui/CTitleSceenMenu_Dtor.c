/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CTitleSceenMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the title screen: only restores the vtables, without freeing memory. */
void CTitleSceenMenu_Dtor(M2C_UNK **self) {
    *self = &CTitleSceenMenu_vtable;
    *self = &CMenu_vtable;
}
