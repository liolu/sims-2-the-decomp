/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CSpamMenu_vtable;

/* Complete destructor of the spam menu CSpamMenu: restores the vtables without freeing the memory. */
void CSpamMenu_Dtor(M2C_UNK **self) {
    *self = &CSpamMenu_vtable;
    *self = &CMenu_vtable;
}
