/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CListButton_vtable;

/* Destroys the touch area of the goal list without freeing its memory. */
M2C_UNK **GPMenu_CListButton_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CListButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
