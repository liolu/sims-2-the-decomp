#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CCheckInMenu_vtable;

/* Plain destructor of the hotel register CCheckInMenu: restores the CMenu vtable without freeing the memory. */
void CCheckInMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CCheckInMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
