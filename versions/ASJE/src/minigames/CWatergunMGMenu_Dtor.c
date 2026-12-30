/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK CWatergunMGMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* Complete destructor of the water gun menu: only restores the virtual tables, without freeing memory. */
void CWatergunMGMenu_Dtor(M2C_UNK **self) {
    *self = &CWatergunMGMenu_vtable;
    *self = &CMenu_vtable;
}
