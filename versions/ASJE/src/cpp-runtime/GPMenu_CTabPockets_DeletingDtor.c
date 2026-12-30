/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK GPMenu_IGPTab_vtable;
extern M2C_UNK GPMenu_CTabPockets_vtable;

/* Destroys the Pockets tab and frees its memory. */
M2C_UNK **GPMenu_CTabPockets_DeletingDtor(M2C_UNK **self) {
    *self = &GPMenu_CTabPockets_vtable;
    *self = &GPMenu_IGPTab_vtable;
    Mem_Delete(self);
    return self;
}
