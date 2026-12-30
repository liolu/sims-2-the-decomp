/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK GPMenu_IGPTab_vtable;
extern M2C_UNK GPMenu_CTabOptions_vtable;

/* Destroys the Options tab and frees its memory. */
M2C_UNK **GPMenu_CTabOptions_DeletingDtor(M2C_UNK **self) {
    *self = &GPMenu_CTabOptions_vtable;
    *self = &GPMenu_IGPTab_vtable;
    Mem_Delete(self);
    return self;
}
