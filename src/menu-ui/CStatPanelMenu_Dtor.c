#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CStatPanelMenu_vtable;

/* Complete destructor of the statistics panel: only restores the vtables, without freeing memory. */
void CStatPanelMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CStatPanelMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
