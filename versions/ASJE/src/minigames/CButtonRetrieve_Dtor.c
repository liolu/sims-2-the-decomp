/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CButtonRetrieve_vtable;

/* Complete destructor of the metal detector retrieve button: calls the IActorStylus base destructor without
 * freeing the memory. */
M2C_UNK **CButtonRetrieve_Dtor(M2C_UNK **self) {
    *self = &CButtonRetrieve_vtable;
    IActorStylus_BaseDtor();
    return self;
}
