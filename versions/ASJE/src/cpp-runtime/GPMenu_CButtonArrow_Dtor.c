/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CButtonArrow_vtable;

/* Destroys an arrow of the Relations tab without freeing its memory. */
M2C_UNK **GPMenu_CButtonArrow_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CButtonArrow_vtable;
    IActorStylus_BaseDtor();
    return self;
}
