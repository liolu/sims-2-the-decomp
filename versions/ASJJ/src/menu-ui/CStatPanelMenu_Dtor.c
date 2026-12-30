/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CStatPanelMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the statistics panel: only restores the vtables, without freeing memory. */
void CStatPanelMenu_Dtor(M2C_UNK **self) {
    *self = &CStatPanelMenu_vtable;
    *self = &CMenu_vtable;
}
