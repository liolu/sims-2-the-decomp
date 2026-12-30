/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CActionButton_vtable;

/* Destroys one of the two action buttons of the Pockets tab without freeing its memory. */
M2C_UNK **GPMenu_CActionButton_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CActionButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
