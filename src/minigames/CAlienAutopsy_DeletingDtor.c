/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CAlienAutopsy_vtable;

/* Deleting destructor of the CAlienAutopsy menu: restores the CMenu vtable, then frees the memory. */
void **CAlienAutopsy_DeletingDtor(void **self) {
    void *a;
    void *b;

    a     = &CAlienAutopsy_vtable;
    b     = &CMenu_vtable;
    *self = a;
    *self = b;
    Mem_Delete(self);
    return self;
}
