/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Destroys the button of a tool of the Pockets tab without freeing its memory. */
M2C_UNK **GPMenu_CToolButton_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CToolButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
