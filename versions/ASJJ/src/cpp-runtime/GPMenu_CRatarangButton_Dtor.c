/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CRatarangButton_vtable;

/* Destroys the Ratarang button of the touch menu without freeing its memory. */
M2C_UNK **GPMenu_CRatarangButton_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CRatarangButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
