/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CMusicGame_vtable;

/* Destructor of the music mixer menu; only restores the vtables. */
void CMusicGame_Dtor(M2C_UNK **self) {
    *self = &CMusicGame_vtable;
    *self = &CMenu_vtable;
}
