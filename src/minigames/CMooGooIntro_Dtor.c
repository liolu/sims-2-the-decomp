#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CMooGooIntro_vtable;

/* Complete destructor of the Moogoo Monkey rules screen: only restores the vtables, without freeing the memory. */
void CMooGooIntro_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CMooGooIntro_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
