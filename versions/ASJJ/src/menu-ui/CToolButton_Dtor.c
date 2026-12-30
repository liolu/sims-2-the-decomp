/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CToolButton_vtable;

/* Destructor of a tool button of the painting screen; calls the IActorStylus base destructor without freeing
 * memory. */
M2C_UNK **CToolButton_Dtor(M2C_UNK **self) {
    *self = &CToolButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
