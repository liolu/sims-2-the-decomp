/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK CMenu_vtable;
extern M2C_UNK CCommunicationErrorMenu_vtable;

/* Destroys the wireless error screen: restores the vtables without freeing the object memory. */
void CCommunicationErrorMenu_Dtor(M2C_UNK **self) {
    *self = &CCommunicationErrorMenu_vtable;
    *self = &CMenu_vtable;
}
