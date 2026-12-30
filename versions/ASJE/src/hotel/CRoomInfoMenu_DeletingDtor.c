/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CRoomInfoMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Deleting destructor of the room information menu: restores the base vtable, then frees the memory. */
M2C_UNK **CRoomInfoMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CRoomInfoMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
