/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CListManager_Ctor();
extern M2C_UNK CListManagerParallel_vtable;

/* CListManagerParallel constructor: builds the base list then sets its virtual table. */
M2C_UNK **CListManagerParallel_Ctor(M2C_UNK **list) {
    CListManager_Ctor();
    *list = &CListManagerParallel_vtable;
    return list;
}
