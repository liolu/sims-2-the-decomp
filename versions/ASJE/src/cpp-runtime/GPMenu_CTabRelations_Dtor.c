/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK GPMenu_CTabRelations_vtable;
extern M2C_UNK GPMenu_IGPTab_vtable;

/* Destroys the Relations tab without freeing its memory; only resets the virtual tables. */
void GPMenu_CTabRelations_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CTabRelations_vtable;
    *self = &GPMenu_IGPTab_vtable;
}
