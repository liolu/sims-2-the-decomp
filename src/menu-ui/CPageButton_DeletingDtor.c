/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);

/* Deleting destructor of an options page button: tears down the base stylus actor, then frees the object. */
M2C_UNK **CPageButton_DeletingDtor(M2C_UNK **self) {
    *self = &CPageButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
