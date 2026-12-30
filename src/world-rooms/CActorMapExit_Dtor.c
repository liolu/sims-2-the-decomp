/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CActorObject_BaseDtor();
extern M2C_UNK CActorMapExit_vtable;

/* Complete destructor of a CActorMapExit door or exit: restores the vtable and cleans up the model. */
M2C_UNK **CActorMapExit_Dtor(M2C_UNK **self) {
    *self = &CActorMapExit_vtable;
    CActorObject_BaseDtor();
    return self;
}
