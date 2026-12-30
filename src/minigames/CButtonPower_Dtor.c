/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Complete destructor of the metal detector on/off button: calls the IActorStylus base destructor without freeing
 * the memory. */
M2C_UNK **CButtonPower_Dtor(M2C_UNK **self) {
    *self = &CButtonPower_vtable;
    IActorStylus_BaseDtor();
    return self;
}
