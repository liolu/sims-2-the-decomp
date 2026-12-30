#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CMooGooMonkey_vtable;

/* Complete destructor of the Moogoo Monkey card game: only restores the vtables, without freeing memory. */
void CMooGooMonkey_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CMooGooMonkey_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
