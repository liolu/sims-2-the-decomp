/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CWirelessLobby_Dtor[];
extern u8 CWirelessLobby_DeletingDtor[];
extern u8 CWirelessLobby_VirtualSlot5[];
extern u8 CWirelessLobby_Stop[];
extern u8 CWirelessLobby_Update[];
extern u8 CWirelessLobby_Start[];

u32 CWirelessLobby_vtable[6] = {(u32) &CWirelessLobby_Dtor,  (u32) &CWirelessLobby_DeletingDtor,
                                (u32) &CWirelessLobby_Start, (u32) &CWirelessLobby_Update,
                                (u32) &CWirelessLobby_Stop,  (u32) &CWirelessLobby_VirtualSlot5};
