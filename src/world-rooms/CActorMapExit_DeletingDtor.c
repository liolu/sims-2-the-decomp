/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CActorObject_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CActorMapExit_vtable;

/* Deleting destructor of CActorMapExit: cleans up the door model, then frees its memory. */
M2C_UNK **CActorMapExit_DeletingDtor(M2C_UNK **self) {
    *self = &CActorMapExit_vtable;
    CActorObject_BaseDtor();
    Mem_Delete(self);
    return self;
}
