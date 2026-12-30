/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CCrimeMGMenu_vtable;

/* Destructor of the crime-fighting minigame touch screen; only restores the vtables. */
void CCrimeMGMenu_Dtor(M2C_UNK **self) {
    *self = &CCrimeMGMenu_vtable;
    *self = &CMenu_vtable;
}
