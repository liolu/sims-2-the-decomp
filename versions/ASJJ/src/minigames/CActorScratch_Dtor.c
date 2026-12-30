/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CActorScratch_vtable;

/* Complete destructor of a scratch panel: calls the IActorStylus base destructor without freeing the memory. */
M2C_UNK **CActorScratch_Dtor(M2C_UNK **self) {
    *self = &CActorScratch_vtable;
    IActorStylus_BaseDtor();
    return self;
}
