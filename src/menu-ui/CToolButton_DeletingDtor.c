/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);

/* Deleting destructor of a tool button of the painting screen: runs the base destructor, then frees its memory. */
M2C_UNK **CToolButton_DeletingDtor(M2C_UNK **self) {
    *self = &CToolButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
