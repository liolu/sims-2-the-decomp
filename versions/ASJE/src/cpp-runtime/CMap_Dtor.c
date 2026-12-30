/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK CHudDisplay_BaseDtor();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CMap_vtable;

/* Destroys menu 2 (room exploration) and its display at +0x24, without freeing the memory. */
M2C_UNK **CMap_Dtor(M2C_UNK **self) {
    *self = &CMap_vtable;
    CHudDisplay_BaseDtor((u8 *) self + 0x24);
    *self = &CMenu_vtable;
    return self;
}
