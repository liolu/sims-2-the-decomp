/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CWirelessLobby_vtable;

/* Destroys the wireless lobby and frees its memory. */
M2C_UNK **CWirelessLobby_DeletingDtor(M2C_UNK **self) {
    *self = &CWirelessLobby_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
