/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK GPMenu_IGPTab_vtable;

/* Destroys the common part of a touch menu tab and frees its memory. */
M2C_UNK **GPMenu_IGPTab_DeletingDtor(M2C_UNK **self) {
    *self = &GPMenu_IGPTab_vtable;
    Mem_Delete();
    return self;
}
