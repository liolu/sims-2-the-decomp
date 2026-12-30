/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CRoomInfoMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the room information menu: only restores the vtables, without freeing the memory. */
void CRoomInfoMenu_Dtor(M2C_UNK **self) {
    *self = &CRoomInfoMenu_vtable;
    *self = &CMenu_vtable;
}
