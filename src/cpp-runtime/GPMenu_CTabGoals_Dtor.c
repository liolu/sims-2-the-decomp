/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

/* Destroys the Goals tab without freeing its memory; only resets the virtual tables. */
void GPMenu_CTabGoals_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CTabGoals_vtable;
    *self = &GPMenu_IGPTab_vtable;
}
