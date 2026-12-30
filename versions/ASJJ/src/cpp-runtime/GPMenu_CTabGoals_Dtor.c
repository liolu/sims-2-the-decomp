/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK GPMenu_CTabGoals_vtable;
extern M2C_UNK GPMenu_IGPTab_vtable;

/* Destroys the Goals tab without freeing its memory; only resets the virtual tables. */
void GPMenu_CTabGoals_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CTabGoals_vtable;
    *self = &GPMenu_IGPTab_vtable;
}
