/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK CListManagerParallel_BaseDtor();

/* CControllerManager complete destructor: resets the vtable and destroys the controller tree. */
M2C_UNK **CControllerManager_Dtor(M2C_UNK **self) {
    *self = &CControllerManager_vtable;
    CListManagerParallel_BaseDtor();
    return self;
}
