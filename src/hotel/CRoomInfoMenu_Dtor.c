#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CRoomInfoMenu_vtable;

/* Complete destructor of the room information menu: only restores the vtables, without freeing the memory. */
void CRoomInfoMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CRoomInfoMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
