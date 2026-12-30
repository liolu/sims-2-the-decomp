/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CRotateButton_vtable;

/* Destructor of the rotate button of the furniture placement menu; returns the object without freeing it. */
M2C_UNK **CRotateButton_Dtor(M2C_UNK **self) {
    *self = &CRotateButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
