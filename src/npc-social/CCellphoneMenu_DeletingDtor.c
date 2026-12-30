/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CCellphoneMenu_vtable;

/* Destroys the cellphone menu: restores the vtables, then frees the object memory. */
M2C_UNK **CCellphoneMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CCellphoneMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
