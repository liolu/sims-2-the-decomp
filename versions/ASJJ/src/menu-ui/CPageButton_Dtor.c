/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CPageButton_vtable;

/* Destructor of an options page button: tears down the base stylus actor without freeing the object. */
M2C_UNK **CPageButton_Dtor(M2C_UNK **self) {
    *self = &CPageButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
