/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CCellPhoneButton_vtable;

/* Destroys the phone button of the touch menu without freeing its memory. */
M2C_UNK **GPMenu_CCellPhoneButton_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CCellPhoneButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
