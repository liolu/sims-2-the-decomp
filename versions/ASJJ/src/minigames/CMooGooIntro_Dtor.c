/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CMooGooIntro_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the Moogoo Monkey rules screen: only restores the vtables, without freeing the memory. */
void CMooGooIntro_Dtor(M2C_UNK **self) {
    *self = &CMooGooIntro_vtable;
    *self = &CMenu_vtable;
}
