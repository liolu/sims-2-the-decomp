/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CBuildMenu_vtable;
extern M2C_UNK CMenu_vtable;

/* CBuildMenu room construction menu destructor with deletion: restores the CMenu virtual table then frees the
 * memory. */
M2C_UNK **CBuildMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CBuildMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
