/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Destroys an action button of the Interact tab without freeing its memory. */
M2C_UNK **GPMenu_CInteractSelector_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CInteractSelector_vtable;
    IActorStylus_BaseDtor();
    return self;
}
