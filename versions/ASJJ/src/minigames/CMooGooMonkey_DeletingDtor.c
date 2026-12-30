/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMooGooMonkey_vtable;
extern M2C_UNK CMenu_vtable;

/* Deleting destructor of Moogoo Monkey: restores the base vtable, then frees the object. */
M2C_UNK **CMooGooMonkey_DeletingDtor(M2C_UNK **self) {
    *self = &CMooGooMonkey_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
