/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Destructor of the song button CSongButton: cleans up its IActorStylus base without freeing the memory. */
M2C_UNK **CSongButton_Dtor(M2C_UNK **self) {
    *self = &CSongButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
