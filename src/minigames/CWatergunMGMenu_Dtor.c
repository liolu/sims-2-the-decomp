#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CWatergunMGMenu_vtable;

/* Complete destructor of the water gun menu: only restores the virtual tables, without freeing memory. */
void CWatergunMGMenu_Dtor(M2C_UNK **self) {
    *(M2C_UNK *volatile *) self = &CWatergunMGMenu_vtable;
    *(M2C_UNK *volatile *) self = &CMenu_vtable;
}
