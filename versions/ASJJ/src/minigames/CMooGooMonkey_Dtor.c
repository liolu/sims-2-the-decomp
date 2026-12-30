/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CMooGooMonkey_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the Moogoo Monkey card game: only restores the vtables, without freeing memory. */
void CMooGooMonkey_Dtor(M2C_UNK **self) {
    *self = &CMooGooMonkey_vtable;
    *self = &CMenu_vtable;
}
