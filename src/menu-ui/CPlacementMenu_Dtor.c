/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CPlacementMenu_vtable;

/* Destructor of the furniture placement menu; only restores the vtables. */
void CPlacementMenu_Dtor(M2C_UNK **self) {
    *self = &CPlacementMenu_vtable;
    *self = &CMenu_vtable;
}
