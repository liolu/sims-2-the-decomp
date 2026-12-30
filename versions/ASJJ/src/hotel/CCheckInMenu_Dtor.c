/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CCheckInMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Plain destructor of the hotel register CCheckInMenu: restores the CMenu vtable without freeing the memory. */
void CCheckInMenu_Dtor(M2C_UNK **self) {
    *self = &CCheckInMenu_vtable;
    *self = &CMenu_vtable;
}
