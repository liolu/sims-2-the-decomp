/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CCellphoneMenu_vtable;

/* Destroys the cellphone menu: restores the vtables without freeing the object memory. */
void CCellphoneMenu_Dtor(M2C_UNK **self) {
    *self = &CCellphoneMenu_vtable;
    *self = &CMenu_vtable;
}
