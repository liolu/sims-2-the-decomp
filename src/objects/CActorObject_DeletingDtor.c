/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CModelAnimActor_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CActorObject_vtable;

/* Deleting destructor of CActorObject: cleans up the model then frees the memory. */
M2C_UNK **CActorObject_DeletingDtor(M2C_UNK **self) {
    *self = &CActorObject_vtable;
    CModelAnimActor_BaseDtor();
    Mem_Delete(self);
    return self;
}
