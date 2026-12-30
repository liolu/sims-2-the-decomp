#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CHotelMusicMenu_vtable;

/* Simple destructor of the CHotelMusicMenu hotel music menu: restores the CMenu virtual table. */
void CHotelMusicMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CHotelMusicMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
