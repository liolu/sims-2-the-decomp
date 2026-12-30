/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK CListManagerParallel_BaseDtor();
extern M2C_UNK CControllerManager_vtable;

/* CControllerManager deleting destructor: empties the tree then frees the memory. */
M2C_UNK **CControllerManager_DeletingDtor(M2C_UNK **self) {
    *self = &CControllerManager_vtable;
    CListManagerParallel_BaseDtor();
    Mem_Delete(self);
    return self;
}
