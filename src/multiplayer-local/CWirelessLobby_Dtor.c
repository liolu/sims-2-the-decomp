/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CWirelessLobby_vtable;

/* Wireless lobby destructor; only restores the vtables. */
void CWirelessLobby_Dtor(M2C_UNK **self) {
    *self = &CWirelessLobby_vtable;
    *self = &CMenu_vtable;
}
