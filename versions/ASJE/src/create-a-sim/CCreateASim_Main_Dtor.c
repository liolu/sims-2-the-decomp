/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CCreateASim_Main_vtable;
extern M2C_UNK CMenu_vtable;

/* Simple destructor of CCreateASim_Main, the empty menu of the other screen during Sim creation; restores the
 * CMenu vtable. */
void CCreateASim_Main_Dtor(M2C_UNK **self) {
    *self = &CCreateASim_Main_vtable;
    *self = &CMenu_vtable;
}
