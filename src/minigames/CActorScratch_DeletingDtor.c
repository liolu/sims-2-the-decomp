/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();

/* Deleting destructor of a scratch panel: IActorStylus base destructor, then frees the memory. */
M2C_UNK **CActorScratch_DeletingDtor(M2C_UNK **self) {
    *self = &CActorScratch_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
