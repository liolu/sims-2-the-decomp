/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CNavButton_vtable;

/* Complete destructor of a stats panel navigation button: calls the IActorStylus base destructor. */
M2C_UNK **CNavButton_Dtor(M2C_UNK **self) {
    *self = &CNavButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
