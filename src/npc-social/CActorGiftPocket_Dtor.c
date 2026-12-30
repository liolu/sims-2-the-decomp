/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Destructor of a gift menu item slot: cleans its IActorStylus base without freeing the memory. */
M2C_UNK **CActorGiftPocket_Dtor(M2C_UNK **self) {
    *self = &CActorGiftPocket_vtable;
    IActorStylus_BaseDtor();
    return self;
}
