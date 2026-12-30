/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK IPocketable_vtable;
extern M2C_UNK CPocketableWrigglingChest_vtable;

/* Full destructor of the wriggling chest (CPocketableWrigglingChest): restores the IPocketable vtable without
 * freeing memory. */
void CPocketableWrigglingChest_Dtor(M2C_UNK **self) {
    *self = &CPocketableWrigglingChest_vtable;
    *self = &IPocketable_vtable;
}
