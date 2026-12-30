/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK Mem_Delete();

/* Destroys the Relations tab and frees its memory. */
M2C_UNK **GPMenu_CTabRelations_DeletingDtor(M2C_UNK **self) {
    *self = &GPMenu_CTabRelations_vtable;
    *self = &GPMenu_IGPTab_vtable;
    Mem_Delete(self);
    return self;
}
