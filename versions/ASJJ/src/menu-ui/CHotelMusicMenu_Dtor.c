/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CHotelMusicMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Simple destructor of the CHotelMusicMenu hotel music menu: restores the CMenu virtual table. */
void CHotelMusicMenu_Dtor(M2C_UNK **self) {
    *self = &CHotelMusicMenu_vtable;
    *self = &CMenu_vtable;
}
