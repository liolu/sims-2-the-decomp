/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CPushButton_vtable;

/* Destructor of the simple button CPushButton, used for the arrows and exit of the music menu: cleans up its
 * IActorStylus base. */
M2C_UNK **CPushButton_Dtor(M2C_UNK **self) {
    *self = &CPushButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
